#include "graphObject.h"

graphObject::graphObject(graphSpace* aSpace)
{
    theSpace = aSpace;
    theSpace->objectsToDraw.push_front(this);
    glFlush();
}

graphObject::~graphObject()
{
    if (theSpace)
    {
        theSpace->objectsToDraw.remove(this);
        theSpace->drawAll();
    }
}

void graphObject::detach()
{
    if (theSpace)
    {
        theSpace->objectsToDraw.remove(this);
        theSpace = 0;
    }
}

/// Function redrawing all objects in active window.
void redrawActiveWindow()
{
    graphSpace::theDefault->drawAll();
}

/// Function rescaling the window.
void rescaleActiveWindow(int nx, int ny)
{
    graphSpace::theDefault->rescale(nx, ny);
}

/// Function handling mouse click.
void onMouseClick(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
            graphSpace::theDefault->pick(vector<2, int>::comps(x, y));
        else
            graphSpace::theDefault->releaseMouse();
    }
}

/// Function moving the object.
void onMouseMove(int x, int y)
{
    graphSpace::theDefault->move(vector<2, int>::comps(x, y));
}

graphSpace* graphSpace::theDefault = 0;
