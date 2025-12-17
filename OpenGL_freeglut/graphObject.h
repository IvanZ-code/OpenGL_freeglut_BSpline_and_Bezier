#ifndef GRAPH_OBJECT_H
#define GRAPH_OBJECT_H

#include <list>
#include <cassert>
#include <algorithm>
#include <new>
#include <vector>

#include "GL/glut.h"

#include "vector.h"

class graphSpace;

/// Graphical object.
class graphObject
{
protected:

    graphSpace* theSpace;

public:

    /// Draw the object.
    virtual void draw() const = 0;

    /// Pick by the mouse.
    virtual bool isPicked(vector<2, int> pixCoords)
    {
        return false;
    }

    /// Release the mouse button.
    virtual void releaseMouse()
    {
    }

    /// Move by the mouse.
    virtual void move(vector<2, int> pixCoords)
    {
    }

    ///
    graphObject(graphSpace* aSpace);

    ///
    virtual ~graphObject();

    /// Detach from the graphic device.
    void detach();
};

/// Function redrawing all objects in active window.
void redrawActiveWindow();

/// Function rescaling the window.
void rescaleActiveWindow(int nx, int ny);

/// Function handling mouse click.
void onMouseClick(int button, int state, int x, int y);

/// Function moving the object.
void onMouseMove(int x, int y);

/// The medium which allows to draw graphic objects.
class graphSpace
{
    int nx, ny;                     // Window sizes in pixels.
    double xmin, xmax, ymin, ymax;  // Coordinates of the rectangle
    // which maps to the window.

    double xC, yC;                  // Coordinates of the window center.
    double k;                       // Scale (physical / pixel distance).

    int nWnd;                       // GLUT window number.

    static graphSpace* theDefault;  // The active space.

    std::list<graphObject*> objectsToDraw;  // Objects drawn in this space.
    graphObject* pickedObject;

    friend void redrawActiveWindow();
    friend void rescaleActiveWindow(int, int);
    friend void onMouseClick(int, int, int, int);
    friend void onMouseMove(int, int);
    friend class graphObject;

public:

    ///
    void makeActive()
    {
        theDefault = this;
        glutSetWindow(nWnd);
    }

    ///
    void rescale(int aNx, int aNy)
    {
        assert(theDefault == this);
        glViewport(0, 0, nx = aNx, ny = aNy);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        double Xmin = xmin, Xmax = xmax, Ymin = ymin, Ymax = ymax;
        xC = 0.5 * (xmin + xmax); yC = 0.5 * (ymin + ymax);
        Xmin -= 0.1 * (xC - xmin);
        Xmax += 0.1 * (xmax - xC);
        Ymin -= 0.1 * (yC - ymin);
        Ymax += 0.1 * (ymax - yC);
        const double kX = (Xmax - Xmin) / nx, kY = (Ymax - Ymin) / ny;
        k = (kX > kY) ? kX : kY;
        if (kX > kY)
        {
            Ymin = yC - 0.5 * k * ny;
            Ymax = yC + 0.5 * k * ny;
        }
        else if (kY > kX)
        {
            Xmin = xC - 0.5 * k * nx;
            Xmax = xC + 0.5 * k * nx;
        }
        gluOrtho2D(Xmin, Xmax, Ymin, Ymax);
    }

    ///
    void rescale(double aXmin, double aXmax, double aYmin, double aYmax)
    {
        xmin = aXmin;   xmax = aXmax;
        ymin = aYmin;   ymax = aYmax;
        rescale(nx, ny);
    }

    ///
    graphSpace(const char* name,
        double aXmin = 0., double aXmax = 1.,
        double aYmin = 0., double aYmax = 1.,
        int aNx = 0, int aNy = 0)
    {
        if (aNx > 0 && aNy > 0)
            glutInitWindowSize(aNx, aNy);
        nWnd = glutCreateWindow(name);
        theDefault = this;
        nx = glutGet(GLUT_WINDOW_WIDTH);
        ny = glutGet(GLUT_WINDOW_HEIGHT);
        rescale(aXmin, aXmax, aYmin, aYmax);
        glClearColor(1., 1., 1., 0.);
        glutDisplayFunc(redrawActiveWindow);
        glutReshapeFunc(rescaleActiveWindow);
        glutMouseFunc(onMouseClick);
        glutMotionFunc(onMouseMove);
        pickedObject = 0;
    }

    ///
    ~graphSpace()
    {
        while (!objectsToDraw.empty())
            objectsToDraw.front()->detach();
        glutDestroyWindow(nWnd);
        if (theDefault == this)
            theDefault = 0;
    }

    /// Get the pixel coordinates of a point.
    vector<2, int> getPixelPos(vector<2> coords) const
    {
        return vector<2, int>::comps((coords[0] - xC) / k + 0.5 * nx,
            (yC - coords[1]) / k + 0.5 * ny);
    }

