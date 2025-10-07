#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <CGImap.h>
#include <nlohmann/json.hpp>
#include "readcsv.h"
#include "grahamScan.h"

using json = nlohmann::json;

// Main function to demonstrate the Graham Scan algorithm
int main() {

    const int MAX_POINTS = 1000;
    const int MIN_POINTS = 5;

    // Output CGI headers
    cout << "Content-type: application/json\r\n\r\n";
    
    // Get QUERY_STRING from environment
    char* query_string = getenv("QUERY_STRING");
    //string num_points, random_points;
    int num_points = 10;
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
    // cout << "{\"num_points\":" << num_points << "}\n";
    // cout << "{\"random_points\":" << (random_points ? "true" : "false") << "}\n";

    if (!random_points) {
        loadPointsFromCSV("/tmp/points.csv", g_points);
    }
    else {
        const size_t N = num_points;
        g_points = generateRandomPoints(N, seed);
    }

    // Compute the convex hull
    std::vector<Point> hull = graham_scan(g_points);

    //std::cout << "Convex Hull Points (in counter-clockwise order):" << std::endl;
    //for (const auto& p : hull) {
    //    std::cout << p << std::endl;
    //}
    //std::cout << "\nTotal hull points: " << hull.size() << std::endl;
    std::cout << simulationSteps.dump(4) << std::endl;

    return 0;
}
