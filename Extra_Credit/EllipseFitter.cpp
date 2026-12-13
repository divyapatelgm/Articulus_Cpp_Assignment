// EllipseFitter.cpp
// Purpose: Implementation of Halir-Flusser direct least-squares ellipse fitting.
// Author: Divya Patel G M

#include "EllipseFitter.h"
#include <algorithm>
#include <cmath>

namespace
{
    // Inverts a 3x3 matrix using Gauss-Jordan elimination with partial pivoting.
    bool invert3x3(const double in[3][3], double out[3][3])
    {
        double a[3][6];
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                a[r][c] = in[r][c];
                a[r][c + 3] = (r == c) ? 1.0 : 0.0;
            }
        }

        for (int col = 0; col < 3; ++col) {
            int pivotRow = col;
            double maxVal = std::fabs(a[col][col]);
            for (int r = col + 1; r < 3; ++r) {
                const double v = std::fabs(a[r][col]);
                if (v > maxVal) {
                    maxVal = v;
                    pivotRow = r;
                }
            }

            if (maxVal <= 1e-12) {
                return false;
            }

            if (pivotRow != col) {
                for (int c = 0; c < 6; ++c) {
                    std::swap(a[col][c], a[pivotRow][c]);
                }
            }

            const double invPivot = 1.0 / a[col][col];
            for (int c = 0; c < 6; ++c) {
                a[col][c] *= invPivot;
            }

            for (int r = 0; r < 3; ++r) {
                if (r == col) {
                    continue;
                }
                const double factor = a[r][col];
                for (int c = 0; c < 6; ++c) {
                    a[r][c] -= factor * a[col][c];
                }
            }
        }

        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                out[r][c] = a[r][c + 3];
            }
        }
        return true;
    }

    // Finds real roots of lambda^3 + p*lambda^2 + q*lambda + r = 0.
    int solveCubicRealRoots(double p, double q, double r, double roots[3])
    {
        const double a = q - (p * p) / 3.0;
        const double b = (2.0 * p * p * p - 9.0 * p * q + 27.0 * r) / 27.0;
        const double disc = (b * b) / 4.0 + (a * a * a) / 27.0;
        const double shift = p / 3.0;

        int count = 0;
        if (disc <= 1e-12) {
            // Three real roots
            if (std::fabs(a) <= 1e-15 && std::fabs(b) <= 1e-15) {
                roots[0] = -shift;
                count = 1;
            } else {
                const double rad = std::sqrt(std::max(0.0, -a / 3.0));
                const double denom = std::sqrt(std::max(1e-30, -(a * a * a) / 27.0));
                double cosArg = -0.5 * b / denom;
                if (cosArg > 1.0) cosArg = 1.0;
                if (cosArg < -1.0) cosArg = -1.0;
                const double phi = std::acos(cosArg);
                for (int k = 0; k < 3; ++k) {
                    roots[k] = 2.0 * rad * std::cos((phi + 2.0 * GeometryConstants::PI * k) / 3.0) - shift;
                }
                count = 3;
            }
        } else {
            // One real root
            const double sqrtD = std::sqrt(disc);
            const double u = -0.5 * b + sqrtD;
            const double v = -0.5 * b - sqrtD;
            const double cu = (u >= 0.0) ? std::pow(u, 1.0 / 3.0) : -std::pow(-u, 1.0 / 3.0);
            const double cv = (v >= 0.0) ? std::pow(v, 1.0 / 3.0) : -std::pow(-v, 1.0 / 3.0);
            roots[0] = (cu + cv) - shift;
            count = 1;
        }

        // Newton-Raphson polish for each real root
        for (int i = 0; i < count; ++i) {
            double x = roots[i];
            for (int iter = 0; iter < 5; ++iter) {
                const double fx = ((x + p) * x + q) * x + r;
                const double dfx = (3.0 * x + 2.0 * p) * x + q;
                if (std::fabs(dfx) <= 1e-14) {
                    break;
                }
                x -= fx / dfx;
            }
            roots[i] = x;
        }

        return count;
    }

    // Computes a unit nullspace vector of a 3x3 matrix K (assumed rank <= 2).
    bool nullspaceVector3x3(const double K[3][3], double out[3])
    {
        const double* r0 = K[0];
        const double* r1 = K[1];
        const double* r2 = K[2];

        double candidates[3][3];
        // r0 x r1
        candidates[0][0] = r0[1] * r1[2] - r0[2] * r1[1];
        candidates[0][1] = r0[2] * r1[0] - r0[0] * r1[2];
        candidates[0][2] = r0[0] * r1[1] - r0[1] * r1[0];
        // r1 x r2
        candidates[1][0] = r1[1] * r2[2] - r1[2] * r2[1];
        candidates[1][1] = r1[2] * r2[0] - r1[0] * r2[2];
        candidates[1][2] = r1[0] * r2[1] - r1[1] * r2[0];
        // r0 x r2
        candidates[2][0] = r0[1] * r2[2] - r0[2] * r2[1];
        candidates[2][1] = r0[2] * r2[0] - r0[0] * r2[2];
        candidates[2][2] = r0[0] * r2[1] - r0[1] * r2[0];

        int bestIdx = -1;
        double bestNormSq = 1e-24;
        for (int i = 0; i < 3; ++i) {
            const double nSq = candidates[i][0] * candidates[i][0] +
                               candidates[i][1] * candidates[i][1] +
                               candidates[i][2] * candidates[i][2];
            if (nSq > bestNormSq) {
                bestNormSq = nSq;
                bestIdx = i;
            }
        }

        if (bestIdx < 0) {
            return false;
        }

        const double invNorm = 1.0 / std::sqrt(bestNormSq);
        out[0] = candidates[bestIdx][0] * invNorm;
        out[1] = candidates[bestIdx][1] * invNorm;
        out[2] = candidates[bestIdx][2] * invNorm;
        return true;
    }
}

