# Algorithm Explanation

**Candidate:** Divya Patel G M  
**Project:** Articulus Software Engineer (C++) Assignment

---

## 1. Shared Foundation: 20 × 20 Grid & Coordinate Mapping (`GridModel`)

### Grid Generation
`GridModel::initialize(canvasWidth, canvasHeight, margin)` creates `20 × 20 = 400` points, each storing `(row, col, x, y, selected)` with `selected = false`.
- Usable dimensions: `usableWidth = canvasWidth - 2 * margin`, `usableHeight = canvasHeight - 2 * margin`.
- Uniform spacing:
  `spacing = max(MIN_GRID_SPACING, min(usableWidth / 19, usableHeight / 19))`
  where `MIN_GRID_SPACING = 14.0` px is strictly greater than `DEFAULT_POINT_SIZE = 10.0` px so adjacent points never overlap visually. At the default `600 × 600` window with `margin = 34.0`, `spacing = 28.0` px (at the starter `400 × 400` size, `spacing ≈ 17.5` px). Because spacing is clamped to `14.0` px, windows smaller than `~270 × 270` px will cause the grid to overflow the margins.
- Centering:
  `startX = (canvasWidth - 19 * spacing) / 2`
  `startY = (canvasHeight - 19 * spacing) / 2`

### Coordinate Mapping
- `gridToCanvas(row, col)` maps logical indices to pixel coordinates:
  `x = startX + col * spacing`
  `y = startY + row * spacing`
- `canvasToGrid(x, y, outRow, outCol)` delegates to `findNearestPoint(x, y)`, which performs a linear scan over all 400 points and returns `-1` if the nearest distance exceeds `0.45 * spacing` (`SELECTION_THRESHOLD_FACTOR`). Clicks far from any grid point are ignored.

### Window Resizing
`MyCanvas::reshape(width, height)` calls `Canvas::reshape(width, height)` and then `GridModel::updateLayout(width, height)`, which recomputes centered `(x, y)` coordinates while preserving each point's `selected` flag. In Problem 1, `reshape()` calls `resetAll()` to clear both the transient pixel-space circles and the grid selection flags so no orphan blue points remain without a circle; in Problem 2 and Extra Credit, an active fit is recomputed from the updated point coordinates.

---

## 2. Problem 1: Circle Rasterization (`CircleRasterizer`)

### Framework Extension (Mouse Drag)
The starter `Canvas` registered `glutMouseFunc` and `glutKeyboardFunc` but not mouse motion. We added:
1. `virtual void onMouseMotion(int, int) {}` in `Canvas.h`.
2. Static forwarder `MotionFunc(int x, int y)` in `Canvas.cpp`.
3. `glutMotionFunc(MotionFunc)` in `Canvas::create()`.
4. Override `MyCanvas::onMouseMotion(int x, int y)` in Problem 1.

`Canvas` uses a top-left origin and performs the Y-flip (`_height - cy`) internally inside `drawPoint()` and `drawCircle()`, so `MotionFunc` forwards raw GLUT `(x, y)` directly to match `MouseFunc`.

### Radius Calculation & Draw-Time Rounding
- On `GLUT_LEFT_BUTTON` `GLUT_DOWN`, the exact mouse position `(centerX, centerY)` is stored as `double` (**not** snapped to the grid), and any previous result is reset.
- During drag (`onMouseMotion`), the Euclidean radius is updated as `double`:
  `r = sqrt((x - centerX)^2 + (y - centerY)^2)`
- Because `Canvas::drawCircle(GLint cx, GLint cy, GLuint radius, ...)` accepts integer coordinates and radius, all geometry calculations stay in `double` and are rounded only at draw time via `GeometryUtils::roundToInt()` / `roundToUInt()`.

