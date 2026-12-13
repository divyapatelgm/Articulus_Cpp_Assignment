// geometry_tests.cpp
// Purpose: GL-free console unit test harness for GridModel, GeometryUtils,
//          CircleRasterizer, CircleFitter, and EllipseFitter.
// Author: Divya Patel G M

#include "../Common/GeometryUtils.h"
#include "../Common/GridModel.h"
#include "../Problem1_CircleRasterization/CircleRasterizer.h"
#include "../Problem2_BestFitCircle/CircleFitter.h"
#include "../Extra_Credit/EllipseFitter.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

namespace
{
    int g_testsRun = 0;
    int g_testsFailed = 0;

    void check(bool condition, const char* name)
    {
        ++g_testsRun;
        if (!condition) {
            ++g_testsFailed;
            std::cout << "[FAIL] " << name << std::endl;
        } else {
            std::cout << "[PASS] " << name << std::endl;
        }
    }

    bool nearEqual(double a, double b, double tol)
    {
        return std::fabs(a - b) <= tol;
    }

    // Angular difference modulo PI (for ellipse axis orientation)
    double angleDiffModPi(double a, double b)
    {
        double d = std::fmod(std::fabs(a - b), GeometryConstants::PI);
        if (d > 0.5 * GeometryConstants::PI) {
            d = GeometryConstants::PI - d;
        }
        return d;
    }
}

void testGridModel()
{
    std::cout << "\n=== GridModel Tests ===" << std::endl;
    GridModel grid(20, 20);
    grid.initialize(600.0, 600.0);

    check(grid.pointCount() == 400, "Grid has exactly 400 points");
    check(grid.spacing() > static_cast<double>(GeometryConstants::DEFAULT_POINT_SIZE),
          "Grid spacing is strictly larger than point size (10)");

    // Check centering
    const Point2D first = grid.gridToCanvas(0, 0);
    const Point2D last = grid.gridToCanvas(19, 19);
    check(nearEqual(first.x + last.x, 600.0, 1e-9), "Grid horizontally centered");
    check(nearEqual(first.y + last.y, 600.0, 1e-9), "Grid vertically centered");

    // Check all unselected initially
    check(grid.getSelectedIndices().empty(), "All 400 points initially unselected");

    // Nearest point lookup: near click vs far click
    const Point2D p57 = grid.gridToCanvas(5, 7);
    const int idxNear = grid.findNearestPoint(p57.x + 2.0, p57.y - 2.0);
    check(idxNear == 5 * 20 + 7, "Near click returns exact grid point index");

    const int idxFar = grid.findNearestPoint(p57.x + grid.spacing() * 0.5, p57.y + grid.spacing() * 0.5);
    check(idxFar == -1, "Click at cell center (beyond threshold) returns -1");

    const int idxOutside = grid.findNearestPoint(0.0, 0.0);
    check(idxOutside == -1, "Click far outside grid returns -1");

    // Toggle and resize preservation
    grid.togglePoint(idxNear);
    check(grid.getSelectedIndices().size() == 1, "Toggle selects point");
    grid.updateLayout(800.0, 500.0);
    check(grid.getSelectedIndices().size() == 1 && grid.getSelectedIndices()[0] == idxNear,
          "Window resize preserves selected state");

    // Reset
    grid.resetSelection();
    check(grid.getSelectedIndices().empty(), "resetSelection clears all points");
}

void testCircleRasterizer()
{
    std::cout << "\n=== CircleRasterizer Tests ===" << std::endl;
    GridModel grid(20, 20);
    grid.initialize(600.0, 600.0);

    // Zero radius returns empty selection safely
    const Point2D p10 = grid.gridToCanvas(10, 10);
    RasterizationResult rZero = CircleRasterizer::rasterize(grid, p10.x, p10.y, 0.0);
    check(rZero.selectedIndices.empty() && !rZero.hasInnerOuter,
          "Zero radius returns empty selection safely");

    // Small, medium, large radii (exact center, not snapped)
    const double cx = 305.5;
    const double cy = 297.25;
    const double radii[4] = { 10.0, 55.0, 130.0, 240.0 };
    for (int i = 0; i < 4; ++i) {
        RasterizationResult res = CircleRasterizer::rasterize(grid, cx, cy, radii[i]);
        std::cout << "  Sample radius " << radii[i]
                  << " -> selected=" << res.selectedIndices.size();
        if (res.hasInnerOuter) {
            std::cout << ", inner=" << res.innerRadius << ", outer=" << res.outerRadius;
        }
        std::cout << std::endl;
        check(!res.selectedIndices.empty() && res.hasInnerOuter &&
              res.innerRadius <= res.outerRadius,
              "Valid circle rasterization produces non-empty selection with inner <= outer");
    }

    // Off-grid center partially overlapping grid
    RasterizationResult rPartial = CircleRasterizer::rasterize(grid, 20.0, 300.0, 100.0);
    check(!rPartial.selectedIndices.empty() && rPartial.hasInnerOuter,
          "Partially off-grid circle selects intersecting grid points without crash");

    // Completely outside grid -> empty selection
    RasterizationResult rOutside = CircleRasterizer::rasterize(grid, 2000.0, 2000.0, 20.0);
    check(rOutside.selectedIndices.empty() && !rOutside.hasInnerOuter,
          "Circle outside grid produces empty selection safely");
}

