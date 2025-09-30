#include "include/quickHull.h"
#include <iostream>
#include <string>
#include "header/steps.h"

using namespace std;


int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    bool visual = false;
    string filepath;
    for (int i = 1; i < argc; ++i) {
        string a = argv[i];
        if (a == "--mode=vis") visual = true;
        else filepath = a; // first non-flag arg = file
    }

    if (!filepath.empty()) {
        if (!loadPointsFromFile(filepath, g_points)) {
            cerr << "Failed to load points from file: " << filepath << "\n";
            return 1;
        }
    }
    else {                  
        const size_t N = 1'000'000;
        g_points = generateRandomPoints(N);
    }

    if (!visual) {
        long long ms = time_ms([&] { computeHull(); });
        cout << "Points: " << g_points.size() << "\n";
        cout << "Hull size: " << hull.size() << "\n";
        cout << "Elapsed: " << ms << " ms\n";
        return 0;
    }

    // visual mode will go here (see section 4)
    cout << "Visual mode is a stub for now. Run with --mode=perf for benchmarking.\n";
    return 0;
}

