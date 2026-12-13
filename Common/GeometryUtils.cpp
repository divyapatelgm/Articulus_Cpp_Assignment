// GeometryUtils.cpp
// Purpose: Implementation of OpenGL-free 2D geometry helper functions.
// Author: Divya Patel G M

#include "GeometryUtils.h"
#include <cmath>

namespace GeometryUtils
{
    double distance(double x1, double y1, double x2, double y2)
    {
        return std::sqrt(distanceSquared(x1, y1, x2, y2));
    }

    double distanceSquared(double x1, double y1, double x2, double y2)
    {
        const double dx = x2 - x1;
        const double dy = y2 - y1;
        return dx * dx + dy * dy;
    }

    bool isFiniteValue(double v)
    {
        return std::isfinite(v);
    }

    int roundToInt(double v)
    {
        if (v >= 0.0) {
            return static_cast<int>(std::floor(v + 0.5));
        }
        return static_cast<int>(std::ceil(v - 0.5));
    }

    unsigned int roundToUInt(double v)
    {
        if (v <= 0.0) {
            return 0u;
        }
        return static_cast<unsigned int>(std::floor(v + 0.5));
    }
}
