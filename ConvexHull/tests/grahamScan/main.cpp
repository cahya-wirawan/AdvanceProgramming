#include <iostream>
#include <vector>
#include "Tests.h"

using namespace std;

void printPoints(const vector<Point>& points) {
    for (const auto& p : points) {
        cout << p << "\n";
    }
    cout << "---------------------------------\n";
}

void testRandomPoints() {
    std::cout << "Test: Completely Random Points\n";

    size_t n = 100000;
    auto points = generateRandomPoints(n, 123456);

    auto hull = graham_scan(points);
    printPoints(hull);

    std::cout << "Distances from origin (0,0):\n";
    for (const auto& p : hull) {
        double distance = std::sqrt(p.x * p.x + p.y * p.y);
        std::cout << "Point " << p.id << ": distance = " << distance << "\n";
    }
    std::cout << "---------------------------------\n";
}

void testRingPoints() {
    std::cout << "Test: Ring Points\n";
    auto points = make_ring_points(100000, 1.0, 0.0, 0.0);
    auto hull = graham_scan(points);

    printPoints(hull);

    std::cout << "Distances from center (0,0):\n";
    for (const auto& p : hull) {
        double distance = std::sqrt((p.x - 0.0) * (p.x - 0.0) + (p.y - 0.0) * (p.y - 0.0));
        std::cout << "Point " << p.id << ": distance = " << distance << "\n";
    }
    std::cout << "---------------------------------\n";
}

void testHorizontalLinePoints() {
    std::cout << "Test: Horizontal Line Points\n";
    auto points = make_horizontal_line_points(100000, 5.0);
    auto hull = graham_scan(points);
    printPoints(hull);
}

void testCirclePoints() {
    cout << "Test: Circle Points\n";
    auto points = make_filled_circle_points(100000, 1.0);
    auto hull = graham_scan(points);

    printPoints(hull);

    cout << "Distances from center (0,0):\n";
    for (const auto& p : hull) {
        double distance = std::sqrt(p.x * p.x + p.y * p.y);
        cout << "Point " << p.id << ": distance = " << distance << "\n";
    }
    cout << "---------------------------------\n";
}

void testRandomSquarePoints() {
    cout << "Test: Random Square Points\n";
    auto points = generateRandomPointsSquare(100000, 42);
    auto hull = graham_scan(points);
    printPoints(hull);
}

void testRectanglePoints() {
    cout << "Test: Rectangle Points\n";
    auto points = generateRectanglePoints(1.0, 2.0);
    auto hull = graham_scan(points);
    printPoints(hull);
}

void testDuplicatePoints() {
    cout << "Test: Duplicate Points\n";
    auto points = generateDuplicatePoints();
    auto hull = graham_scan(points);
    printPoints(hull);
}


int main() {
    testRandomPoints();
    testRingPoints();
    testHorizontalLinePoints();
    testCirclePoints();
    testRandomSquarePoints();
    testRectanglePoints();
    testDuplicatePoints();
    return 0;
}