#ifndef BEZIERCURVE_H
#define BEZIERCURVE_H

#include <vector>
#include "vector.h"

class BezierCurve {
    std::vector<vector<2>> controlPoints;

public:
    BezierCurve(const std::vector<vector<2>>& points)
        : controlPoints(points) {
    }

    double begin() const { return 0.0; }
    double end() const { return 1.0; }

    vector<2> operator()(double u) const {
        std::vector<vector<2>> temp = controlPoints;
        int n = temp.size() - 1;

        for (int k = 1; k <= n; ++k) {
            for (int i = 0; i <= n - k; ++i) {
                temp[i] = temp[i] * (1.0 - u) + temp[i + 1] * u;
            }
        }
        return temp[0];
    }

   
    void resetPoint(int index, const vector<2>& newPos) {
        if (index >= 0 && index < (int)controlPoints.size()) {
            controlPoints[index] = newPos;
        }
    }
};

#endif
