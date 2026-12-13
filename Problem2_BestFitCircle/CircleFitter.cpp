// CircleFitter.cpp
// Purpose: Implementation of CircleFitter (Kasa algebraic least-squares circle fit).
// Author: Divya Patel G M

#include "CircleFitter.h"
#include <algorithm>
#include <cmath>

namespace
{
    // Solves a 3x3 linear system A * x = b using Gaussian elimination with partial pivoting.
    // Returns false if any pivot is below tolerance (singular / nearly collinear system).
    bool solve3x3GaussianPartialPivoting(double A[3][3], double b[3], double x[3])
    {
        double maxEntry = 0.0;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                const double v = std::fabs(A[r][c]);
                if (v > maxEntry) {
                    maxEntry = v;
                }
            }
        }

        if (maxEntry <= GeometryConstants::NUMERICAL_EPSILON) {
            return false;
        }

        const double pivotTol = GeometryConstants::COLLINEAR_EPSILON * std::max(1.0, maxEntry);

        for (int col = 0; col < 3; ++col) {
            // Partial pivoting: choose row with largest absolute value in current column
            int pivotRow = col;
            double maxAbs = std::fabs(A[col][col]);
            for (int row = col + 1; row < 3; ++row) {
                const double val = std::fabs(A[row][col]);
                if (val > maxAbs) {
                    maxAbs = val;
                    pivotRow = row;
                }
            }

            if (maxAbs <= pivotTol) {
                return false;
            }

            if (pivotRow != col) {
                for (int c = col; c < 3; ++c) {
                    std::swap(A[col][c], A[pivotRow][c]);
                }
                std::swap(b[col], b[pivotRow]);
            }

            const double invPivot = 1.0 / A[col][col];
            for (int row = col + 1; row < 3; ++row) {
                const double factor = A[row][col] * invPivot;
                A[row][col] = 0.0;
                for (int c = col + 1; c < 3; ++c) {
                    A[row][c] -= factor * A[col][c];
                }
                b[row] -= factor * b[col];
            }
        }

        // Back-substitution
        for (int row = 2; row >= 0; --row) {
            double sum = b[row];
            for (int c = row + 1; c < 3; ++c) {
                sum -= A[row][c] * x[c];
            }
            if (std::fabs(A[row][row]) <= pivotTol) {
                return false;
            }
            x[row] = sum / A[row][row];
        }

        return true;
    }
}

CircleFitResult CircleFitter::fit(const std::vector<Point2D>& points)
{
    CircleFitResult result;
    const size_t n = points.size();

    if (n == 0) {
        result.status = CircleFitStatus::InsufficientPoints;
        result.message = "Cannot fit circle: 0 points selected (need at least 3).";
        return result;
    }
    if (n < 3) {
        result.status = CircleFitStatus::InsufficientPoints;
        result.message = "Cannot fit circle: insufficient points (need at least 3 non-collinear points).";
        return result;
    }

    // Validate finiteness and compute centroid for numerical stability
    double sumX = 0.0;
    double sumY = 0.0;
    for (size_t i = 0; i < n; ++i) {
        if (!GeometryUtils::isFiniteValue(points[i].x) ||
            !GeometryUtils::isFiniteValue(points[i].y)) {
            result.status = CircleFitStatus::NonFiniteInput;
            result.message = "Cannot fit circle: input contains non-finite coordinates.";
            return result;
        }
        sumX += points[i].x;
        sumY += points[i].y;
    }

    const double meanX = sumX / static_cast<double>(n);
    const double meanY = sumY / static_cast<double>(n);

    // Count distinct points (within numerical epsilon) and check spatial spread
    size_t distinctCount = 0;
    double maxDistSqFromMean = 0.0;
    for (size_t i = 0; i < n; ++i) {
        const double u = points[i].x - meanX;
        const double v = points[i].y - meanY;
        const double r2 = u * u + v * v;
        if (r2 > maxDistSqFromMean) {
            maxDistSqFromMean = r2;
        }
        bool isDup = false;
        for (size_t j = 0; j < i; ++j) {
            if (GeometryUtils::distanceSquared(points[i].x, points[i].y, points[j].x, points[j].y) <=
                GeometryConstants::NUMERICAL_EPSILON * GeometryConstants::NUMERICAL_EPSILON) {
                isDup = true;
                break;
            }
        }
        if (!isDup) {
            ++distinctCount;
        }
    }

    if (distinctCount < 3 || maxDistSqFromMean <= GeometryConstants::COLLINEAR_EPSILON) {
        result.status = CircleFitStatus::DuplicateOrDegeneratePoints;
        result.message = "Cannot fit circle: points are duplicate or coincident (need >= 3 distinct points).";
        return result;
    }

    // Build 3x3 normal equations in centroid-shifted coordinates (u, v):
    //   u^2 + v^2 + A*u + B*v + C = 0
    // Normal matrix M * [A, B, C]^T = rhs
    double sumU = 0.0;
    double sumV = 0.0;
    double sumU2 = 0.0;
    double sumV2 = 0.0;
    double sumUV = 0.0;
    double sumU_R2 = 0.0;
    double sumV_R2 = 0.0;
    double sumR2 = 0.0;

    for (size_t i = 0; i < n; ++i) {
        const double u = points[i].x - meanX;
        const double v = points[i].y - meanY;
        const double r2 = u * u + v * v;

        sumU += u;
        sumV += v;
        sumU2 += u * u;
        sumV2 += v * v;
        sumUV += u * v;
        sumU_R2 += u * r2;
        sumV_R2 += v * r2;
        sumR2 += r2;
    }

    double M[3][3] = {
        { sumU2, sumUV, sumU },
        { sumUV, sumV2, sumV },
        { sumU,  sumV,  static_cast<double>(n) }
    };
    double rhs[3] = { -sumU_R2, -sumV_R2, -sumR2 };
    double coeffs[3] = { 0.0, 0.0, 0.0 };

    if (!solve3x3GaussianPartialPivoting(M, rhs, coeffs)) {
        result.status = CircleFitStatus::CollinearOrSingular;
        result.message = "Cannot fit circle: points are collinear or numerically degenerate.";
        return result;
    }

    const double A = coeffs[0];
    const double B = coeffs[1];
    const double C = coeffs[2];

    const double uc = -0.5 * A;
    const double vc = -0.5 * B;
    const double radiusSq = (A * A + B * B) * 0.25 - C;

    if (!GeometryUtils::isFiniteValue(uc) ||
        !GeometryUtils::isFiniteValue(vc) ||
        !GeometryUtils::isFiniteValue(radiusSq)) {
        result.status = CircleFitStatus::NonFiniteResult;
        result.message = "Cannot fit circle: numerical overflow produced non-finite values.";
        return result;
    }

    if (radiusSq <= GeometryConstants::NUMERICAL_EPSILON) {
        result.status = CircleFitStatus::NonPositiveRadius;
        result.message = "Cannot fit circle: degenerate fit with non-positive radius.";
        return result;
    }

    const double cx = uc + meanX;
    const double cy = vc + meanY;
    const double r = std::sqrt(radiusSq);

    if (!GeometryUtils::isFiniteValue(cx) ||
        !GeometryUtils::isFiniteValue(cy) ||
        !GeometryUtils::isFiniteValue(r)) {
        result.status = CircleFitStatus::NonFiniteResult;
        result.message = "Cannot fit circle: final circle parameters are non-finite.";
        return result;
    }

    result.valid = true;
    result.cx = cx;
    result.cy = cy;
    result.r = r;
    result.status = CircleFitStatus::Success;
    result.message = "Best-fit circle computed successfully.";
    return result;
}
