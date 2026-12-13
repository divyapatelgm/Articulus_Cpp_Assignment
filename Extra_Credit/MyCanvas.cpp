// MyCanvas.cpp
// Purpose: Implementation of Extra Credit UI supporting both Best-Fit Circle (G) and Best-Fit Ellipse (E).
// Author: Divya Patel G M

#include "MyCanvas.h"
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>

MyCanvas::MyCanvas()
    : _grid(GeometryConstants::GRID_SIZE, GeometryConstants::GRID_SIZE)
    , _gridInitialized(false)
    , _hasFittedCircle(false)
    , _hasFittedEllipse(false)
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

void MyCanvas::drawEllipse(const EllipseFitResult& ellipse,
                           unsigned char r,
                           unsigned char g,
                           unsigned char b)
{
    const int numSlices = GeometryConstants::CIRCLE_SEGMENTS;
    const double deltaAngle = (2.0 * GeometryConstants::PI) / static_cast<double>(numSlices);
    const double cosTheta = std::cos(ellipse.angleRad);
    const double sinTheta = std::sin(ellipse.angleRad);

    glColor3ub(r, g, b);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < numSlices; ++i) {
        const double t = static_cast<double>(i) * deltaAngle;
        const double lx = ellipse.semiMajor * std::cos(t);
        const double ly = ellipse.semiMinor * std::sin(t);

        const double px = ellipse.cx + (lx * cosTheta - ly * sinTheta);
        const double py = ellipse.cy + (lx * sinTheta + ly * cosTheta);

        // Apply the same Y-flip and +0.5f pixel-center convention as Canvas::drawCircle
        const GLfloat glX = static_cast<GLfloat>(px + 0.5);
        const GLfloat glY = static_cast<GLfloat>((static_cast<double>(_height) - py) + 0.5);
        glVertex2f(glX, glY);
    }
    glEnd();
}

void MyCanvas::drawStatusText(const std::string& text, unsigned char r, unsigned char g, unsigned char b)
{
    if (text.empty()) {
        return;
    }
    glColor3ub(r, g, b);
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
        _grid.updateLayout(static_cast<double>(width), static_cast<double>(height));
        if (_hasFittedCircle) {
            _circleFitResult = CircleFitter::fit(_grid.getSelectedCoordinates());
            _hasFittedCircle = _circleFitResult.valid;
        }
        if (_hasFittedEllipse) {
            _ellipseFitResult = EllipseFitter::fit(_grid.getSelectedCoordinates());
            _hasFittedEllipse = _ellipseFitResult.valid;
        }
    }
}

void MyCanvas::display()
{
    ensureGridInitialized();

    clear();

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

    if (_hasFittedCircle && _circleFitResult.valid) {
        glLineWidth(GeometryConstants::THICK_LINE_WIDTH);
        drawCircle(
            GeometryUtils::roundToInt(_circleFitResult.cx),
            GeometryUtils::roundToInt(_circleFitResult.cy),
            static_cast<GLuint>(GeometryUtils::roundToUInt(_circleFitResult.r)),
            GeometryConstants::COLOR_BLUE.r,
            GeometryConstants::COLOR_BLUE.g,
            GeometryConstants::COLOR_BLUE.b);
        glLineWidth(GeometryConstants::DEFAULT_LINE_WIDTH);
    }

    if (_hasFittedEllipse && _ellipseFitResult.valid) {
        glLineWidth(GeometryConstants::THICK_LINE_WIDTH);
        drawEllipse(
            _ellipseFitResult,
            GeometryConstants::COLOR_ELLIPSE.r,
            GeometryConstants::COLOR_ELLIPSE.g,
            GeometryConstants::COLOR_ELLIPSE.b);
        glLineWidth(GeometryConstants::DEFAULT_LINE_WIDTH);
    }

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
        _circleFitResult = CircleFitter::fit(selectedPts);
        _hasFittedEllipse = false;
        if (_circleFitResult.valid) {
            _hasFittedCircle = true;
            _statusMessage.clear();
            _statusIsError = false;
            std::cout << std::fixed << std::setprecision(1)
                      << "selected grid points : " << selectedPts.size() << "\n"
                      << "best-fit center      : (" << _circleFitResult.cx << ", " << _circleFitResult.cy << ")\n"
                      << std::setprecision(2)
                      << "best-fit radius      : " << _circleFitResult.r << " px\n"
                      << "grid spacing         : " << _grid.spacing()
                      << " px   select threshold : " << _grid.selectionThreshold() << " px\n"
                      << "------------------------------------------------------------" << std::endl;
        } else {
            _hasFittedCircle = false;
            _statusMessage = _circleFitResult.message;
            _statusIsError = true;
            std::cout << _circleFitResult.message << std::endl;
        }
        refresh();
        break;
    }

    case 'e':
    case 'E':
    {
        const std::vector<Point2D> selectedPts = _grid.getSelectedCoordinates();
        _ellipseFitResult = EllipseFitter::fit(selectedPts);
        _hasFittedCircle = false;
        if (_ellipseFitResult.valid) {
            _hasFittedEllipse = true;
            _statusMessage.clear();
            _statusIsError = false;
            std::cout << std::fixed << std::setprecision(1)
                      << "selected grid points : " << selectedPts.size() << "\n"
                      << "ellipse center       : (" << _ellipseFitResult.cx << ", " << _ellipseFitResult.cy << ")\n"
                      << std::setprecision(2)
                      << "semi-major axis (a)  : " << _ellipseFitResult.semiMajor << " px\n"
                      << "semi-minor axis (b)  : " << _ellipseFitResult.semiMinor << " px\n"
                      << "rotation angle       : " << (_ellipseFitResult.angleRad * 180.0 / GeometryConstants::PI) << " deg\n"
                      << "grid spacing         : " << _grid.spacing()
                      << " px   select threshold : " << _grid.selectionThreshold() << " px\n"
                      << "------------------------------------------------------------" << std::endl;
        } else {
            _hasFittedEllipse = false;
            _statusMessage = _ellipseFitResult.message;
            _statusIsError = true;
            std::cout << _ellipseFitResult.message << std::endl;
        }
        refresh();
        break;
    }

    case 'c':
    case 'C':
        _grid.resetSelection();
        _hasFittedCircle = false;
        _hasFittedEllipse = false;
        _circleFitResult = CircleFitResult();
        _ellipseFitResult = EllipseFitResult();
        _statusMessage.clear();
        _statusIsError = false;
        std::cout << "Grid cleared." << std::endl;
        refresh();
        break;

    default:
        break;
    }
}