EllipseFitResult EllipseFitter::fit(const std::vector<Point2D>& points)
{
    EllipseFitResult result;
    const size_t n = points.size();

    if (n < 5) {
        result.status = EllipseFitStatus::InsufficientPoints;
        result.message = "Cannot fit ellipse: need at least 5 points.";
        return result;
    }

    double sumX = 0.0;
    double sumY = 0.0;
    for (size_t i = 0; i < n; ++i) {
        if (!GeometryUtils::isFiniteValue(points[i].x) ||
            !GeometryUtils::isFiniteValue(points[i].y)) {
            result.status = EllipseFitStatus::NonFiniteInput;
            result.message = "Cannot fit ellipse: input contains non-finite coordinates.";
            return result;
        }
        sumX += points[i].x;
        sumY += points[i].y;
    }

    const double meanX = sumX / static_cast<double>(n);
    const double meanY = sumY / static_cast<double>(n);

    double varX = 0.0;
    double varY = 0.0;
    for (size_t i = 0; i < n; ++i) {
        const double dx = points[i].x - meanX;
        const double dy = points[i].y - meanY;
        varX += dx * dx;
        varY += dy * dy;
    }

    const double scale = std::sqrt(std::max(varX, varY) / static_cast<double>(n));
    if (scale <= GeometryConstants::COLLINEAR_EPSILON) {
        result.status = EllipseFitStatus::DegeneratePoints;
        result.message = "Cannot fit ellipse: points are coincident or degenerate.";
        return result;
    }

    // Build scatter matrices S1 (3x3), S2 (3x3), S3 (3x3) in normalized coordinates (u, v)
    double S1[3][3] = { { 0.0 } };
    double S2[3][3] = { { 0.0 } };
    double S3[3][3] = { { 0.0 } };

    for (size_t i = 0; i < n; ++i) {
        const double u = (points[i].x - meanX) / scale;
        const double v = (points[i].y - meanY) / scale;
        const double d1[3] = { u * u, u * v, v * v };
        const double d2[3] = { u, v, 1.0 };

        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                S1[r][c] += d1[r] * d1[c];
                S2[r][c] += d1[r] * d2[c];
                S3[r][c] += d2[r] * d2[c];
            }
        }
    }

    double S3Inv[3][3];
    if (!invert3x3(S3, S3Inv)) {
        result.status = EllipseFitStatus::SingularSystem;
        result.message = "Cannot fit ellipse: points are collinear or rank-deficient.";
        return result;
    }

    // T = -S3^-1 * S2^T
    double T[3][3] = { { 0.0 } };
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            double s = 0.0;
            for (int k = 0; k < 3; ++k) {
                s += S3Inv[r][k] * S2[c][k]; // S2^T[k][c] = S2[c][k]
            }
            T[r][c] = -s;
        }
    }

    // M_raw = S1 + S2 * T
    double Mraw[3][3] = { { 0.0 } };
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            double s = S1[r][c];
            for (int k = 0; k < 3; ++k) {
                s += S2[r][k] * T[k][c];
            }
            Mraw[r][c] = s;
        }
    }

    // M = C1^-1 * M_raw
    double M[3][3];
    for (int c = 0; c < 3; ++c) {
        M[0][c] = 0.5 * Mraw[2][c];
        M[1][c] = -Mraw[1][c];
        M[2][c] = 0.5 * Mraw[0][c];
    }

    // Characteristic polynomial of 3x3 matrix M:
    // lambda^3 + p*lambda^2 + q*lambda + r = 0
    const double traceM = M[0][0] + M[1][1] + M[2][2];
    const double minorSum =
        (M[0][0] * M[1][1] - M[0][1] * M[1][0]) +
        (M[1][1] * M[2][2] - M[1][2] * M[2][1]) +
        (M[0][0] * M[2][2] - M[0][2] * M[2][0]);
    const double detM =
        M[0][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]) -
        M[0][1] * (M[1][0] * M[2][2] - M[1][2] * M[2][0]) +
        M[0][2] * (M[1][0] * M[2][1] - M[1][1] * M[2][0]);

    double roots[3] = { 0.0, 0.0, 0.0 };
    const int numRoots = solveCubicRealRoots(-traceM, minorSum, -detM, roots);

    bool foundValidA1 = false;
    double bestA1[3] = { 0.0, 0.0, 0.0 };
    double bestResidual = 0.0;

    for (int i = 0; i < numRoots; ++i) {
        double K[3][3];
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                K[r][c] = M[r][c] - ((r == c) ? roots[i] : 0.0);
            }
        }

        double cand[3];
        if (!nullspaceVector3x3(K, cand)) {
            continue;
        }

        const double cond = 4.0 * cand[0] * cand[2] - cand[1] * cand[1];
        if (cond > 1e-12) {
            // Normalize so 4*a*c - b^2 = 1
            const double invSqrtCond = 1.0 / std::sqrt(cond);
            cand[0] *= invSqrtCond;
            cand[1] *= invSqrtCond;
            cand[2] *= invSqrtCond;

            // Compute algebraic energy cand^T * Mraw * cand
            double energy = 0.0;
            for (int r = 0; r < 3; ++r) {
                for (int c = 0; c < 3; ++c) {
                    energy += cand[r] * Mraw[r][c] * cand[c];
                }
            }

            if (!foundValidA1 || energy < bestResidual) {
                foundValidA1 = true;
                bestResidual = energy;
                bestA1[0] = cand[0];
                bestA1[1] = cand[1];
                bestA1[2] = cand[2];
            }
        }
    }

    if (!foundValidA1) {
        result.status = EllipseFitStatus::NotAnEllipse;
        result.message = "Cannot fit ellipse: points do not form a valid ellipse (4AC - B^2 <= 0).";
        return result;
    }

    // a2 = T * a1 = [d, e, f]^T
    double a2[3] = { 0.0, 0.0, 0.0 };
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            a2[r] += T[r][c] * bestA1[c];
        }
    }

    // Un-normalize conic coefficients from (u, v) back to (x, y)
    const double invS = 1.0 / scale;
    const double invS2 = invS * invS;

    double A = bestA1[0] * invS2;
    double B = bestA1[1] * invS2;
    double C = bestA1[2] * invS2;
    double D = a2[0] * invS - 2.0 * A * meanX - B * meanY;
    double E = a2[1] * invS - 2.0 * C * meanY - B * meanX;
    double F = a2[2] + A * meanX * meanX + B * meanX * meanY + C * meanY * meanY -
               (a2[0] * invS) * meanX - (a2[1] * invS) * meanY;

    // Ensure A + C > 0
    if (A + C < 0.0) {
        A = -A; B = -B; C = -C; D = -D; E = -E; F = -F;
    }

    const double denom = B * B - 4.0 * A * C;
    if (denom >= -1e-12) {
        result.status = EllipseFitStatus::NotAnEllipse;
        result.message = "Cannot fit ellipse: conic is parabolic or hyperbolic.";
        return result;
    }

    const double cx = (2.0 * C * D - B * E) / denom;
    const double cy = (2.0 * A * E - B * D) / denom;
    const double Fc = A * cx * cx + B * cx * cy + C * cy * cy + D * cx + E * cy + F;
    const double num = -Fc;

    const double traceAC = A + C;
    const double discAC = std::sqrt((A - C) * (A - C) + B * B);
    const double lambda1 = 0.5 * (traceAC - discAC); // smaller eigenvalue -> semi-major
    const double lambda2 = 0.5 * (traceAC + discAC); // larger eigenvalue -> semi-minor

    if (num <= 1e-12 || lambda1 <= 1e-12 || lambda2 <= 1e-12) {
        result.status = EllipseFitStatus::NotAnEllipse;
        result.message = "Cannot fit ellipse: degenerate imaginary or zero-area ellipse.";
        return result;
    }

    const double semiMajor = std::sqrt(num / lambda1);
    const double semiMinor = std::sqrt(num / lambda2);

    // Eigenvector for lambda1 (semi-major axis direction)
    const double v1x = C - lambda1;
    const double v1y = -0.5 * B;
    const double v2x = -0.5 * B;
    const double v2y = A - lambda1;
    double angleRad = 0.0;
    if (v1x * v1x + v1y * v1y >= v2x * v2x + v2y * v2y) {
        angleRad = std::atan2(v1y, v1x);
    } else {
        angleRad = std::atan2(v2y, v2x);
    }

    if (!GeometryUtils::isFiniteValue(cx) ||
        !GeometryUtils::isFiniteValue(cy) ||
        !GeometryUtils::isFiniteValue(semiMajor) ||
        !GeometryUtils::isFiniteValue(semiMinor) ||
        !GeometryUtils::isFiniteValue(angleRad)) {
        result.status = EllipseFitStatus::NonFiniteResult;
        result.message = "Cannot fit ellipse: non-finite ellipse parameters.";
        return result;
    }

    result.valid = true;
    result.cx = cx;
    result.cy = cy;
    result.semiMajor = semiMajor;
    result.semiMinor = semiMinor;
    result.angleRad = angleRad;
    result.status = EllipseFitStatus::Success;
    result.message = "Best-fit ellipse computed successfully.";
    return result;
}
