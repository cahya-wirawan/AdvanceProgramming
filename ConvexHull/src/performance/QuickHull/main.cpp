#include "quickHull.h"
#include <iostream>
#include <string>
#include "steps.h"
#include <CGImap.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAX_POINTS = 100000000;
    const int MIN_POINTS = 5;

    // Output CGI headers
    cout << "Content-type: application/json\r\n\r\n";
    
    // Get QUERY_STRING from environment
    char* query_string = getenv("QUERY_STRING");

    int num_points = 1000000;
    int seed = -1;
    bool random_points = true;

    if (query_string != nullptr) {
        // Parse the query string using CGImap
        string query_str(query_string);
        CGImap cgi_params(query_str);
        
        // Manual lookup to avoid operator[] conflicts
        for (auto it = cgi_params.begin(); it != cgi_params.end(); ++it) {
            if (it->first == "num_points") {
                num_points = stoi(it->second);
            }
            if (it->first == "seed") {
                seed = stoi(it->second);
            }
            if (it->first == "random_points") {
                random_points = (it->second == "true");
            }
        }
    }
    num_points = max(MIN_POINTS, min(MAX_POINTS, num_points));

    if (!random_points) {
        loadPointsFromCSV("points.csv", g_points);
        cout << "num_points:" << g_points.size() << "\n";
    }
    else {
        const size_t N = num_points;
        g_points = generateRandomPoints(N, seed);
    }

    const int test_loop = 3;
    long long total_ms = time_ms([&] {
        for (int i = 0; i < test_loop; ++i) {
            computeHull();
        }
    });
    long long ms = total_ms / test_loop;
    json result;    
    result.push_back({
        {"points", num_points},
        {"hull", hull.size()},
        {"time", ms}
    });
    cout << result.dump(4) << endl;
    return 0;
}


