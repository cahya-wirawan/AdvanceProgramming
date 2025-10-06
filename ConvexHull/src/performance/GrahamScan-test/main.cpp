#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <CGImap.h>
#include <nlohmann/json.hpp>
#include "readcsv.h"
#include "grahamScan.h"
#include <chrono>

using json = nlohmann::json;
using namespace std;


// Main function to demonstrate the Graham Scan algorithm
int main() {

    const int MAX_POINTS = 100000000;
    const int MIN_POINTS = 5;

    // Output CGI headers
    cout << "Content-type: application/json\r\n\r\n";
    
    // Get QUERY_STRING from environment
    char* query_string = getenv("QUERY_STRING");
    
    //string num_points, random_points;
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
    // cout << "{\"random_points\":" << (random_points ? "true" : "false") << "}\n";

    if (!random_points) {
        loadPointsFromCSV("points.csv", g_points);
        // cout << "num_points:" << g_points.size() << "\n";
    }
    else {
        const size_t N = num_points;
        g_points = generateRandomPoints(N, seed);
    }

    // Compute the convex hull
    std::vector<Point> hull;
    const int test_loop = 3;
    long long total_ms = time_ms([&] {
        for (int i = 0; i < test_loop; ++i) {
            hull = graham_scan(g_points);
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
