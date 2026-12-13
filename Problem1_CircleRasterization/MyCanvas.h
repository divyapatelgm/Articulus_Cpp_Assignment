// MyCanvas.h
// Purpose: Problem 1 canvas subclass handling mouse drag circle drawing, rasterization,
//          and rendering of the 20x20 grid, selected points, and original/inner/outer circles.
// Author: Divya Patel G M

#ifndef MY_CANVAS_H
#define MY_CANVAS_H

#include "Canvas.h"
#include "GridModel.h"
#include "CircleRasterizer.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void reshape(GLuint width, GLuint height) override;
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    void ensureGridInitialized();
    void resetAll();

    GridModel _grid;
    bool _gridInitialized;

    bool _dragging;
    bool _hasCompletedCircle;
    double _centerX;
    double _centerY;
    double _radius;
    RasterizationResult _result;
};

#endif // MY_CANVAS_H
