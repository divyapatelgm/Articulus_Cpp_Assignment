# Articulus Software Engineer (C++) Assignment

- **Candidate:** Divya Patel G M
- **Development Environment:** Windows (Win32)
- **Target IDE / Toolset:** Visual Studio 2022 (`v143`, Win32). Built and verified with MSVC (`cl` x86 from Visual Studio 2026 Developer Command Prompt, `/W4`); other Visual Studio versions (e.g., VS 2013 `v120` or VS 2019 `v142`) can be used via **Project → Retarget Projects**.
- **Dependencies:** Standard C++11 library and the supplied GLUT/OpenGL (`glut.h`, `glut32.lib`, `glut32.dll` in `Common/`). No third-party libraries are used.

---

## Folder Structure

```text
Articulus_Cpp_Assignment/
├── README.md, README.pdf
├── Common/
│   ├── GeometryUtils.h / .cpp
│   ├── GridModel.h / .cpp
│   ├── Canvas.h / .cpp
│   └── glut.h, glut32.lib, glut32.dll
├── Problem1_CircleRasterization/
│   ├── Problem1_CircleRasterization.sln / .vcxproj
│   ├── main.cpp, MyCanvas.h / .cpp
│   └── CircleRasterizer.h / .cpp
├── Problem2_BestFitCircle/
│   ├── Problem2_BestFitCircle.sln / .vcxproj
│   ├── main.cpp, MyCanvas.h / .cpp
│   └── CircleFitter.h / .cpp
├── Extra_Credit/
│   ├── Extra_Credit.sln / .vcxproj
│   ├── main.cpp, MyCanvas.h / .cpp
│   └── EllipseFitter.h / .cpp
├── tests/
│   └── geometry_tests.cpp
└── Documentation/
    ├── Algorithm_Explanation.md / .pdf
    ├── Testing_Report.md / .pdf
    └── Screenshots/
```

> Note: Shared framework files (`Canvas.h`, `Canvas.cpp`, `glut.h`, `glut32.lib`, `glut32.dll`) live in `Common/` and are referenced via relative paths (`..\Common`) by all three Visual Studio projects. A Post-Build Event copies `glut32.dll` next to each built `.exe`.

---

## Summary of Changes to Starter Code

1. **`Canvas` mouse-motion & resize support (`Common/Canvas.h`, `Common/Canvas.cpp`):**
   - Added `virtual void onMouseMotion(int, int) {}`, static forwarder `MotionFunc(int, int)`, and `glutMotionFunc(MotionFunc)` in `Canvas::create()`.
   - Made `reshape(GLuint, GLuint)` virtual so `MyCanvas` can re-center the 20 × 20 grid on window resize.
   - Enabled `glutSetCursor(GLUT_CURSOR_CROSSHAIR)` in `Canvas::create()` for precise cursor targeting.
2. **Shared `Common/` layout:** Moved `Canvas.*` and `glut.*` into `Common/` so all three projects share one copy via relative paths.
3. **Default window size (`400 × 400` → `600 × 600`):** Changed `DEFAULT_WINDOW_WIDTH` / `DEFAULT_WINDOW_HEIGHT` to `600 × 600` (grid spacing `28.0` px) for clearer visual separation and easier clicking. At the starter `400 × 400` size, spacing is `~17.5` px (still `> 10.0` px point size), and `reshape()` dynamically adapts to any resize.
4. **Project toolset (`v120` → `v143`):** Updated `.vcxproj` files from VS 2013 (`v120`) to VS 2022 (`v143`), keeping `Win32` to match `glut32.lib`.

---

## Build Steps (Windows / Visual Studio)

