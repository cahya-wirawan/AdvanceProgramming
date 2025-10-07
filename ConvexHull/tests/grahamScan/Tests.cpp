#include "Tests.h"
#include <random>

std::vector<Point> make_ring_points(size_t n, double r, double cx, double cy) {
    std::vector<Point> pts;
    pts.reserve(n);

    const double two_pi = 2.0 * M_PI;
    for (int i = 0; i < n; ++i) {
        double ang = two_pi * static_cast<double>(i) / static_cast<double>(n);  // angle
        double x = cx + r * cos(ang);
        double y = cy + r * sin(ang);
        pts.push_back(Point{ x, y, i });
    }
    return pts;
}

std::vector<Point> make_horizontal_line_points(size_t n, double y0) {
    std::vector<Point> pts;
    pts.reserve(n);
    for (int i = 0; i < n; ++i) {
        pts.push_back(Point{ static_cast<double>(i), y0, i });
    }
    return pts;
}

std::vector<Point> make_filled_circle_points(size_t n, double r) {
    std::vector<Point> pts;
    pts.reserve(n);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> angle(0, 2 * M_PI);
    std::uniform_real_distribution<double> radius(0, r);  // radius for uniform area distribution
    for (int i = 0; i < n; ++i) {
        double a = angle(gen);
        double rad = sqrt(radius(gen) / r) * r; // ensures uniform distribution over area
        double x = rad * cos(a);
        double y = rad * sin(a);
        pts.push_back(Point{ x, y, i });
    }
    return pts;
}

std::vector<Point> generateRandomPointsSquare(int n, int seed) {
    std::vector<Point> points;
    std::mt19937_64 rng(seed);
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    for (int i = 0; i < n; ++i)
        points.emplace_back(dist(rng), dist(rng), i);
    return points;
}

std::vector<Point> generateRectanglePoints(double width, double height) {
    std::vector<Point> points;
    points.emplace_back(0, 0, 0);
    points.emplace_back(width, 0, 1);
    points.emplace_back(width, height, 2);
    points.emplace_back(0, height, 3);
    return points;
}

std::vector<Point> generateDuplicatePoints() {
    std::vector<Point> points;
    points.emplace_back(0, 0, 0);
    points.emplace_back(1, 1, 1);
    points.emplace_back(0, 0, 2); // Duplikat
    points.emplace_back(1, 1, 3); // Duplikat
    points.emplace_back(0.5, 0.5, 4);
    return points;
}