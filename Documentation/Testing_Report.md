# Testing Report

**Candidate:** Divya Patel G M  
**Date:** December 13, 2026  
**Overview:** 34 automated GL-free unit tests executed (34/34 passed) and 29 interactive GUI checks verified on Windows across Problem 1, Problem 2, and Extra Credit.

> **How to read this report:** Section 1 reports automated console unit tests executed with MSVC (`tests/geometry_tests.cpp`). Sections 2–5 report interactive Windows GUI verification (backed by captured screenshots in `Documentation/Screenshots/` or live console/window runs).

---

## 1. Automated GL-Free Geometry Unit Tests (Executed)

Compiled with MSVC (`cl /nologo /W4 /EHsc /I Common`, Win32 x86) and executed via `tests\geometry_tests.exe`:

- **Result:** **34 / 34 passed** (0 warnings at `/W4`, 0 failures).
- **Coverage:**
  - `GridModel` (11 assertions): 400 points, spacing `28.0 > 10.0`, horizontal/vertical centering, initial unselected state, near vs. far click threshold (`-1` outside threshold), toggle, resize layout preservation, `resetSelection()`.
  - `CircleRasterizer` (7 assertions): zero radius (`selected=0`, empty selection), sample radii `10` (`selected=4`), `55` (`selected=16`), `130` (`selected=32`), `240` (`selected=62`), partially off-grid circle, completely outside-grid circle (empty selection safely handled).
  - `CircleFitter` (10 assertions): 3 non-collinear points exact recovery, 8 points on `(10, 10), r=5` recovered within `1e-9`, noisy points fit, rejection of 0/1/2 points, 3 collinear points, duplicate points, nearly collinear points, and non-finite (`NaN`) input.
  - `EllipseFitter` (6 assertions): horizontal, vertical, rotated (`35°`), and near-circular ellipses recovered within `1e-6`; rejection of `< 5` points and collinear points.

---

## 2. Interactive GUI Test Matrix

| Test | Expected | Actual | Status |
|---|---|---|---|
| Application startup | 20 × 20 gray grid appears centered in window | Verified in `Initial_Grid.png`: 400 gray dots centered on white canvas | **PASS** |
| Circle drag | Thin preview circle updates smoothly with cursor | Verified interactively by candidate: thin light-blue preview circle tracks cursor from exact click center | **PASS** |
| Circle rasterization | Representative grid points turn blue; thick blue original + thin red inner/outer circles appear | Verified in `Circle_Rasterization.png` and `Console_Problem1.png` | **PASS** |
| Problem 1 reset | New left-mouse-down resets previous circles and turns all points gray | Verified interactively by candidate: starting a new drag clears previous circle and selected points | **PASS** |
| Point selection | Clicking near a grid point toggles color gray ↔ blue; far clicks ignored | Verified interactively (gray ↔ blue toggle) and in `Best_Fit_Circle.png`, `Best_Fit_Circle_2.png`, `Selected_Points_Ellipse.png` | **PASS** |
| Best-fit circle | Pressing `G` computes and draws thick blue fitted circle while keeping selected points visible | Verified in `Best_Fit_Circle.png` and `Console_Problem2.png` (`center=(250.071, 305.036), r=94.2518`) | **PASS** |
| Clear command | Pressing `C` resets all points to gray and removes fitted circle | Verified interactively in `Console_Problem2.png` (`Grid cleared.`) and `resetSelection()` unit test | **PASS** |
| Invalid input | Pressing `G`/`E` with insufficient or collinear points shows error message with no crash and no bogus shape | Verified in `Invalid_Input_Circle.png` (< 3 pts), `Collinear_Input_Circle.png` (3 collinear), `Invalid_Input_Ellipse.png` (< 5 pts), `Collinear_Input_Ellipse.png` (6 collinear), and `NonEllipse_Conic_Error.png` (`4AC - B^2 <= 0`) | **PASS** |

---

## 3. Problem 1 Verification Checklist

- [x] Window displays 400 gray points in a centered 20 × 20 grid with spacing > point size (`Initial_Grid.png`)
- [x] Left-mouse-down stores exact cursor position as center (not snapped to grid)
- [x] Left-mouse-drag updates floating-point radius and thin preview circle in real time
- [x] Left-mouse-up removes preview circle and finalizes rasterization (`Circle_Rasterization.png`)
- [x] Representative grid points are highlighted in blue (`Circle_Rasterization.png`)
- [x] Original circle is drawn in thick blue (`Circle_Rasterization.png`)
- [x] Inner and outer circles are drawn in thin red around the original center (`Circle_Rasterization.png`)
- [x] Starting a second drag immediately resets all previous points and circles
- [x] Small, medium, and large circles render cleanly without gaps (unit-tested + `Circle_Rasterization.png`)
- [x] Circles near or partially outside window/grid boundaries do not crash (verified: bottom-edge `center=(377, 593), r=7.07107, selected=1`)
- [x] Zero-radius (`r = 0`) returns empty selection safely with no crash and no inner/outer circles (unit-tested; tiny-radius `r = 2.23607` verified in console)
- [x] `ESC` exits cleanly

