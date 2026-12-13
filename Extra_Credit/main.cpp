// main.cpp
// Purpose: Entry point for Extra Credit — Best-Fit Ellipse.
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
        "Extra Credit: Best-Fit Ellipse");
    glutMainLoop();
    return 0;
}
