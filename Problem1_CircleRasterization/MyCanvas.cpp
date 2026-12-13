// MyCanvas.cpp
// Purpose: Implementation of Problem 1 (Circle Rasterization) UI and rendering coordination.
// Author: Divya Patel G M

#include "MyCanvas.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>

MyCanvas::MyCanvas()
    : _grid(GeometryConstants::GRID_SIZE, GeometryConstants::GRID_SIZE)
    , _gridInitialized(false)
    , _dragging(false)
    , _hasCompletedCircle(false)
    , _centerX(0.0)
    , _centerY(0.0)
    , _radius(0.0)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::ensureGridInitialized()
{
    if (!_gridInitialized && _width > 0 && _height > 0) {
        _grid.initialize(static_cast<double>(_width), static_cast<double>(_height));
        _gridInitialized = true;
    }
}

void MyCanvas::resetAll()
{
    _hasCompletedCircle = false;
    _grid.resetSelection();
    _result = RasterizationResult();
}

void MyCanvas::reshape(GLuint width, GLuint height)
{
    Canvas::reshape(width, height);
    if (width == 0 || height == 0) {
        return;
    }

    if (!_gridInitialized) {
        _grid.initialize(static_cast<double>(width), static_cast<double>(height));
        _gridInitialized = true;
    } else {
        // Re-center the 20x20 grid on resize; clear transient pixel-space circle state
        // so stale circles do not misalign with the relocated grid.
        _grid.updateLayout(static_cast<double>(width), static_cast<double>(height));
        _dragging = false;
        resetAll();
    }
}

void MyCanvas::display()
{
    ensureGridInitialized();

    // 1. Clear canvas
    clear();

    // 2. Draw base grid (all 400 points in gray)
    const std::vector<GridPoint>& pts = _grid.points();
    glPointSize(GeometryConstants::DEFAULT_POINT_SIZE);
    for (size_t i = 0; i < pts.size(); ++i) {
        drawPoint(
            GeometryUtils::roundToInt(pts[i].x),
            GeometryUtils::roundToInt(pts[i].y),
            GeometryConstants::COLOR_GRAY.r,
            GeometryConstants::COLOR_GRAY.g,
            GeometryConstants::COLOR_GRAY.b);
    }

    // 3. Draw selected points in blue with slight point-size emphasis
    glPointSize(GeometryConstants::SELECTED_POINT_SIZE);
    for (size_t i = 0; i < pts.size(); ++i) {
        if (pts[i].selected) {
            drawPoint(
                GeometryUtils::roundToInt(pts[i].x),
                GeometryUtils::roundToInt(pts[i].y),
                GeometryConstants::COLOR_BLUE.r,
                GeometryConstants::COLOR_BLUE.g,
                GeometryConstants::COLOR_BLUE.b);
        }
    }
    glPointSize(GeometryConstants::DEFAULT_POINT_SIZE);

    // 4. Draw temporary preview circle (while dragging) OR completed original + inner/outer circles.
    // Canvas::drawCircle takes GLint center and GLuint integer radius, so we keep double precision
    // internally and round only at draw time.
    if (_dragging) {
        glLineWidth(GeometryConstants::PREVIEW_LINE_WIDTH);
        drawCircle(
            GeometryUtils::roundToInt(_centerX),
            GeometryUtils::roundToInt(_centerY),
            static_cast<GLuint>(GeometryUtils::roundToUInt(_radius)),
            GeometryConstants::COLOR_PREVIEW.r,
            GeometryConstants::COLOR_PREVIEW.g,
            GeometryConstants::COLOR_PREVIEW.b);
        glLineWidth(GeometryConstants::DEFAULT_LINE_WIDTH);
    } else if (_hasCompletedCircle) {
        // Original circle: thick blue
        glLineWidth(GeometryConstants::THICK_LINE_WIDTH);
        drawCircle(
            GeometryUtils::roundToInt(_result.centerX),
            GeometryUtils::roundToInt(_result.centerY),
            static_cast<GLuint>(GeometryUtils::roundToUInt(_result.radius)),
            GeometryConstants::COLOR_BLUE.r,
            GeometryConstants::COLOR_BLUE.g,
            GeometryConstants::COLOR_BLUE.b);
        glLineWidth(GeometryConstants::DEFAULT_LINE_WIDTH);

        // Inner and outer circles: thin red (only if at least one grid point was selected)
        if (_result.hasInnerOuter) {
            glLineWidth(GeometryConstants::THIN_LINE_WIDTH);
            drawCircle(
                GeometryUtils::roundToInt(_result.centerX),
                GeometryUtils::roundToInt(_result.centerY),
                static_cast<GLuint>(GeometryUtils::roundToUInt(_result.innerRadius)),
                GeometryConstants::COLOR_RED.r,
                GeometryConstants::COLOR_RED.g,
                GeometryConstants::COLOR_RED.b);
            drawCircle(
                GeometryUtils::roundToInt(_result.centerX),
                GeometryUtils::roundToInt(_result.centerY),
                static_cast<GLuint>(GeometryUtils::roundToUInt(_result.outerRadius)),
                GeometryConstants::COLOR_RED.r,
                GeometryConstants::COLOR_RED.g,
                GeometryConstants::COLOR_RED.b);
            glLineWidth(GeometryConstants::DEFAULT_LINE_WIDTH);
        }
    }

    // 5. Swap buffers
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    ensureGridInitialized();

    if (state == GLUT_DOWN) {
        // Store exact mouse position (do NOT snap to grid) and reset previous result
        _centerX = static_cast<double>(x);
        _centerY = static_cast<double>(y);
        _radius = 0.0;
        _dragging = true;
        resetAll();
        refresh();
    } else if (state == GLUT_UP && _dragging) {
        _radius = GeometryUtils::distance(_centerX, _centerY, static_cast<double>(x), static_cast<double>(y));
        _dragging = false;

        _result = CircleRasterizer::rasterize(_grid, _centerX, _centerY, _radius);
        for (size_t i = 0; i < _result.selectedIndices.size(); ++i) {
            _grid.setPointSelected(_result.selectedIndices[i], true);
        }
        _hasCompletedCircle = true;

        std::cout << std::fixed << std::setprecision(1)
                  << "center               : (" << _result.centerX << ", " << _result.centerY << ")\n"
                  << std::setprecision(2)
                  << "radius               : " << _result.radius << " px\n"
                  << "selected grid points : " << _result.selectedIndices.size() << "\n";
        if (_result.hasInnerOuter) {
            std::cout << "inner radius (min d) : " << _result.innerRadius << "\n"
                      << "outer radius (max d) : " << _result.outerRadius << "\n";
        } else {
            std::cout << "inner/outer radii    : none (empty selection)\n";
        }
        std::cout << "grid spacing         : " << _grid.spacing()
                  << " px   snap gate : " << (0.75 * _grid.spacing()) << " px\n"
                  << "------------------------------------------------------------" << std::endl;

        refresh();
    }
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (!_dragging) {
        return;
    }

    _radius = GeometryUtils::distance(_centerX, _centerY, static_cast<double>(x), static_cast<double>(y));
    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int /*x*/, int /*y*/)
{
    switch (key) {
    case 27: // ESC
        std::exit(0);
        break;
    case 'c':
    case 'C':
        _dragging = false;
        resetAll();
        refresh();
        break;
    default:
        break;
    }
}
