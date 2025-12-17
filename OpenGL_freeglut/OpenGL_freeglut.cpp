#include "GL/freeglut.h"
#include "graphObject.h"
#include "BezierCurve.h"
#include "BSplineCurve.h"
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

graphSpace* theWindow = nullptr;

std::vector<vector<2>> readPointsFromFile(const std::string& filename, double& xmin, double& xmax, double& ymin, double& ymax) {
    std::vector<vector<2>> points;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла!: " << filename << std::endl;
        return points;
    }

    double x, y;
    xmin = ymin = 1e9;
    xmax = ymax = -1e9;

    while (file >> x >> y) {
        points.push_back(vector<2>::comps(x, y));
        if (x < xmin) xmin = x;
        if (x > xmax) xmax = x;
        if (y < ymin) ymin = y;
        if (y > ymax) ymax = y;
    }

    file.close();
    return points;
}

void setup() {
    

    
   /* 
   ЗАДАНИЕ 1 - Рисовка BSpline и Bezier
   

   theWindow = new graphSpace("Bezier And BSpline Curve", -1.0, 1.0, -1.0, 1.0);
   BezierCurve* bezier = new BezierCurve({
    vector<2>::comps(-0.4, -0.5),
    vector<2>::comps(-0.5, 0.5),
    vector<2>::comps(0.5, -0.5),
    vector<2>::comps(0.4, 0.8)
        });

    gCurve<BezierCurve>* gBezier = new gCurve<BezierCurve>(
        theWindow, bezier, vector<3>::comps(0., 0., 1.) // синяя кривая
    );

    std::vector<vector<2>> controlPoints = {
    vector<2>::comps(-0.9, -0.5),
    vector<2>::comps(-0.5, 0.5),
    vector<2>::comps(0.0, -0.5),
    vector<2>::comps(0.5, 0.5),
    vector<2>::comps(0.9, -0.5)
    };

    BSplineCurve* bspline = new BSplineCurve(controlPoints, 3);

    gCurve<BSplineCurve>* gBSpline = new gCurve<BSplineCurve>(
        theWindow, bspline, vector<3>::comps(0., 1., 0.)  // зеленая кривая
    );
    */

    /*
    ЗАДАНИЕ 3 - рисовка BSpline и Bezier с помощью динамичных точек

    theWindow = new graphSpace("Bezier And BSpline Curve", -1.0, 1.0, -1.0, 1.0);
    std::vector<vector<2>> bezierPoints = {
        vector<2>::comps(-0.8, -0.5),
        vector<2>::comps(-0.4, 0.5),
        vector<2>::comps(0.4, -0.5),
        vector<2>::comps(0.8, 0.5)
    };
    BezierCurve* bezier = new BezierCurve(bezierPoints);
    gCurveWithPoints<BezierCurve>* gBezier = new gCurveWithPoints<BezierCurve>(
        theWindow,
        bezierPoints,
        bezier,
        vector<3>::comps(0., 0., 1.),   // цвет кривой — синий
        vector<3>::comps(1., 0., 0.)    // цвет точек — красный
    );

    // ---------- B-сплайн ----------
    std::vector<vector<2>> bsplinePoints = {
        vector<2>::comps(-0.8, -0.3),
        vector<2>::comps(-0.4, 0.7),
        vector<2>::comps(0.0, -0.5),
        vector<2>::comps(0.4, 0.7),
        vector<2>::comps(0.8, -0.3)
    };
    BSplineCurve* bspline = new BSplineCurve(bsplinePoints);
    gCurveWithPoints<BSplineCurve>* gBSpline = new gCurveWithPoints<BSplineCurve>(
        theWindow,
        bsplinePoints,
        bspline,
        vector<3>::comps(0., 1., 0.),   // цвет кривой — зелёный
        vector<3>::comps(1., 0.5, 0.)   // цвет точек — оранжевый
    );
    */


    /*
    ЗАДАНИЕ 2 - Параметризация точек из входного файла с помощью кривой Безье
    
    
    double xmin, xmax, ymin, ymax;
    std::vector<vector<2>> controlPoints = readPointsFromFile("../TurbineBlade.dat", xmin, xmax, ymin, ymax);
    if (controlPoints.empty()) {
        std::cerr << "Нет точек для построения кривой!" << std::endl;
        return;
    }

    double dx = 0.05 * (xmax - xmin);
    double dy = 0.05 * (ymax - ymin);
    theWindow = new graphSpace("Bezier Curve from File", xmin - dx, xmax + dx, ymin - dy, ymax + dy);

    BezierCurve* bezier = new BezierCurve(controlPoints);
    gCurveWithPoints<BezierCurve>* gBezier = new gCurveWithPoints<BezierCurve>(
        theWindow,
        controlPoints,
        bezier,
        vector<3>::comps(0., 0., 1.), // цвет кривой — синий
        vector<3>::comps(1., 0., 0.)  // цвет точек — красный
    );
    */
}

int main(int argc, char** argv) {
    setlocale(LC_ALL, "Rus");
    glutInit(&argc, argv);
    setup();
    glutMainLoop();
    return 0;
}
