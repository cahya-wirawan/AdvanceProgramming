#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>
#include <CGImap.h>
#include "readcsv.h"
#include <nlohmann/json.hpp>
#include "grahamScan.h"

using json = nlohmann::json;

json simulationSteps;
json confirmedHullEdges;

// Definiere die externs aus dem Header
std::vector<Point> g_points;
//std::unordered_set<int> hull;


// Global point 'p0' which will serve as the pivot (bottom-most, then left-most point).
Point p0(0, 0, -1); // Initialize with dummy values

// Function to calculate the squared distance between two points.
double distSq(const Point& p1, const Point& p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

/**
 * Finds the orientation of the ordered triplet (p, q, r).
 * The value is determined by the sign of the cross product of the vectors (q - p) and (r - q).
 * * Returns:
 * 0 --> p, q, and r are collinear (or an angle of 180 degrees).
 * 1 --> Clockwise (right turn).
 * 2 --> Counterclockwise (left turn).
 */
int orientation(const Point& p, const Point& q, const Point& r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);

    if (std::abs(val) < 1e-9) return 0;  // Use epsilon for floating point comparison (Collinear)
    return (val > 0) ? 1 : 2;             // 1 for Clockwise (right), 2 for Counterclockwise (left)
}

/**
 * Custom comparison function used by std::sort to sort points by polar angle 
 * with respect to the global pivot p0.
 */
bool compare_points(const Point& p1, const Point& p2) {
    // 1. Check orientation
    int o = orientation(p0, p1, p2);

    // If p1, p2, and p0 are collinear (o == 0), sort by distance from p0.
    // The closer point comes first.
    if (o == 0) {
        return distSq(p0, p1) < distSq(p0, p2);
    }

    // If not collinear, p1 comes before p2 if the orientation (p0, p1, p2) is Counter-clockwise (2).
    // This sorts points in increasing order of polar angle.
    return (o == 2);
}

