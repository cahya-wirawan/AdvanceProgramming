#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>
#include "readcsv.h"
#include "grahamScan.h"

using namespace std;

std::vector<Point> g_points;

Point p0(0, 0, -1);

double distSq(const Point& p1, const Point& p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}


int orientation(const Point& p, const Point& q, const Point& r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (std::abs(val) < 1e-9) return 0;
    return (val > 0) ? 1 : 2;
}


bool compare_points(const Point& p1, const Point& p2) {
    int o = orientation(p0, p1, p2);

    if (o == 0) {
        return distSq(p0, p1) < distSq(p0, p2);
    }
    return (o == 2);
}

std::vector<Point> graham_scan(std::vector<Point>& points) {
    auto start = std::chrono::high_resolution_clock::now();

    int n = points.size();
    if (n < 3) return points;

    int min_y_index = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].y < points[min_y_index].y ||
            (points[i].y == points[min_y_index].y && points[i].x < points[min_y_index].x)) {
            min_y_index = i;
            }
    }

    std::swap(points[0], points[min_y_index]);
    p0 = points[0];

    std::sort(points.begin() + 1, points.end(), compare_points);

    int m = 1;
    for (int i = 1; i < n; i++) {
        while (i < n - 1 && orientation(p0, points[i], points[i+1]) == 0) {
            i++;
        }
        points[m] = points[i];
        m++;
    }
    points.resize(m);

    // if (m < 3) {
    //     std::cout << "less points than 3" << std::endl;
    //     return points;
    // }

    std::vector<Point> hull_stack;
    hull_stack.push_back(points[0]);
    hull_stack.push_back(points[1]);
    hull_stack.push_back(points[2]);

    for (int i = 3; i < m; i++) {
        while (hull_stack.size() > 1 &&
               orientation(hull_stack[hull_stack.size()-2], hull_stack.back(), points[i]) != 2) {
            hull_stack.pop_back();
               }
        hull_stack.push_back(points[i]);
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end - start;
    std::cout << "graham_scan duration: " << elapsed.count() << " ms" << std::endl;
    std::cout << "time / n: " << elapsed.count() / m << " ms" << std::endl;
    std::cout << "time / (n * log(n)): " << elapsed.count() / (m * std::log(m)) << " ms" << std::endl;
    std::cout << "time / n^2: " << elapsed.count() / m * m << " ms" << std::endl;

    return hull_stack;
}

auto getRandomSeed() -> std::vector<unsigned int>
{
    std::random_device source;
    std::vector<unsigned int> random_data(10);
    for(auto& elem : random_data) {
        elem = source(); 
    }
    return random_data;
}

std::vector<Point> generateRandomPoints(std::size_t N, int seed)
{
    std::vector<Point> pts;
    pts.reserve(N);
    if (seed != -1) {
        std::mt19937_64 rng(seed);
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        for (std::size_t i = 0; i < N; ++i)
            pts.emplace_back(dist(rng), dist(rng), i);
    }
    else {
        static auto seed_data = getRandomSeed();
        static std::seed_seq seq(seed_data.begin(), seed_data.end());
        std::mt19937_64 rng(seq);
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        for (std::size_t i = 0; i < N; ++i)
            pts.emplace_back(dist(rng), dist(rng), i);
    }
    return pts;
}

bool loadPointsFromCSV(const std::string &path, std::vector<Point> &out)
{
    auto data = readCSV(path);
    int id = 0;
    for (const auto &row : data)
    {
        if (row.size() < 2)
            continue;
        float x = std::stof(row[0]);
        float y = std::stof(row[1]);
        out.emplace_back(x, y, id++);
    }
    return !out.empty();
}
