// CircleRasterizer.h
// Purpose: Problem 1 logic — selects representative grid points for a continuous circle
//          and computes inner/outer bounding radii from selected points. OpenGL-free.
// Author: Divya Patel G M

#ifndef CIRCLE_RASTERIZER_H
#define CIRCLE_RASTERIZER_H

#include "GridModel.h"
#include <vector>

struct RasterizationResult
{
    double centerX;
    double centerY;
    double radius;
    std::vector<int> selectedIndices;
    bool hasInnerOuter;
    double innerRadius;
    double outerRadius;

    RasterizationResult()
        : centerX(0.0)
        , centerY(0.0)
        , radius(0.0)
        , hasInnerOuter(false)
        , innerRadius(0.0)
        , outerRadius(0.0)
    {
    }
};

class CircleRasterizer
{
public:
    // Selects grid points that best represent the circumference of (centerX, centerY, radius)
    // using angular sector sampling with nearest-grid-point snapping (Strategy B).
    // Computes innerRadius = min(d_i) and outerRadius = max(d_i) from the original center.
    static RasterizationResult rasterize(const GridModel& grid,
                                         double centerX,
                                         double centerY,
                                         double radius);
};

#endif // CIRCLE_RASTERIZER_H
