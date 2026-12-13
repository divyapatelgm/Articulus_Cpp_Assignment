// MyCanvas.h
// Purpose: Problem 2 canvas subclass handling point toggling, best-fit circle triggering (G),
//          grid clearing (C), and rendering of the 20x20 grid, selected points, and fitted circle.
// Author: Divya Patel G M

#ifndef MY_CANVAS_H
#define MY_CANVAS_H

#include "Canvas.h"
#include "GridModel.h"
#include "CircleFitter.h"
#include <string>

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void reshape(GLuint width, GLuint height) override;
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    void ensureGridInitialized();
    void drawStatusText(const std::string& text, unsigned char r, unsigned char g, unsigned char b);

    GridModel _grid;
    bool _gridInitialized;

    bool _hasFittedCircle;
    CircleFitResult _fitResult;
    std::string _statusMessage;
    bool _statusIsError;
};

#endif // MY_CANVAS_H
