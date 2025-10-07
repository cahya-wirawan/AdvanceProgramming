#include <iostream>
#include <vector>

#ifndef CONVEXHULL_TESTS_GRAHAMSCAN_H
#define CONVEXHULL_TESTS_GRAHAMSCAN_H


// A structure to represent a 2D point.
struct Point {
    double x;
    double y;
    int id;

    // Default constructor required for vector operations (like resize())
    Point() : x(0.0), y(0.0), id(-1) {}

    // Constructor for easy initialization
    Point(double x_coord, double y_coord, int point_id) : x(x_coord), y(y_coord), id(point_id) {}

    // Overload the << operator for easy printing
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ", " << p.id << ")";
        return os;
    }
};

extern std::vector<Point> g_points;
std::vector<Point> graham_scan(std::vector<Point>& points);

// Utilities
std::vector<Point> generateRandomPoints(std::size_t N, int seed);
bool loadPointsFromCSV(const std::string &path, std::vector<Point> &out);

// Utility function to measure execution time in milliseconds
template <typename Func>
long long time_ms(Func&& func) {
    auto start = std::chrono::high_resolution_clock::now();
    func();
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

#endif //CONVEXHULL_TESTS_GRAHAMSCAN_H