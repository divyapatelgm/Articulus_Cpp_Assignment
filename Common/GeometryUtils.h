// GeometryUtils.h
// Purpose: Shared geometry constants, basic 2D point struct, and OpenGL-free math utilities.
// Author: Divya Patel G M

#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

namespace GeometryConstants
{
    // Grid configuration: 20 x 20 = 400 points
    const int GRID_SIZE = 20;
    const int TOTAL_GRID_POINTS = GRID_SIZE * GRID_SIZE;

    // Default window dimensions and layout margins
    const int DEFAULT_WINDOW_WIDTH = 600;
    const int DEFAULT_WINDOW_HEIGHT = 600;
    const double GRID_MARGIN = 34.0;
    // Grid spacing is kept strictly larger than DEFAULT_POINT_SIZE (10.0f)
    const double MIN_GRID_SPACING = 14.0;

    // Nearest-point selection threshold as a fraction of grid spacing
    const double SELECTION_THRESHOLD_FACTOR = 0.45;

    // Rendering constants (used by MyCanvas; kept centralized here)
    const int CIRCLE_SEGMENTS = 72;
    const float DEFAULT_POINT_SIZE = 10.0f;
    const float SELECTED_POINT_SIZE = 12.0f;
    const float DEFAULT_LINE_WIDTH = 1.3f;
    const float THICK_LINE_WIDTH = 3.0f;
    const float THIN_LINE_WIDTH = 1.2f;
    const float PREVIEW_LINE_WIDTH = 1.0f;

    // Mathematical & numerical stability constants
    const double PI = 3.14159265358979323846;
    const double NUMERICAL_EPSILON = 1e-9;
    const double COLLINEAR_EPSILON = 1e-6;

    // RGB color representation (OpenGL-free)
    struct RgbColor
    {
        unsigned char r;
        unsigned char g;
        unsigned char b;
    };

    const RgbColor COLOR_GRAY = { 127, 127, 127 };
    const RgbColor COLOR_BLUE = { 0, 80, 220 };
    const RgbColor COLOR_RED = { 220, 30, 30 };
    const RgbColor COLOR_PREVIEW = { 100, 160, 240 };
    const RgbColor COLOR_ELLIPSE = { 0, 150, 70 };
}

struct Point2D
{
    double x;
    double y;
};

namespace GeometryUtils
{
    // Euclidean distance between two 2D points
    double distance(double x1, double y1, double x2, double y2);

    // Squared Euclidean distance between two 2D points
    double distanceSquared(double x1, double y1, double x2, double y2);

    // Returns true if v is neither NaN nor Inf
    bool isFiniteValue(double v);

    // Rounds a double to the nearest int (used only at draw time for integer GL APIs)
    int roundToInt(double v);

    // Rounds a non-negative double to the nearest unsigned int (clamps negative values to 0)
    unsigned int roundToUInt(double v);
}

#endif // GEOMETRY_UTILS_H
