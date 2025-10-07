#include "quickHull.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include "steps.h"
#include <CGImap.h>

using namespace std;


int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int MAX_POINTS = 1000;
    const int MIN_POINTS = 5;

    // Output CGI headers
    cout << "Content-type: application/json\r\n\r\n";
    
    // Get QUERY_STRING from environment
    char* query_string = getenv("QUERY_STRING");
    //string num_points, random_points;
    int num_points = 10;
    int seed = -1;
    bool random_points = false;
    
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
    
    // Process ConvexHull computation
    bool visual = true;
    string filepath;
    for (int i = 1; i < argc; ++i) {
        string a = argv[i];
        if (a == "--mode=vis") visual = true;
        else filepath = a; // first non-flag arg = file
    }
    if (!random_points) {
        loadPointsFromCSV("/tmp/points.csv", g_points);
    }
    else {
        const size_t N = num_points;
        g_points = generateRandomPoints(N, seed);
    }

    if (!visual) {
        long long ms = time_ms([&] { computeHull(); });
        cout << "Points: " << g_points.size() << "\n";
        cout << "Hull size: " << hull.size() << "\n";
        cout << "Elapsed: " << ms << " ms\n";
        return 0;
    }

    // visual mode will go here (see section 4)
    // cout << "Visual mode is a stub for now. Run with --mode=perf for benchmarking.\n";
    computeHull();
    std::cout << simulationSteps.dump(4) << std::endl;
    return 0;
}

