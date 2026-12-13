// GridModel.h
// Purpose: Stores and manages the 20x20 grid of points, coordinate mapping, and nearest-point lookup.
//          Pure math/data logic with no OpenGL/GLUT dependencies.
// Author: Divya Patel G M

#ifndef GRID_MODEL_H
#define GRID_MODEL_H

#include "GeometryUtils.h"
#include <vector>

struct GridPoint
{
    int row;
    int col;
    double x;
    double y;
    bool selected;
};

class GridModel
{
public:
    GridModel(int rows = GeometryConstants::GRID_SIZE,
              int cols = GeometryConstants::GRID_SIZE);

    // Initializes the grid centered within (canvasWidth, canvasHeight), all points unselected.
    void initialize(double canvasWidth,
                    double canvasHeight,
                    double margin = GeometryConstants::GRID_MARGIN);

    // Recomputes (x, y) coordinates on window resize while preserving each point's selected state.
    void updateLayout(double canvasWidth,
                      double canvasHeight,
                      double margin = GeometryConstants::GRID_MARGIN);

    // Resets all points to unselected (gray).
    void resetSelection();

    // Linear scan over all grid points. Returns index of nearest point if distance <= selectionThreshold(),
    // or -1 if the click is farther than the threshold.
    int findNearestPoint(double x, double y) const;

    // Toggles selection state of point at index. Returns new state (false if index is invalid).
    bool togglePoint(int index);

    // Sets selection state of point at index (no-op if index is invalid).
    void setPointSelected(int index, bool selected);

    // Returns coordinates of all currently selected points.
    std::vector<Point2D> getSelectedCoordinates() const;

    // Returns indices of all currently selected points.
    std::vector<int> getSelectedIndices() const;

    // CoordinateMapper: converts logical (row, col) to canvas pixel coordinates (x, y).
    Point2D gridToCanvas(int row, int col) const;

    // CoordinateMapper: converts canvas (x, y) to nearest logical (row, col) if within threshold.
    // Returns false if (x, y) is outside the selection threshold of any grid point.
    bool canvasToGrid(double x, double y, int& outRow, int& outCol) const;

    // Accessors
    const std::vector<GridPoint>& points() const { return _points; }
    int pointCount() const { return static_cast<int>(_points.size()); }
    int rows() const { return _rows; }
    int cols() const { return _cols; }
    double spacing() const { return _spacing; }
    double selectionThreshold() const { return _spacing * GeometryConstants::SELECTION_THRESHOLD_FACTOR; }
    double startX() const { return _startX; }
    double startY() const { return _startY; }

private:
    void computeLayoutParams(double canvasWidth, double canvasHeight, double margin);

    int _rows;
    int _cols;
    double _spacing;
    double _startX;
    double _startY;
    std::vector<GridPoint> _points;
};

#endif // GRID_MODEL_H
