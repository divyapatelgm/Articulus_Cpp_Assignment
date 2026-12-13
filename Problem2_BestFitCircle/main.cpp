// main.cpp
// Purpose: Entry point for Problem 2 — Best-Fit Circle.
// Author: Divya Patel G M

#include "MyCanvas.h"
#include "GeometryUtils.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    MyCanvas* canvas = new MyCanvas();
    canvas->create(
        GeometryConstants::DEFAULT_WINDOW_WIDTH,
        GeometryConstants::DEFAULT_WINDOW_HEIGHT,
        "Problem 2: Best-Fit Circle");
    glutMainLoop();
    return 0;
}