    /// Get the physical coordinates of a point.
    vector<2> getCoords(vector<2, int> pixCoords) const
    {
        return vector<2>::comps(xC + (pixCoords[0] - 0.5 * nx) * k,
            yC + (0.5 * ny - pixCoords[1]) * k);
    }

    /// Draw all graphical objects.
    void drawAll() const
    {
        glClear(GL_COLOR_BUFFER_BIT);
        for (std::list<graphObject*>::const_iterator i = objectsToDraw.begin();
            i != objectsToDraw.end(); ++i)
            (*i)->draw();
        glFlush();
    }

    /// Pick object by mouse.
    void pick(vector<2, int> pixCoords)
    {
        for (std::list<graphObject*>::iterator i = objectsToDraw.begin();
            i != objectsToDraw.end(); ++i)
            if ((*i)->isPicked(pixCoords))
            {
                pickedObject = *i;
                break;
            }
    }

    /// Release the mouse button.
    void releaseMouse()
    {
        pickedObject = 0;
        for (std::list<graphObject*>::iterator i = objectsToDraw.begin();
            i != objectsToDraw.end(); ++i)
            (*i)->releaseMouse();
    }

    /// Move object by a mouse.
    void move(vector<2, int> pixCoords)
    {
        if (pickedObject)
            pickedObject->move(pixCoords);
    }
};

/// Point.
class point : public graphObject
{
public:

    vector<2> coords;
    vector<3> color;
    bool isMoved;

    ///
    point(graphSpace* aSpace, vector<2> aCoords,
        vector<3> aColor = vector<3>::comps(0.))
        : graphObject(aSpace)
    {
        coords = aCoords;
        color = aColor;
        isMoved = false;
    }

    ///
    void draw() const
    {
        glColor3d(color[0], color[1], color[2]);
        glPointSize(4.);
        glBegin(GL_POINTS);
        glVertex2d(coords[0], coords[1]);
        glEnd();
    }
};

/// Parametric curve.
template <class curveType>
class gCurve : public graphObject
{
protected:

    curveType* theCurve;
    enum { nSegments = 1000 };
    vector<3> color;

public:

    ///
    gCurve(graphSpace* aSpace, curveType* aCurve,
        vector<3> aColor = vector<3>::comps(0.))
        : graphObject(aSpace)
    {
        theCurve = aCurve;
        color = aColor;
    }

    void draw() const
    {
        glColor3d(color[0], color[1], color[2]);
        glBegin(GL_LINE_STRIP);
        const double u0 = theCurve->begin(), u1 = theCurve->end(),
            h = (u1 - u0) / nSegments;
        for (int i = 0; i <= nSegments; i++)
        {
            const vector<2> r = (*theCurve)(u0 + i * h);
            glVertex2d(r[0], r[1]);
        }
        glEnd();
    }
};

/// Parametric curve with base points.
template <class curveType>
class gCurveWithPoints : public gCurve<curveType>
{
    std::vector<point*> basePoints;
    int pickedPoint;

public:

    ///
    gCurveWithPoints(graphSpace* aSpace, const std::vector<vector<2> >& pts,
        curveType* aCurve,
        vector<3> aColor = vector<3>::comps(0.),
        vector<3> bPointColor = vector<3>::comps(0., 1., 0.))
        :gCurve<curveType>(aSpace, aCurve, aColor)
    {
        for (std::vector<vector<2> >::const_iterator beg = pts.begin();
            beg != pts.end(); ++beg)
        {
            point* pt = new point(aSpace, *beg, bPointColor);
            basePoints.push_back(pt);
        }
        pickedPoint = -1;
    }

    ~gCurveWithPoints()
    {
        for (std::vector<point*>::const_iterator p = basePoints.begin();
            p != basePoints.end(); ++p)
            delete* p;
    }

    ///
    bool isPicked(vector<2, int> pixCoords)
    {
        const int NN = basePoints.size();
        for (int i = 0; i < NN; i++)
            if (sqs(pixCoords - graphObject::theSpace->
                getPixelPos(basePoints[i]->coords)) <= 4)
            {
                pickedPoint = i;
                return true;
            }
        return false;
    }

    ///
    void releaseMouse()
    {
        pickedPoint = -1;
    }

    ///
    void move(vector<2, int> pixCoords)
    {
        assert(pickedPoint >= 0);
        point* pt = basePoints[pickedPoint];
        pt->coords = graphObject::theSpace->getCoords(pixCoords);
        if (!pt->isMoved)
        {
            pt->color = vector<3>::comps(pt->color[1], pt->color[2], pt->color[0]);
            pt->isMoved = true;
        }
        gCurve<curveType>::theCurve->resetPoint(pickedPoint, pt->coords);
        graphObject::theSpace->drawAll();
    }
};

#endif