1. Open `Problem1_CircleRasterization\Problem1_CircleRasterization.sln` in Visual Studio.
2. Select **Debug | Win32** (or **Release | Win32**) — **Win32** is required to match the supplied 32-bit `glut32.lib` and `glut32.dll`.
3. If your installed Visual Studio uses a different toolset, right-click the solution → **Retarget solution**.
4. Build via **Build → Build Solution** (`Ctrl+Shift+B`). The Post-Build Event automatically copies `..\Common\glut32.dll` into `Debug\` or `Release\`.
5. Repeat steps 1–4 for `Problem2_BestFitCircle\Problem2_BestFitCircle.sln` and (optionally) `Extra_Credit\Extra_Credit.sln`.

### Building & Running GL-Free Unit Tests
From the repository root in a Visual Studio Developer Command Prompt (`x86`):

```cmd
cl /nologo /W4 /EHsc /I Common /Fo:tests\ /Fe:tests\geometry_tests.exe tests\geometry_tests.cpp Common\GeometryUtils.cpp Common\GridModel.cpp Problem1_CircleRasterization\CircleRasterizer.cpp Problem2_BestFitCircle\CircleFitter.cpp Extra_Credit\EllipseFitter.cpp
tests\geometry_tests.exe
```

---

## Run Steps & Controls

### Problem 1: Circle Rasterization
Run `Problem1_CircleRasterization.exe` (`Ctrl+F5` in Visual Studio or from `Problem1_CircleRasterization\Debug\`).
- **Left Mouse Down:** Sets the exact circle center (not snapped to the grid) and resets any previous circle/selection.
- **Left Mouse Drag:** Updates the floating-point (`double`) radius and displays a thin preview circle.
- **Left Mouse Up:** Removes the preview, rasterizes the circle onto the 20 × 20 grid (blue selected points), and draws the original circle (thick blue) along with inner and outer bounding circles (thin red).
- **`C` / `c`:** Optional manual clear.
- **`ESC`:** Exit the application.

### Problem 2: Best-Fit Circle
Run `Problem2_BestFitCircle.exe`.
- **Left Mouse Click:** Toggles the nearest grid point within the selection threshold (`0.45 × spacing`) between unselected (gray) and selected (blue). Clicks far from any grid point are ignored.
- **`G` / `g`:** Computes the algebraic least-squares best-fit circle from the selected points and draws it (thick blue) while keeping selected points visible. Invalid inputs (0/1/2 points, collinear, duplicate, etc.) print a diagnostic message to the console and display it at the bottom of the window without drawing a bogus circle.
- **`C` / `c`:** Resets all 400 grid points to gray and removes the fitted circle.
- **`ESC`:** Exit the application.

### Extra Credit: Best-Fit Ellipse (Optional Extension, with Best-Fit Circle Support)
Run `Extra_Credit.exe` (isolated project; leaves `Problem2_BestFitCircle` untouched as a standalone backup). Both fitted results are stored separately; pressing `G` or `E` replaces the currently displayed fitted shape with the newly requested fit.
- **Left Mouse Click:** Toggles the nearest grid point (gray ↔ blue).
- **`G` / `g`:** Computes and draws the algebraic least-squares best-fit circle (thick blue) from the selected points (Problem 2 behavior).
- **`E` / `e`:** Computes the Halíř–Flusser direct least-squares best-fit ellipse (requires ≥ 5 non-degenerate points) and renders it (thick green) via `GL_LINE_LOOP`.
- **`C` / `c`:** Resets the grid and clears both the fitted circle and fitted ellipse results.
- **`ESC`:** Exit the application.

---

## Algorithm Summaries

- **Grid & Coordinate Mapping (`GridModel`):** Generates 20 × 20 = 400 points centered in the canvas with equal spacing (`>= 14.0` px, strictly larger than point size `10.0` px). Window resizing (`reshape`) recomputes centered `(x, y)` coordinates while preserving selection flags in Problem 2 / Extra Credit; in Problem 1, resize clears both the transient circles and selection flags (`resetAll()`) so no orphan blue points remain without a circle.
- **Problem 1 (`CircleRasterizer`):** Uses **Strategy B (angular sector sampling)** around `[0, 2π)` with nearest-grid-point snapping within `0.75 × spacing` and deduplication, then computes `r_inner = min(d_i)` and `r_outer = max(d_i)` from the original exact center. Zero-radius clicks (`r ≈ 0`) return an empty selection safely.
- **Problem 2 (`CircleFitter`):** Uses **Kåsa algebraic least squares** in centroid-shifted coordinates, solving the 3 × 3 normal equations with **Gaussian elimination with partial pivoting**, with explicit validation for `< 3` points, duplicates, collinear/nearly collinear points, non-positive radius, and non-finite values.
- **Extra Credit (`EllipseFitter`):** Uses **Halíř–Flusser (1998)** numerically stable direct least-squares ellipse fitting with constraint `4AC - B² > 0`, solving the 3 × 3 eigenproblem via characteristic cubic + nullspace extraction without third-party libraries.

---

## Known Limitations
- **Win32 only:** Targets 32-bit `Win32` to match the supplied `glut32.lib` and `glut32.dll` (`x64` is not supported without a 64-bit GLUT library).
- **Integer draw-time rounding:** `Canvas::drawCircle()` accepts `GLint` center and `GLuint` radius, so `double` centers and radii are rounded only at draw time.
- **Small circles:** Very small circles (e.g., `r < spacing`) snap to only a few grid points, and `r ≈ 0` returns an empty selection.
- **Minimum window size:** Because `MIN_GRID_SPACING = 14.0` px, shrinking the window below `~270 × 270` px causes the 20 × 20 grid to extend beyond the window margins.
- **Resize behavior:** In Problem 1, resizing the window clears any drawn circle and its highlighted points so stale pixel-space circles do not misalign with the relocated grid.
- **Algebraic circle bias & ellipse minimum:** Kåsa's algebraic circle fit is slightly biased toward smaller radii on short noisy arcs; `EllipseFitter` requires at least 5 non-degenerate points.
#   A r t i c u l u s _ C p p _ A s s i g n m e n t  
 