### Point-Selection Strategy (Documented Interpretation)
We evaluated two standard strategies:
- **Strategy A (Tolerance Band):** Select all grid points with `|d_i - r| <= tolerance`. If `tolerance = 0.5 * spacing`, the band width is a full grid spacing, producing thick multi-point bands; if tightened, diagonal gaps appear because cell half-diagonals are `(sqrt(2)/2) * spacing ≈ 0.707 * spacing`.
- **Strategy B (Angular Sectors with Proximity Gate — Shipped):** Sample `N = clamp(ceil(2 * PI * r / (0.4 * spacing)), 72, 1440)` angles `theta_k` in `[0, 2*PI)`. For each ideal circumference point `(cx + r * cos(theta_k), cy + r * sin(theta_k))`, find the nearest grid point within `maxSnapDist = 0.75 * spacing` and deduplicate indices.
  - **Zero-radius handling:** When `r <= 1e-6`, a zero-radius circle has no circumference, so `rasterize()` returns an empty selection (`hasInnerOuter = false`) without crashing.
  - **Justification:** `0.75 * spacing` exceeds the cell half-diagonal (`0.7071 * spacing`), guaranteeing a continuous (8-connected) ring inside the grid with no gaps, while preventing arcs outside the grid from grabbing distant boundary points. (Adjacent corner points can occasionally be included near 45° diagonals.)
  - **Observed sample counts (from `tests/geometry_tests.cpp` on 600 × 600 grid, spacing = 28 px):**
    - `r = 0` → 0 points (empty selection)
    - `r = 10` → 4 points
    - `r = 55` → 16 points
    - `r = 130` → 32 points
    - `r = 240` → 62 points

### Inner and Outer Circles (Documented Interpretation)
For the set of `k` selected grid points `P_1, ..., P_k`, let `d_i = sqrt((x_i - cx)^2 + (y_i - cy)^2)` be the distance from the **original exact center** `(cx, cy)`:
`r_inner = min(d_i)` and `r_outer = max(d_i)` over `1 <= i <= k`.
Both circles share `(cx, cy)`. If `k = 0` (e.g., `r = 0` or circle completely outside the grid), `hasInnerOuter` is `false` and no inner/outer circles are drawn.

---

## 3. Problem 2: Best-Fit Circle (`CircleFitter`)

### Point-Selection Process
1. Left-clicking calls `GridModel::findNearestPoint(x, y)` (linear scan over 400 points).
2. If the click is within `0.45 * spacing` of a grid point, that point toggles between unselected (gray) and selected (blue) and the canvas redraws; clicks beyond the threshold are ignored.
3. Pressing `G` / `g` collects all selected `(x, y)` coordinates and runs `CircleFitter::fit()`, drawing the fitted circle in thick blue while keeping selected points visible.
4. Pressing `C` / `c` resets all 400 points to gray and clears the fitted circle.

### Algebraic Least-Squares Derivation (Kåsa Method)
A circle `(x - a)^2 + (y - b)^2 = r^2` expands to:
`x^2 + y^2 + A*x + B*y + C = 0`, where `a = -A / 2`, `b = -B / 2`, `r = sqrt((A^2 + B^2)/4 - C)`.

For numerical stability with pixel coordinates, we first translate all `n` selected points by their centroid `(meanX, meanY)`:
`u_i = x_i - meanX`, `v_i = y_i - meanY`.
Minimizing `E(A, B, C) = sum_{i=1..n} (u_i^2 + v_i^2 + A*u_i + B*v_i + C)^2` by setting partial derivatives to zero yields the 3 × 3 normal equations:

```text
[ sum(u_i^2)    sum(u_i*v_i)  sum(u_i) ] [ A ]     [ -sum(u_i * (u_i^2 + v_i^2)) ]
[ sum(u_i*v_i)  sum(v_i^2)    sum(v_i) ] [ B ]  =  [ -sum(v_i * (u_i^2 + v_i^2)) ]
[ sum(u_i)      sum(v_i)      n        ] [ C ]     [ -sum(u_i^2 + v_i^2)         ]
```

### Gaussian Elimination with Partial Pivoting
We solve the 3 × 3 system `M * [A, B, C]^T = rhs` in three steps:
1. **Partial pivot search:** For each column `col`, find the row `pivotRow >= col` with the largest `|M[row][col]|`; if below `COLLINEAR_EPSILON * max(1.0, maxEntry)`, reject as singular/collinear.
2. **Row swap & forward elimination:** Swap `col` with `pivotRow` in both `M` and `rhs`, then eliminate entries below the diagonal.
3. **Back-substitution:** Solve for `C`, then `B`, then `A` from bottom row to top, and translate the center back: `cx = meanX - A / 2`, `cy = meanY - B / 2`.