// Function to compute the Convex Hull using Graham Scan algorithm.
std::vector<Point> graham_scan(std::vector<Point>& points) {
    int n = points.size();
    if (n < 3) return points; // Hull is just the points themselves if there are 0, 1, or 2 points.

    json step;
    step["type"] = "start";
    step["points"] = json::array();
    for (const auto &p : g_points)
    {
        step["points"].push_back({{"x", p.x}, {"y", p.y}});
    }
    step["explanation"] = "Starting Quick Hull algorithm with " + std::to_string(g_points.size()) + " points.";
    simulationSteps.push_back(step);

    
    // 1. Find the point with the lowest y-coordinate. If there are ties, pick the one with the smallest x-coordinate.
    int min_y_index = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].y < points[min_y_index].y || 
            (points[i].y == points[min_y_index].y && points[i].x < points[min_y_index].x)) {
            min_y_index = i;
        }
    }
    // simulationSteps.push({ type: 'find_pivot', points: [...localPoints], pivot_id: pivot.id, explanation: `Find the pivot: the point with the lowest y-coordinate.` });
    simulationSteps.push_back({
        {"type", "find_pivot"},
        {"pivot_id", min_y_index},
        {"explanation", "Find the pivot: the point with the lowest y-coordinate."}
    });

    // Swap the minimum point with the first point (points[0]) and set it as the pivot p0.
    std::swap(points[0], points[min_y_index]);
    p0 = points[0];

    // 2. Sort the remaining n-1 points by polar angle with respect to p0.
    // If two points have the same angle, the closer one to p0 comes first.
    /* for (int i = 1; i < n; i++) {
        cout << "Before sorting: Point " << i << " = " << points[i] << std::endl;
    } */
    std::sort(points.begin() + 1, points.end(), compare_points);
    /* for (int i = 1; i < n; i++) {
        cout << "After sorting: Point " << i << " = " << points[i] << std::endl;
    } */
    // simulationSteps.push({ type: 'sort_by_angle', points: [...localPoints], pivot_id: pivot.id, sorted_ids: sortedPoints.map(p => p.id), explanation: `Sort all other points by polar angle with respect to the pivot.` });
    json sorted_ids = json::array();
    for (int i = 1; i < n; i++) {
        sorted_ids.push_back(points[i].id);
    }
    simulationSteps.push_back({
        {"type", "sort_by_angle"},
        {"pivot_id", min_y_index},
        {"sorted_ids", sorted_ids},
        {"explanation", "Sort all other points by polar angle with respect to the pivot."}
    });

    // 3. Remove points that are collinear with the pivot and the previous point in the sorted list.
    // This step is crucial for correctness when dealing with collinear points on the hull edge.
    // We only keep the furthest point in the collinear set.
    int m = 1; // 'm' is the new size of the array without extra collinear points
    for (int i = 1; i < n; i++) {
        // While the current point 'i' and the two points before it (m-1, i) are collinear,
        // we remove the middle point (m-1) by only keeping the furthest point 'i'.
        while (i < n - 1 && orientation(p0, points[i], points[i+1]) == 0) {
            i++;
        }
        points[m] = points[i];
        m++;
    }
                
    points.resize(m); // Resize the vector to the new effective size. (Now works with default constructor)

    if (m < 3) return points; // Hull is trivially the remaining points.

    // 4. Use a stack to build the hull.
    std::vector<Point> hull_stack;
    hull_stack.push_back(points[0]); // Pivot
    hull_stack.push_back(points[1]); // Second point
    hull_stack.push_back(points[2]); // Third point

    for (int i = 3; i < m; i++) {
        // While we have a right turn (Clockwise), pop the middle point off the stack.
        // The last point on the stack is p, the second to last is q. The current point is r.
        // We ensure that (q, p, r) forms a left turn (Counter-clockwise).
        // simulationSteps.push({ type: 'check_turn', points: [...localPoints], hull_ids: hull.map(h => h.id), check_ids: [p_second.id, p_top.id, point.id], explanation: `Checking turn: Previous -> Top -> Current. It's a right turn.` });
        json hull_ids = json::array();
        for (const auto& h : hull_stack) {
            hull_ids.push_back(h.id);
        }
        json check_ids = json::array();
        if (hull_stack.size() >= 2) {
            check_ids.push_back(hull_stack[hull_stack.size()-2].id);
            check_ids.push_back(hull_stack.back().id);
            check_ids.push_back(points[i].id);
        }
        simulationSteps.push_back({
            {"type", "check_turn"},
            {"hull_ids", hull_ids},
            {"check_ids", check_ids},
            {"explanation", "Checking turn: Previous -> Top -> Current. It's a right turn."}
        });
        while (hull_stack.size() > 1 && 
               orientation(hull_stack[hull_stack.size()-2], hull_stack.back(), points[i]) != 2) {
            hull_stack.pop_back();
            // simulationSteps.push({ type: 'remove_from_hull', points: [...localPoints], hull_ids: hull.map(h => h.id), popped_id: popped.id, explanation: `Right turn detected. Pop point from hull.` });
            json hull_ids = json::array();
            for (const auto& h : hull_stack) {
                hull_ids.push_back(h.id);
            }
            simulationSteps.push_back({
                {"type", "remove_from_hull"},
                {"hull_ids", hull_ids},
                {"explanation", "Right turn detected. Pop point from hull."}
            });
        }
        hull_stack.push_back(points[i]);
        // simulationSteps.push({ type: 'add_to_hull', points: [...localPoints], hull_ids: hull.map(h => h.id), added_id: point.id, explanation: `Left turn detected. Add point to hull.` });

        hull_ids = json::array();
        for (const auto& h : hull_stack) {
            hull_ids.push_back(h.id);
        }
        simulationSteps.push_back({
            {"type", "add_to_hull"},
            {"hull_ids", hull_ids},
            {"added_id", points[i].id},
            {"explanation", "Left turn detected. Add point to hull."}
        });
    }
    // simulationSteps.push({ type: 'end', points: [...localPoints], hull: hull, explanation: `Algorithm complete.` });
    json hull_ids = json::array();
    for (const auto& h : hull_stack) {
        hull_ids.push_back(h.id);
    }
    simulationSteps.push_back({
        {"type", "end"},
        {"hull", hull_ids},
        {"explanation", "Algorithm complete."}
    });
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