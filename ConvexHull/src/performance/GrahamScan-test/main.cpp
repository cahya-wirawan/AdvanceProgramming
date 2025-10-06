#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "readcsv.h"
#include "grahamScan.h"
#include <chrono>

using namespace std;

// Utility function to measure execution time in milliseconds
template <typename Func>
long long time_ms(Func&& func) {
    auto start = std::chrono::high_resolution_clock::now();
    func();
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

// Main function to demonstrate the Graham Scan algorithm
int main() {

    const int MAX_POINTS = 100000000;
    const int MIN_POINTS = 5;
    
    //string num_points, random_points;
    int num_points = 1000000;
    int seed = -1;
    bool random_points = true;

    num_points = max(MIN_POINTS, min(MAX_POINTS, num_points));
    // cout << "{\"random_points\":" << (random_points ? "true" : "false") << "}\n";

    if (!random_points) {
        cout << "Loading points from CSV file 'points.csv'...\n";
        loadPointsFromCSV("points.csv", g_points);
        cout << "num_points:" << g_points.size() << "\n";
    }
    else {
        cout << "Generating " << num_points << " random points...\n";
        const size_t N = num_points;
        g_points = generateRandomPoints(N, seed);
    }

    // Compute the convex hull
    std::vector<Point> hull;
    cout << "Points: " << g_points.size() << "\n";
    long long ms = time_ms([&] { 
        hull = graham_scan(g_points);
    });
    cout << "Total Hull size: " << hull.size() << "\n";
    cout << "Elapsed: " << ms << " ms\n";

    return 0;
}
