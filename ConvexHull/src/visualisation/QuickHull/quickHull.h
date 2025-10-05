#pragma once

#include <vector>
#include <utility>
#include <unordered_set>
#include <string>
#include <chrono>
#include <cstddef>   // std::size_t
#include <cmath>
#include "steps.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using Point = std::pair<double, double>;

// Globale Speicher (defined in .cpp)
extern std::vector<Point> g_points;
extern std::unordered_set<int> hull;
extern json simulationSteps;

// Cross product to find the side of point p wrt line p1->p2
inline int findSide(const Point& p1, const Point& p2, const Point& p) {
    double val = (p.second - p1.second) * (p2.first - p1.first)
        - (p2.second - p1.second) * (p.first - p1.first);
	// choose epsilon (threshhold) to avoid precision issues
    const double eps = 1e-12;
    if (val > eps)  return 1;
    if (val < -eps) return -1;
    return 0;
}

inline double lineDistAbs(const Point& p1, const Point& p2, const Point& p) {
    double val = (p.second - p1.second) * (p2.first - p1.first)
        - (p2.second - p1.second) * (p.first - p1.first);
    return val >= 0 ? val : -val;
}

// QuickHull API
void quickHull(const std::vector<int>& idxs, int p1_idx, int p2_idx, int side);
void computeHull();

// Utilities
std::vector<Point> generateRandomPoints(std::size_t N, int seed);
bool loadPointsFromFile(const std::string& path, std::vector<Point>& out);
bool loadPointsFromCSV(const std::string &path, std::vector<Point> &out);

// Timer (Template in header)
template <class F>
inline long long time_ms(F&& f) {
    auto t0 = std::chrono::steady_clock::now();
    f();
    auto t1 = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
}

std::vector<Step> computeHullSteps();