//#include <iostream>
//#include <vector>
//#include <cmath>
//#include <chrono>
//#include <iomanip>
//#include <random>
//#include "quickHull.h"  // expects: Point, g_points, computeHull(), generateRandomPoints()
//#define M_PI 3.14159265358979323846
//
//using namespace std;
//using namespace std::chrono;
//
//// Measures the runtime of a single execution for n random points
//long long measure_once(size_t n) {
//    g_points = generateRandomPoints(n);
//    auto start = high_resolution_clock::now();
//    computeHull();
//    auto end = high_resolution_clock::now();
//    return duration_cast<milliseconds>(end - start).count();
//}
//
//// Calculates the average runtime over multiple runs
//double measure_avg(size_t n, int runs = 10) {
//    long long total = 0;
//    for (int i = 0; i < runs; ++i) {
//        total += measure_once(n);
//    }
//    return static_cast<double>(total) / runs;
//}
//
//// Measures runtime for a given set of points
//double measure_avg_given_points(const vector<Point>& pts, int runs = 5) {
//    long long total = 0;
//    for (int i = 0; i < runs; ++i) {
//        g_points = pts;
//        auto start = high_resolution_clock::now();
//        computeHull();
//        auto end = high_resolution_clock::now();
//        total += duration_cast<milliseconds>(end - start).count();
//    }
//    return static_cast<double>(total) / runs;
//}
//
//// Ring: n points evenly distributed on a circle with radius r
//// Mathematically, a circle can be described parametrically as:
//// x = cx + r * cos(θ)
//// y = cy + r * sin(θ)
//// where θ (theta) is the angle in radians from 0 to 2π.
//static vector<Point> make_ring_points(size_t n, double r = 1000.0, double cx = 0.0, double cy = 0.0) {
//    vector<Point> pts;
//    pts.reserve(n);
//
//    const double two_pi = 2.0 * M_PI;
//    for (size_t i = 0; i < n; ++i) {
//        double ang = two_pi * static_cast<double>(i) / static_cast<double>(n);  // angle
//        double x = cx + r * cos(ang);
//        double y = cy + r * sin(ang);
//        pts.push_back(Point{ x, y });
//    }
//    return pts;
//}
//
//// Horizontal line: y = y0, x stretched from 0 to n-1
//static vector<Point> make_horizontal_line_points(size_t n, double y0 = 0.0) {
//    vector<Point> pts;
//    pts.reserve(n);
//    for (size_t i = 0; i < n; ++i) {
//        pts.push_back(Point{ static_cast<double>(i), y0 });
//    }
//    return pts;
//}
//
//// Square: random points inside a square [-r, r] × [-r, r]
//static vector<Point> make_square_filled_points(size_t n, double r = 1000.0) {
//    vector<Point> pts;
//    pts.reserve(n);
//    random_device rd;
//    mt19937 gen(rd());
//    uniform_real_distribution<double> dist(-r, r);  // uniform distribution within range
//    for (size_t i = 0; i < n; ++i) {
//        pts.push_back(Point{ dist(gen), dist(gen) });
//    }
//    return pts;
//}
//
//// Circle area: random points uniformly distributed inside a circle with radius r
//static vector<Point> make_filled_circle_points(size_t n, double r = 1000.0) {
//    vector<Point> pts;
//    pts.reserve(n);
//    random_device rd;
//    mt19937 gen(rd());
//    uniform_real_distribution<double> angle(0, 2 * M_PI);
//    uniform_real_distribution<double> radius(0, r);  // radius for uniform area distribution
//    for (size_t i = 0; i < n; ++i) {
//        double a = angle(gen);
//        double rad = sqrt(radius(gen) / r) * r; // ensures uniform distribution over area
//        double x = rad * cos(a);
//        double y = rad * sin(a);
//        pts.push_back(Point{ x, y });
//    }
//    return pts;
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//
//    // =========================================================
//    // 1) Random scaling test (optional)
//    // =========================================================
//    ////vector<size_t> test_sizes;
//    ////for (size_t n = 1000; n <= 100000000; n *= 10)
//    ////    test_sizes.push_back(n);
//
//    ////cout << "n, avg_time_ms, predicted_O(n), predicted_O(n*log(n)), predicted_O(n^2)\n";
//
//    ////double baseline_time = 0.0;
//    ////double baseline_n = 0.0;
//
//    ////for (size_t i = 0; i < test_sizes.size(); ++i) {
//    ////    double n = static_cast<double>(test_sizes[i]);
//    ////    double t = measure_avg((size_t)n, 5);
//
//    ////    if (i == 0) {
//    ////        baseline_time = t;
//    ////        baseline_n = n;
//    ////    }
//
//    ////    double scale_n = baseline_time / baseline_n;
//    ////    double scale_nlogn = baseline_time / (baseline_n * log2(baseline_n));
//    ////    double scale_n2 = baseline_time / (baseline_n * baseline_n);
//
//    ////    double predicted_n = scale_n * n;
//    ////    double predicted_nlogn = scale_nlogn * n * log2(n);
//    ////    double predicted_n2 = scale_n2 * n * n;
//
//    ////    cout << fixed;
//    ////    cout.precision(3);
//    ////    cout << (size_t)n << ", "
//    ////        << t << ", "
//    ////        << predicted_n << ", "
//    ////        << predicted_nlogn << ", "
//    ////        << predicted_n2 << "\n";
//    ////}
//
//    // =========================================================
//    // 2) Comparison of different point configurations
//    // =========================================================
//
//    const size_t N = 100000; // 100k points as benchmark size
//
//    // Random
//    double t_random = measure_avg(N, 5);
//
//    // Line (Best Case)
//    auto best_pts = make_horizontal_line_points(N, 0.0);
//    double t_best = measure_avg_given_points(best_pts, 5);
//
//    // Circle (Worst Case)
//    auto worst_pts = make_ring_points(N, 1000.0, 0.0, 0.0);
//    double t_worst = measure_avg_given_points(worst_pts, 5);
//
//    // Square with random points
//    auto square_pts = make_square_filled_points(N, 1000.0);
//    double t_square = measure_avg_given_points(square_pts, 5);
//
//    // Filled circle (uniform points across circular area)
//    auto filled_circle_pts = make_filled_circle_points(N, 1000.0);
//    double t_filled_circle = measure_avg_given_points(filled_circle_pts, 5);
//
//    cout << "\nDeterministic + Random shapes (5-run average)\n";
//    cout << "shape, n, avg_time_ms\n";
//    cout << "random" << ", " << N << ", " << t_random << "\n";
//    cout << "horizontal_line" << ", " << N << ", " << t_best << "\n";
//    cout << "circle_perimeter" << ", " << N << ", " << t_worst << "\n";
//    cout << "square_filled" << ", " << N << ", " << t_square << "\n";
//    cout << "circle_filled" << ", " << N << ", " << t_filled_circle << "\n";
//
//    return 0;
//}
