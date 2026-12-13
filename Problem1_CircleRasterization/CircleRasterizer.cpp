// CircleRasterizer.cpp
// Purpose: Implementation of CircleRasterizer using angular sector sampling (Strategy B).
// Author: Divya Patel G M

#include "CircleRasterizer.h"
#include <algorithm>
#include <cmath>

RasterizationResult CircleRasterizer::rasterize(const GridModel& grid,
                                                double centerX,
                                                double centerY,
                                                double radius)
{
    RasterizationResult result;
    result.centerX = centerX;
    result.centerY = centerY;
    result.radius = radius;

    if (grid.pointCount() == 0 ||
        !GeometryUtils::isFiniteValue(centerX) ||
        !GeometryUtils::isFiniteValue(centerY) ||
        !GeometryUtils::isFiniteValue(radius) ||
        radius < 0.0) {
        return result;
    }

    const double spacing = grid.spacing();
    const std::vector<GridPoint>& pts = grid.points();
    std::vector<bool> visited(pts.size(), false);

    // Maximum distance from an ideal circumference sample to a grid point.
    // (sqrt(2)/2) * spacing (~0.7071 * spacing) is the half-diagonal of a grid cell,
    // so 0.75 * spacing guarantees no gaps inside the grid while ignoring points when
    // the circle arc lies completely outside the grid boundary.
    const double maxSnapDist = 0.75 * spacing;
    const double maxSnapDistSq = maxSnapDist * maxSnapDist;

    if (radius <= GeometryConstants::COLLINEAR_EPSILON) {
        // Zero-radius circle has no circumference; return empty selection safely
        return result;
    }

    // Strategy B (Angular Sectors): sample enough angles around [0, 2*PI) so adjacent samples
    // are at most ~0.4 * spacing apart, then snap each ideal point to its nearest grid point.
    const double circumference = 2.0 * GeometryConstants::PI * radius;
    int numSectors = static_cast<int>(std::ceil(circumference / (0.4 * spacing)));
    if (numSectors < GeometryConstants::CIRCLE_SEGMENTS) {
        numSectors = GeometryConstants::CIRCLE_SEGMENTS;
    }
    if (numSectors > 1440) {
        numSectors = 1440;
    }

    const double deltaAngle = (2.0 * GeometryConstants::PI) / static_cast<double>(numSectors);

    for (int s = 0; s < numSectors; ++s) {
        const double angle = static_cast<double>(s) * deltaAngle;
        const double idealX = centerX + radius * std::cos(angle);
        const double idealY = centerY + radius * std::sin(angle);

        int bestIdx = -1;
        double bestDistSq = maxSnapDistSq;

        for (size_t i = 0; i < pts.size(); ++i) {
            const double dSq = GeometryUtils::distanceSquared(idealX, idealY, pts[i].x, pts[i].y);
            if (dSq <= bestDistSq) {
                bestDistSq = dSq;
                bestIdx = static_cast<int>(i);
            }
        }

        if (bestIdx >= 0 && !visited[static_cast<size_t>(bestIdx)]) {
            visited[static_cast<size_t>(bestIdx)] = true;
            result.selectedIndices.push_back(bestIdx);
        }
    }

    // Compute inner and outer radii from the original exact center to each selected grid point
    if (!result.selectedIndices.empty()) {
        double minDist = GeometryUtils::distance(
            centerX, centerY,
            pts[static_cast<size_t>(result.selectedIndices[0])].x,
            pts[static_cast<size_t>(result.selectedIndices[0])].y);
        double maxDist = minDist;

        for (size_t k = 1; k < result.selectedIndices.size(); ++k) {
            const GridPoint& pt = pts[static_cast<size_t>(result.selectedIndices[k])];
            const double d = GeometryUtils::distance(centerX, centerY, pt.x, pt.y);
            if (d < minDist) {
                minDist = d;
            }
            if (d > maxDist) {
                maxDist = d;
            }
        }

        result.hasInnerOuter = true;
        result.innerRadius = minDist;
        result.outerRadius = maxDist;
    }

    return result;
}