### Invalid-Input & Degeneracy Handling
- **0, 1, or 2 points:** Rejected immediately (`InsufficientPoints`).
- **Non-finite coordinates:** Rejected via `std::isfinite` (`NonFiniteInput`).
- **Duplicate / coincident points:** Distinct point count `< 3` or spatial spread `<= COLLINEAR_EPSILON` (`1e-6`) rejected (`DuplicateOrDegeneratePoints`).
- **Collinear / nearly collinear points:** Detected during Gaussian elimination when any pivot `<= COLLINEAR_EPSILON * max(1.0, maxEntry)` (`CollinearOrSingular`).
- **Non-positive radius or overflow:** Rejected if `r^2 <= 1e-9` or any output is non-finite.

---

## 4. Extra Credit: Best-Fit Ellipse (`EllipseFitter`)

The `Extra_Credit` project is isolated from `Problem2_BestFitCircle` and supports both **`G`/`g`** (Kåsa best-fit circle) and **`E`/`e`** (Halíř–Flusser best-fit ellipse), storing both results separately and replacing the active shape when switching between `G` and `E` (`C`/`c` clears both).

We implement the **Halíř–Flusser (1998)** numerically stable direct least-squares ellipse fit for the general conic `A*x^2 + B*x*y + C*y^2 + D*x + E*y + F = 0` subject to the ellipse-specific quadratic constraint `4*A*C - B^2 = 1`:
1. Require `n >= 5` finite points; normalize coordinates by centroid and RMS scale for conditioning.
2. Partition the design matrix into `D1 = [u^2, u*v, v^2]` and `D2 = [u, v, 1]`, forming scatter matrices `S1 = D1^T * D1`, `S2 = D1^T * D2`, `S3 = D2^T * D2`.
3. Invert `S3` (3 × 3) via Gauss-Jordan elimination with partial pivoting (rejects collinear/rank-deficient inputs).
4. Reduce to the 3 × 3 constrained eigensystem `M * a1 = lambda * a1` where `M = C1^-1 * (S1 - S2 * S3^-1 * S2^T)`.
5. Solve the 3 × 3 characteristic cubic `det(M - lambda*I) = 0` analytically (with Newton-Raphson polishing), extract each real root's nullspace vector `a1`, and select the eigenvector satisfying `4*a1*c1 - b1^2 > 0` with minimal algebraic residual.
6. Un-normalize back to canvas coordinates and extract center `(cx, cy)`, semi-axes `(a, b)`, and rotation angle `theta` from the 2 × 2 quadratic form eigen-decomposition.

---

## 5. Time & Space Complexity

| Operation | Time Complexity | Notes |
|---|---|---|
| Grid generation (`GridModel::initialize`) | `O(400)` | 20 × 20 fixed grid |
| Frame rendering (`MyCanvas::display`) | `O(400)` | Base grid + selected points + circles |
| Nearest-point lookup (`findNearestPoint`) | `O(400)` per click | Linear scan with squared-distance threshold |
| Circle rasterization (`CircleRasterizer::rasterize`) | `O(400 * N_sectors)` | Scans 400 points per sector (`N_sectors <= 1440`, bounded constant cost; could be `O(N_sectors)` via `round((x - startX) / spacing)`) |
| Inner / outer radii | `O(k)` | `k` = number of selected points (`k <= 400`) |
| Circle fit (`CircleFitter::fit`) | `O(n) + O(1)` | `O(n)` sum accumulation + constant 3 × 3 solve |
| Ellipse fit (`EllipseFitter::fit`) | `O(n) + O(1)` | `O(n)` scatter accumulation + constant 3 × 3 solve |
| Circle / ellipse drawing | `O(72)` segments | Fixed 72-slice `GL_LINE_LOOP` |
