// EllipseFitter.h
// Purpose: Extra Credit logic — Halir-Flusser numerically stable direct least-squares
//          ellipse fitting (4AC - B^2 > 0) with no third-party libraries and no OpenGL.
// Author: Divya Patel G M

#ifndef ELLIPSE_FITTER_H
#define ELLIPSE_FITTER_H

#include "GeometryUtils.h"
#include <string>
#include <vector>

enum class EllipseFitStatus
{
    Success,
    InsufficientPoints,
    NonFiniteInput,
    DegeneratePoints,
    SingularSystem,
    NotAnEllipse,
    NonFiniteResult
};

struct EllipseFitResult
{
    bool valid;
    double cx;
    double cy;
    double semiMajor;
    double semiMinor;
    double angleRad; // Orientation of semi-major axis in radians
    EllipseFitStatus status;
    std::string message;

    EllipseFitResult()
        : valid(false)
        , cx(0.0)
        , cy(0.0)
        , semiMajor(0.0)
        , semiMinor(0.0)
        , angleRad(0.0)
        , status(EllipseFitStatus::InsufficientPoints)
        , message("")
    {
    }
};

class EllipseFitter
{
public:
    // Fits an ellipse to >= 5 points using the Halir-Flusser direct least-squares method.
    static EllipseFitResult fit(const std::vector<Point2D>& points);
};

#endif // ELLIPSE_FITTER_H
