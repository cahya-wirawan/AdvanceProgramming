#ifndef CONVEXHULL_TESTS_TESTS_H
#define CONVEXHULL_TESTS_TESTS_H
#include <vector>
#include "grahamScan.h"

std::vector<Point> make_ring_points(size_t n, double r = 1000.0, double cx = 0.0, double cy = 0.0);
std::vector<Point> make_horizontal_line_points(size_t n, double y0 = 0.0);
std::vector<Point> make_filled_circle_points(size_t n, double r = 1000.0);
std::vector<Point> generateRandomPointsSquare(int n, int seed = 42);
std::vector<Point> generateRectanglePoints(double width = 1.0, double height = 1.0);
std::vector<Point> generateLinePoints(int n, double x_start = 0, double x_end = 1);
std::vector<Point> generateDuplicatePoints();
std::vector<Point> generateClusterWithOutliers(int cluster_size = 5);

#endif