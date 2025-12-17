#ifndef BSPLINECURVE_H
#define BSPLINECURVE_H

#include <vector>
#include "vector.h"

class BSplineCurve {
    std::vector<vector<2>> controlPoints;
    int degree;
    std::vector<double> knots;

public:
    BSplineCurve(const std::vector<vector<2>>& points, int deg = 3)
        : controlPoints(points), degree(deg)
    {
        int n = controlPoints.size();
        int m = n + deg + 1;
        knots.resize(m);

        for (int i = 0; i <= deg; ++i) knots[i] = 0.0;
        for (int i = deg + 1; i < n; ++i) knots[i] = i - deg;
        for (int i = n; i < m; ++i) knots[i] = n - deg;
    }

    double begin() const { return knots[degree]; }
    double end() const { return knots[knots.size() - degree - 1]; }

    vector<2> operator()(double u) const {
        int n = controlPoints.size() - 1;
        int p = degree;

        int i = p;
        while (i < n + 1 && !(knots[i] <= u && u < knots[i + 1])) ++i;
        if (i > n) i = n;

        std::vector<vector<2>> d(p + 1);
        for (int j = 0; j <= p; ++j) {
            d[j] = controlPoints[i - p + j];
        }

        for (int r = 1; r <= p; ++r) {
            for (int j = p; j >= r; --j) {
                double alpha = (u - knots[i - p + j]) / (knots[i + j - r + 1] - knots[i - p + j]);
                d[j] = d[j - 1] * (1.0 - alpha) + d[j] * alpha;
            }
        }

        return d[p];
    }

    void resetPoint(int index, const vector<2>& newPos) {
        if (index >= 0 && index < (int)controlPoints.size()) {
            controlPoints[index] = newPos;
        }
    }
};

#endif
