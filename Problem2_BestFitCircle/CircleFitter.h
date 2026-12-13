// CircleFitter.h
// Purpose: Problem 2 logic — algebraic least-squares circle fit (Kasa method) using
//          centroid translation and 3x3 Gaussian elimination with partial pivoting. OpenGL-free.
// Author: Divya Patel G M

#ifndef CIRCLE_FITTER_H
#define CIRCLE_FITTER_H

#include "GeometryUtils.h"
#include <string>
#include <vector>

enum class CircleFitStatus
{
    Success,
    InsufficientPoints,
    NonFiniteInput,
    DuplicateOrDegeneratePoints,
    CollinearOrSingular,
    NonPositiveRadius,
    NonFiniteResult
};

struct CircleFitResult
{
    bool valid;
    double cx;
    double cy;
    double r;
    CircleFitStatus status;
    std::string message;

    CircleFitResult()
        : valid(false)
        , cx(0.0)
        , cy(0.0)
        , r(0.0)
        , status(CircleFitStatus::InsufficientPoints)
        , message("")
    {
    }
};

class CircleFitter
{
public:
    // Fits a circle (cx, cy, r) to the given 2D points via algebraic least squares (Kasa).
    // Returns a CircleFitResult indicating validity, fitted parameters, and diagnostic message.
    static CircleFitResult fit(const std::vector<Point2D>& points);
};

#endif // CIRCLE_FITTER_H
