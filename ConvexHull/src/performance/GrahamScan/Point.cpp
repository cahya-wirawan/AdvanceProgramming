//
// Created by Stefan Hromada on 28.09.25.
//

#include "Point.h"

#include <__math/inverse_trigonometric_functions.h>

Point::Point(): x(0), y(0) {}
Point::Point(Point* point): x(point->getX()), y(point->getY()) {}
Point::Point(int x, int y) : x(x), y(y){}

int Point::ccw(Point& b, Point& c) const {
    int dx = (b.getX() - this->getX()) * (c.getY() - this->getY()) - (b.getY() - this->getY()) * (c.getX() - this->getX());
    if (dx < 0) return -1; // clockwise
    if (dx > 0) return 1; // counter-clockwise
    return 0; // collinear
}

int Point::getX() const {
    return this->x;
}

int Point::getY() const {
    return this->y;
}

void Point::setX(int x) {
    this->x = x;
}

void Point::setY(int y) {
    this->y = y;
}