void testCircleFitter()
{
    std::cout << "\n=== CircleFitter Tests ===" << std::endl;

    // 1. Exact 3 non-collinear points
    {
        std::vector<Point2D> pts;
        pts.push_back({ 0.0, 5.0 });
        pts.push_back({ 5.0, 0.0 });
        pts.push_back({ -5.0, 0.0 });
        CircleFitResult res = CircleFitter::fit(pts);
        check(res.valid && nearEqual(res.cx, 0.0, 1e-9) &&
              nearEqual(res.cy, 0.0, 1e-9) && nearEqual(res.r, 5.0, 1e-9),
              "3 non-collinear points recover exact circle");
    }

    // 2. 8 points on known circle (10, 10), r = 5
    {
        std::vector<Point2D> pts;
        for (int i = 0; i < 8; ++i) {
            const double ang = (2.0 * GeometryConstants::PI * i) / 8.0;
            pts.push_back({ 10.0 + 5.0 * std::cos(ang), 10.0 + 5.0 * std::sin(ang) });
        }
        CircleFitResult res = CircleFitter::fit(pts);
        check(res.valid && nearEqual(res.cx, 10.0, 1e-9) &&
              nearEqual(res.cy, 10.0, 1e-9) && nearEqual(res.r, 5.0, 1e-9),
              "8 points on circle (10, 10), r=5 recovered within 1e-9");
    }

    // 3. Noisy points
    {
        std::vector<Point2D> pts;
        const double noise[8] = { 0.1, -0.1, 0.05, -0.08, 0.12, -0.05, 0.07, -0.11 };
        for (int i = 0; i < 8; ++i) {
            const double ang = (2.0 * GeometryConstants::PI * i) / 8.0;
            const double r = 50.0 + noise[i];
            pts.push_back({ 300.0 + r * std::cos(ang), 300.0 + r * std::sin(ang) });
        }
        CircleFitResult res = CircleFitter::fit(pts);
        check(res.valid && nearEqual(res.cx, 300.0, 0.5) &&
              nearEqual(res.cy, 300.0, 0.5) && nearEqual(res.r, 50.0, 0.5),
              "Noisy points produce reasonable circle fit");
    }

    // 4. Invalid inputs: 0, 1, 2 points
    {
        std::vector<Point2D> pts;
        check(!CircleFitter::fit(pts).valid, "0 points rejected");
        pts.push_back({ 10.0, 10.0 });
        check(!CircleFitter::fit(pts).valid, "1 point rejected");
        pts.push_back({ 20.0, 10.0 });
        check(!CircleFitter::fit(pts).valid, "2 points rejected");
    }

    // 5. Collinear points
    {
        std::vector<Point2D> pts;
        pts.push_back({ 10.0, 10.0 });
        pts.push_back({ 20.0, 20.0 });
        pts.push_back({ 30.0, 30.0 });
        CircleFitResult res = CircleFitter::fit(pts);
        check(!res.valid, "3 collinear points rejected");
    }

    // 6. Duplicate points
    {
        std::vector<Point2D> pts;
        pts.push_back({ 10.0, 10.0 });
        pts.push_back({ 10.0, 10.0 });
        pts.push_back({ 20.0, 20.0 });
        CircleFitResult res = CircleFitter::fit(pts);
        check(!res.valid, "Duplicate points (<3 distinct) rejected");
    }

    // 7. Nearly collinear points
    {
        std::vector<Point2D> pts;
        pts.push_back({ 0.0, 0.0 });
        pts.push_back({ 100.0, 1e-8 });
        pts.push_back({ 200.0, 0.0 });
        CircleFitResult res = CircleFitter::fit(pts);
        check(!res.valid, "Nearly collinear points flagged and rejected");
    }

    // 8. Non-finite coordinates
    {
        std::vector<Point2D> pts;
        pts.push_back({ 0.0, 0.0 });
        pts.push_back({ 10.0, 0.0 });
        pts.push_back({ std::numeric_limits<double>::quiet_NaN(), 5.0 });
        CircleFitResult res = CircleFitter::fit(pts);
        check(!res.valid, "Non-finite input rejected");
    }
}

