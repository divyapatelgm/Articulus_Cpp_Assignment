// main.cpp
// Purpose: Entry point for Problem 1 — Circle Rasterization.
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
        "Problem 1: Circle Rasterization");
    glutMainLoop();
    return 0;
}