---

## 4. Problem 2 Verification Checklist

- [x] Window starts with 400 gray points in a centered 20 × 20 grid (`Initial_Grid.png`)
- [x] Clicking near a gray point turns it blue (`Best_Fit_Circle.png`)
- [x] Clicking the same blue point again turns it back to gray
- [x] Clicking far from any grid point does nothing (verified in unit tests + interactive runs)
- [x] Pressing `G` (or `g`) computes and draws the best-fit circle (`Best_Fit_Circle.png`, `Best_Fit_Circle_2.png`)
- [x] Fitted circle visually follows the selected points; selected points remain visible (`Best_Fit_Circle.png`)
- [x] Pressing `C` (or `c`) resets all points to gray and removes the fitted circle (`Console_Problem2.png`)
- [x] Pressing `G` with 0, 1, or 2 points shows an error message and draws no circle (`Invalid_Input_Circle.png`)
- [x] Pressing `G` with 3+ collinear points rejects the fit safely and draws no circle (`Collinear_Input_Circle.png` + unit-tested in `CircleFitter`)
- [x] Repeatedly toggling points and pressing `G` recomputes the circle accurately (`Console_Problem2.png`)
- [x] `ESC` exits cleanly

---

## 5. Extra Credit Verification Checklist

- [x] `Extra_Credit` builds and runs independently without affecting Problem 2 (`Best_Fit_Ellipse.png`)
- [x] Clicking toggles points gray ↔ blue (`Selected_Points_Ellipse.png`)
- [x] Pressing `G` (or `g`) fits and draws the best-fit circle (Problem 2 behavior)
- [x] Pressing `E` (or `e`) fits and draws rotated ellipse (`Best_Fit_Ellipse.png`; horizontal/vertical/near-circular verified in unit tests)
- [x] Pressing `E` with `< 5` points or collinear/non-ellipse points shows an error message and draws no ellipse (`Invalid_Input_Ellipse.png`, `Collinear_Input_Ellipse.png`, `NonEllipse_Conic_Error.png`)
- [x] Pressing `C` resets the grid and clears any fitted circle/ellipse; `ESC` exits cleanly

---

## 6. Captured Screenshots (`Documentation/Screenshots/`)

| Filename | What It Specifies |
|---|---|
| `Initial_Grid.png` | Startup state: centered 20 × 20 grid of 400 gray points on a white canvas |
| `Circle_Rasterization.png` | Problem 1 completed result: blue representative grid points, thick blue original circle, and thin red inner/outer bounding circles |
| `Console_Problem1.png` | Problem 1 console log showing center, radius, selected count, and `r_inner` / `r_outer` |
| `Best_Fit_Circle.png` | Problem 2 best-fit circle output: thick blue fitted circle passing through selected blue grid points |
| `Best_Fit_Circle_2.png` | Problem 2 additional best-fit circle output on a different set of selected points |
| `Console_Problem2.png` | Problem 2 console log showing repeated `G` circle fits and `C` grid clears |
| `Invalid_Input_Circle.png` | Problem 2 invalid input (< 3 points): red on-screen error message with no bogus circle drawn |
| `Collinear_Input_Circle.png` | Problem 2 collinear input (3 vertical points): red on-screen error (`points are collinear or numerically degenerate`) |
| `Selected_Points_Ellipse.png` | Extra Credit point-selection state (blue selected points on the 20 × 20 gray grid) |
| `Best_Fit_Ellipse.png` | Extra Credit best-fit ellipse output: thick green rotated ellipse fitted to selected blue points |
| `Console_Extra_Credit.png` | Extra Credit console log showing fitted ellipse parameters (`center`, `a`, `b`, `angleDeg`) |
| `Invalid_Input_Ellipse.png` | Extra Credit invalid input (< 5 points): red on-screen error message with no bogus ellipse drawn |
| `Collinear_Input_Ellipse.png` | Extra Credit collinear input (6 diagonal points): red on-screen error (`points are collinear or rank-deficient`) |
| `NonEllipse_Conic_Error.png` | Extra Credit degenerate conic (`4AC - B^2 <= 0`): red on-screen error (`points do not form a valid ellipse`) |
| `Demo_Video.mp4` | Screen recording demonstrating Problem 1, Problem 2, and Extra Credit interactions |