void testEllipseFitter()
{
    std::cout << "\n=== EllipseFitter Tests ===" << std::endl;

    // Helper to sample exact points on an ellipse
    auto sampleEllipse = [](double cx, double cy, double a, double b, double angleRad, int n) {
        std::vector<Point2D> pts;
        const double ct = std::cos(angleRad);
        const double st = std::sin(angleRad);
        for (int i = 0; i < n; ++i) {
            const double t = (2.0 * GeometryConstants::PI * i) / static_cast<double>(n);
            const double lx = a * std::cos(t);
            const double ly = b * std::sin(t);
            pts.push_back({ cx + lx * ct - ly * st, cy + lx * st + ly * ct });
        }
        return pts;
    };

    // 1. Horizontal ellipse
    {
        std::vector<Point2D> pts = sampleEllipse(300.0, 250.0, 120.0, 60.0, 0.0, 12);
        EllipseFitResult res = EllipseFitter::fit(pts);
        check(res.valid &&
              nearEqual(res.cx, 300.0, 1e-6) &&
              nearEqual(res.cy, 250.0, 1e-6) &&
              nearEqual(res.semiMajor, 120.0, 1e-6) &&
              nearEqual(res.semiMinor, 60.0, 1e-6) &&
              angleDiffModPi(res.angleRad, 0.0) < 1e-6,
              "Horizontal ellipse recovered accurately");
    }

    // 2. Vertical ellipse
    {
        const double halfPi = 0.5 * GeometryConstants::PI;
        std::vector<Point2D> pts = sampleEllipse(200.0, 320.0, 110.0, 45.0, halfPi, 12);
        EllipseFitResult res = EllipseFitter::fit(pts);
        check(res.valid &&
              nearEqual(res.cx, 200.0, 1e-6) &&
              nearEqual(res.cy, 320.0, 1e-6) &&
              nearEqual(res.semiMajor, 110.0, 1e-6) &&
              nearEqual(res.semiMinor, 45.0, 1e-6) &&
              angleDiffModPi(res.angleRad, halfPi) < 1e-6,
              "Vertical ellipse recovered accurately");
    }

    // 3. Rotated ellipse (35 deg)
    {
        const double ang = 35.0 * GeometryConstants::PI / 180.0;
        std::vector<Point2D> pts = sampleEllipse(280.0, 310.0, 140.0, 70.0, ang, 16);
        EllipseFitResult res = EllipseFitter::fit(pts);
        check(res.valid &&
              nearEqual(res.cx, 280.0, 1e-6) &&
              nearEqual(res.cy, 310.0, 1e-6) &&
              nearEqual(res.semiMajor, 140.0, 1e-6) &&
              nearEqual(res.semiMinor, 70.0, 1e-6) &&
              angleDiffModPi(res.angleRad, ang) < 1e-6,
              "Rotated ellipse (35 deg) recovered accurately");
    }

    // 4. Near-circular ellipse
    {
        std::vector<Point2D> pts = sampleEllipse(300.0, 300.0, 80.0, 76.0, 0.4, 12);
        EllipseFitResult res = EllipseFitter::fit(pts);
        check(res.valid &&
              nearEqual(res.cx, 300.0, 1e-6) &&
              nearEqual(res.cy, 300.0, 1e-6) &&
              nearEqual(res.semiMajor, 80.0, 1e-6) &&
              nearEqual(res.semiMinor, 76.0, 1e-6),
              "Near-circular ellipse recovered accurately");
    }

    // 5. Invalid inputs (< 5 points, collinear)
    {
        std::vector<Point2D> pts;
        pts.push_back({ 0.0, 0.0 });
        pts.push_back({ 10.0, 0.0 });
        pts.push_back({ 10.0, 10.0 });
        pts.push_back({ 0.0, 10.0 });
        check(!EllipseFitter::fit(pts).valid, "4 points rejected for ellipse fit");

        pts.clear();
        for (int i = 0; i < 6; ++i) {
            pts.push_back({ static_cast<double>(i) * 10.0, static_cast<double>(i) * 20.0 });
        }
        check(!EllipseFitter::fit(pts).valid, "Collinear points rejected for ellipse fit");
    }
}

int main()
{
    testGridModel();
    testCircleRasterizer();
    testCircleFitter();
    testEllipseFitter();

    std::cout << "\nSummary: " << (g_testsRun - g_testsFailed) << " / " << g_testsRun << " passed." << std::endl;
    return (g_testsFailed == 0) ? 0 : 1;
}
