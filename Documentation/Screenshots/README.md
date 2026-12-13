# Screenshots & Demo Index

All captured application screenshots, console logs, and demo video in `Documentation/Screenshots/`:

| Filename | What It Shows |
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
