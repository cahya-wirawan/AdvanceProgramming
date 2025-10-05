#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include "Point.h"

// Aufwand: O(n)
std::vector<Point> computeHullFromSortedArrayPerformance(std::vector<Point>& points) {
    std::vector<Point> hull;
    hull.push_back(points[0]);
    hull.push_back(points[1]);

    for (size_t i = 2; i < points.size(); ++i) {
        Point &C = points[i];
        while (hull.size() >= 2) {
            Point& B = hull.back(); hull.pop_back();
            Point& A = hull.back();
            if (A.ccw(B, C) > 0) {
                hull.push_back(B);
                break;
            }
        }
        hull.push_back(C);
    }
    return hull;
}

// Aufwand: O(n log(n)) --> Introsort --> Startet wie der Quicksort, wenn die Rekursionstiefe zu hoch wird, wechselt er zum Heapsort.
void sortPointsByAngles(std::vector<Point>& points) {
    const Point& minPoint = points[0];
    std::sort(points.begin() + 1, points.end(), [&](Point &a, Point &b) {
        int o = minPoint.ccw(a, b);
        if (o == 0) { // Ausnahme, wenn die Punkte auf einer Linie liegen --> näheren zuerst
            int64_t da = (int64_t)(a.getX() - minPoint.getX()) * (a.getX() - minPoint.getX()) +
                         (int64_t)(a.getY() - minPoint.getY()) * (a.getY() - minPoint.getY());
            int64_t db = (int64_t)(b.getX() - minPoint.getX()) * (b.getX() - minPoint.getX()) +
                         (int64_t)(b.getY() - minPoint.getY()) * (b.getY() - minPoint.getY());
            return da < db;
        }
        return o > 0;
    });
}

// Aufwand: O(n)
void findAndMoveMinPoint(std::vector<Point>& points) {
    size_t minIdx = 0;
    for (size_t i = 1; i < points.size(); ++i) {
        if (points[i].getY() < points[minIdx].getY() ||
            (points[i].getY() == points[minIdx].getY() && points[i].getX() < points[minIdx].getX())) {
            minIdx = i;
            }
    }

    if (minIdx != 0) {
        std::swap(points[0], points[minIdx]);
    }
}

std::vector<Point> calculateHull(std::vector<Point>& points) {
    findAndMoveMinPoint(points);
    sortPointsByAngles(points);
    return computeHullFromSortedArrayPerformance(points);
}