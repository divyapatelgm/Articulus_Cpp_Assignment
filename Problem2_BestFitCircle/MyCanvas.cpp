// MyCanvas.cpp
// Purpose: Implementation of Problem 2 (Best-Fit Circle) UI and rendering coordination.
// Author: Divya Patel G M

#include "MyCanvas.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>

MyCanvas::MyCanvas()
    : _grid(GeometryConstants::GRID_SIZE, GeometryConstants::GRID_SIZE)
    , _gridInitialized(false)
    , _hasFittedCircle(false)
    , _statusMessage("")
    , _statusIsError(false)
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

void MyCanvas::drawStatusText(const std::string& text, unsigned char r, unsigned char g, unsigned char b)
{
    if (text.empty()) {
        return;
    }
    glColor3ub(r, g, b);
    // OpenGL projection in Canvas::reshape has bottom-left origin; y=12 places text along bottom margin.
    glRasterPos2i(10, 12);
    for (size_t i = 0; i < text.size(); ++i) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, text[i]);
    }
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
        // Re-center the 20x20 grid while preserving selected points.
        _grid.updateLayout(static_cast<double>(width), static_cast<double>(height));
        if (_hasFittedCircle) {
            _fitResult = CircleFitter::fit(_grid.getSelectedCoordinates());
            _hasFittedCircle = _fitResult.valid;
        }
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

    // 3. Draw selected points in blue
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

    // 4. Draw best-fit circle if valid (round double center/radius only at draw time)
    if (_hasFittedCircle && _fitResult.valid) {
        glLineWidth(GeometryConstants::THICK_LINE_WIDTH);
        drawCircle(
            GeometryUtils::roundToInt(_fitResult.cx),
            GeometryUtils::roundToInt(_fitResult.cy),
            static_cast<GLuint>(GeometryUtils::roundToUInt(_fitResult.r)),
            GeometryConstants::COLOR_BLUE.r,
            GeometryConstants::COLOR_BLUE.g,
            GeometryConstants::COLOR_BLUE.b);
        glLineWidth(GeometryConstants::DEFAULT_LINE_WIDTH);
    }

    // Draw status / error message if any
    if (!_statusMessage.empty()) {
        if (_statusIsError) {
            drawStatusText(_statusMessage,
                           GeometryConstants::COLOR_RED.r,
                           GeometryConstants::COLOR_RED.g,
                           GeometryConstants::COLOR_RED.b);
        } else {
            drawStatusText(_statusMessage,
                           GeometryConstants::COLOR_GRAY.r,
                           GeometryConstants::COLOR_GRAY.g,
                           GeometryConstants::COLOR_GRAY.b);
        }
    }

    // 5. Swap buffers
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
        return;
    }

    ensureGridInitialized();

    const int nearestIdx = _grid.findNearestPoint(static_cast<double>(x), static_cast<double>(y));
    if (nearestIdx >= 0) {
        _grid.togglePoint(nearestIdx);
        _statusMessage.clear();
        _statusIsError = false;
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int /*x*/, int /*y*/)
{
    ensureGridInitialized();

    switch (key) {
    case 27: // ESC
        std::exit(0);
        break;

    case 'g':
    case 'G':
    {
        const std::vector<Point2D> selectedPts = _grid.getSelectedCoordinates();
        _fitResult = CircleFitter::fit(selectedPts);
        if (_fitResult.valid) {
            _hasFittedCircle = true;
            _statusMessage.clear();
            _statusIsError = false;
            std::cout << std::fixed << std::setprecision(1)
                      << "selected grid points : " << selectedPts.size() << "\n"
                      << "best-fit center      : (" << _fitResult.cx << ", " << _fitResult.cy << ")\n"
                      << std::setprecision(2)
                      << "best-fit radius      : " << _fitResult.r << " px\n"
                      << "grid spacing         : " << _grid.spacing()
                      << " px   select threshold : " << _grid.selectionThreshold() << " px\n"
                      << "------------------------------------------------------------" << std::endl;
        } else {
            _hasFittedCircle = false;
            _statusMessage = _fitResult.message;
            _statusIsError = true;
            std::cout << _fitResult.message << std::endl;
        }
        refresh();
        break;
    }

    case 'c':
    case 'C':
        _grid.resetSelection();
        _hasFittedCircle = false;
        _fitResult = CircleFitResult();
        _statusMessage.clear();
        _statusIsError = false;
        std::cout << "Grid cleared." << std::endl;
        refresh();
        break;

    default:
        break;
    }
}
