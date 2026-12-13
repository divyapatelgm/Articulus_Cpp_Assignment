// MyCanvas.h
// Purpose: Extra Credit canvas subclass handling point toggling, best-fit circle (G),
//          best-fit ellipse (E), grid clearing (C), and rendering.
// Author: Divya Patel G M

#ifndef MY_CANVAS_H
#define MY_CANVAS_H

#include "Canvas.h"
#include "GridModel.h"
#include "CircleFitter.h"
#include "EllipseFitter.h"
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
    void drawEllipse(const EllipseFitResult& ellipse,
                     unsigned char r,
                     unsigned char g,
                     unsigned char b);
    void drawStatusText(const std::string& text, unsigned char r, unsigned char g, unsigned char b);

    GridModel _grid;
    bool _gridInitialized;

    bool _hasFittedCircle;
    CircleFitResult _circleFitResult;

    bool _hasFittedEllipse;
    EllipseFitResult _ellipseFitResult;

    std::string _statusMessage;
    bool _statusIsError;
};

#endif // MY_CANVAS_H
