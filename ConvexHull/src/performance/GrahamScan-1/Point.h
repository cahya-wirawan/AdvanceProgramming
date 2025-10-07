//
// Created by Stefan Hromada on 28.09.25.
//

#ifndef CONVEXHULL_POINT_H
#define CONVEXHULL_POINT_H

class Point {

public:
    Point();
    Point(Point* point);
    Point(int x, int y);

    int ccw(Point& b, Point& c) const;

    int getX() const;
    int getY() const;

    void setX(int x);
    void setY(int x);

private:
    int x;
    int y;
};


#endif //CONVEXHULL_POINT_H