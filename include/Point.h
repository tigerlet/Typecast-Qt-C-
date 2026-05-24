#ifndef POINT_H
#define POINT_H

struct Point {
    int x;
    int y;
    bool onCurve;
    bool endPt;

    Point(int x_, int y_, bool onCurve_, bool endPt_)
        : x(x_), y(y_), onCurve(onCurve_), endPt(endPt_) {}
};

#endif