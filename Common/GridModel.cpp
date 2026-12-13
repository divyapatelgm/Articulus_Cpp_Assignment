// GridModel.cpp
// Purpose: Implementation of GridModel (20x20 grid generation, coordinate mapping, selection, lookup).
// Author: Divya Patel G M

#include "GridModel.h"
#include <algorithm>

GridModel::GridModel(int rows, int cols)
    : _rows(rows > 0 ? rows : GeometryConstants::GRID_SIZE)
    , _cols(cols > 0 ? cols : GeometryConstants::GRID_SIZE)
    , _spacing(GeometryConstants::MIN_GRID_SPACING)
    , _startX(0.0)
    , _startY(0.0)
{
}

void GridModel::computeLayoutParams(double canvasWidth, double canvasHeight, double margin)
{
    const double usableWidth = canvasWidth - 2.0 * margin;
    const double usableHeight = canvasHeight - 2.0 * margin;

    const double stepX = (_cols > 1) ? (usableWidth / static_cast<double>(_cols - 1)) : 0.0;
    const double stepY = (_rows > 1) ? (usableHeight / static_cast<double>(_rows - 1)) : 0.0;

    double candidateSpacing = std::min(stepX, stepY);
    if (candidateSpacing < GeometryConstants::MIN_GRID_SPACING) {
        candidateSpacing = GeometryConstants::MIN_GRID_SPACING;
    }

    _spacing = candidateSpacing;

    const double totalGridWidth = static_cast<double>(_cols - 1) * _spacing;
    const double totalGridHeight = static_cast<double>(_rows - 1) * _spacing;

    // Center the grid in the canvas
    _startX = (canvasWidth - totalGridWidth) * 0.5;
    _startY = (canvasHeight - totalGridHeight) * 0.5;
}

void GridModel::initialize(double canvasWidth, double canvasHeight, double margin)
{
    computeLayoutParams(canvasWidth, canvasHeight, margin);
    _points.clear();
    _points.reserve(static_cast<size_t>(_rows) * static_cast<size_t>(_cols));

    for (int r = 0; r < _rows; ++r) {
        for (int c = 0; c < _cols; ++c) {
            const Point2D pos = gridToCanvas(r, c);
            GridPoint pt;
            pt.row = r;
            pt.col = c;
            pt.x = pos.x;
            pt.y = pos.y;
            pt.selected = false;
            _points.push_back(pt);
        }
    }
}

void GridModel::updateLayout(double canvasWidth, double canvasHeight, double margin)
{
    if (_points.empty()) {
        initialize(canvasWidth, canvasHeight, margin);
        return;
    }

    computeLayoutParams(canvasWidth, canvasHeight, margin);
    for (size_t i = 0; i < _points.size(); ++i) {
        const Point2D pos = gridToCanvas(_points[i].row, _points[i].col);
        _points[i].x = pos.x;
        _points[i].y = pos.y;
    }
}

void GridModel::resetSelection()
{
    for (size_t i = 0; i < _points.size(); ++i) {
        _points[i].selected = false;
    }
}

int GridModel::findNearestPoint(double x, double y) const
{
    if (_points.empty()) {
        return -1;
    }

    const double maxDist = selectionThreshold();
    const double maxDistSq = maxDist * maxDist;

    int bestIndex = -1;
    double bestDistSq = maxDistSq;

    for (size_t i = 0; i < _points.size(); ++i) {
        const double dSq = GeometryUtils::distanceSquared(x, y, _points[i].x, _points[i].y);
        if (dSq <= bestDistSq) {
            bestDistSq = dSq;
            bestIndex = static_cast<int>(i);
        }
    }

    return bestIndex;
}

bool GridModel::togglePoint(int index)
{
    if (index < 0 || index >= static_cast<int>(_points.size())) {
        return false;
    }
    _points[static_cast<size_t>(index)].selected = !_points[static_cast<size_t>(index)].selected;
    return _points[static_cast<size_t>(index)].selected;
}

void GridModel::setPointSelected(int index, bool selected)
{
    if (index < 0 || index >= static_cast<int>(_points.size())) {
        return;
    }
    _points[static_cast<size_t>(index)].selected = selected;
}

std::vector<Point2D> GridModel::getSelectedCoordinates() const
{
    std::vector<Point2D> result;
    for (size_t i = 0; i < _points.size(); ++i) {
        if (_points[i].selected) {
            Point2D pt;
            pt.x = _points[i].x;
            pt.y = _points[i].y;
            result.push_back(pt);
        }
    }
    return result;
}

std::vector<int> GridModel::getSelectedIndices() const
{
    std::vector<int> result;
    for (size_t i = 0; i < _points.size(); ++i) {
        if (_points[i].selected) {
            result.push_back(static_cast<int>(i));
        }
    }
    return result;
}

Point2D GridModel::gridToCanvas(int row, int col) const
{
    Point2D pt;
    pt.x = _startX + static_cast<double>(col) * _spacing;
    pt.y = _startY + static_cast<double>(row) * _spacing;
    return pt;
}

bool GridModel::canvasToGrid(double x, double y, int& outRow, int& outCol) const
{
    const int idx = findNearestPoint(x, y);
    if (idx < 0) {
        return false;
    }
    outRow = _points[static_cast<size_t>(idx)].row;
    outCol = _points[static_cast<size_t>(idx)].col;
    return true;
}
