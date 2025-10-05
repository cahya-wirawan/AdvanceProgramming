//
// Created by Stefan Hromada on 05.10.25.
//

#ifndef ADVANCED_PROGR_GRAHAMSCAN_H
#define ADVANCED_PROGR_GRAHAMSCAN_H
#include <Point.h>
#include <vector>

std::vector<Point> computeHullFromSortedArray(std::vector<Point>& points);
void sortPointsByAngles(std::vector<Point>& points);
void findAndMoveMinPoint(std::vector<Point>& points);
std::vector<Point> calculateHull(std::vector<Point>& points);

#endif //ADVANCED_PROGR_GRAHAMSCAN_H