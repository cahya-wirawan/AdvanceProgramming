#include "quickHull.h"
#include <random>
#include <fstream>
#include <iostream>
#include "readcsv.h"

using json = nlohmann::json;

json simulationSteps;
json confirmedHullEdges;

// Definiere die externs aus dem Header
std::vector<Point> g_points;
std::unordered_set<int> hull;

void quickHull(const std::vector<int> &idxs, int p1_idx, int p2_idx, int side)
{
    int ind = -1;
    double max_dist = 0.0;

    json candidateIds = json::array();
    for (int idx : idxs)
    {
        candidateIds.push_back(idx);
    }
    simulationSteps.push_back({{"type", "find_farthest_start"},
                               {"candidate_ids", candidateIds},
                               {"line", {p1_idx, p2_idx}},
                               {"explanation", "Find farthest point in the current partition."},
                               {"confirmedHullEdges", confirmedHullEdges}});

    const Point &p1 = g_points[p1_idx];
    const Point &p2 = g_points[p2_idx];

    // farthest index
    for (int id : idxs)
    {
        const Point &pt = g_points[id];
        int s = findSide(p1, p2, pt);
        if (s == side)
        {
            double d = lineDistAbs(p1, p2, pt);
            if (d > max_dist)
            {
                max_dist = d;
                ind = id;
            }
        }
    }

    if (ind == -1)
    {
        hull.insert(p1_idx);
        hull.insert(p2_idx);
        confirmedHullEdges.push_back({p1_idx, p2_idx});

        simulationSteps.push_back({{"type", "base_case"},
                                   {"line", {p1_idx, p2_idx}},
                                   {"explanation", "No points left in this partition. This edge is now part of the hull."},
                                   {"confirmedHullEdges", confirmedHullEdges}});
        return;
    }

    const Point &apex = g_points[ind];

    //  outside of apex to p1/p2 because we want the points on the other side
    int outsideApexP1 = -findSide(apex, p1, p2);
    int outsideApexP2 = -findSide(apex, p2, p1);

    std::vector<int> leftA;
    leftA.reserve(idxs.size() / 2);
    std::vector<int> leftB;
    leftB.reserve(idxs.size() / 2);

    // collect all point outside to continue recursion
    for (int id : idxs)
    {
        const Point &pt = g_points[id];
        if (findSide(apex, p1, pt) == outsideApexP1)
            leftA.push_back(id);
        if (findSide(apex, p2, pt) == outsideApexP2)
            leftB.push_back(id);
    }
    simulationSteps.push_back({{"type", "found_farthest"},
                               {"farthest_id", ind},
                               {"line", {p1_idx, p2_idx}},
                               {"explanation", "Farthest point found. Add it to the hull."},
                               {"confirmedHullEdges", confirmedHullEdges}});
    quickHull(leftA, ind, p1_idx, outsideApexP1);
    quickHull(leftB, ind, p2_idx, outsideApexP2);
}

void computeHull()
{
    confirmedHullEdges = json::array();
    hull.clear();
    if (g_points.size() < 3)
        return;

    json step;
    step["type"] = "start";
    step["points"] = json::array();
    for (const auto &p : g_points)
    {
        step["points"].push_back({{"x", p.first}, {"y", p.second}});
    }
    step["explanation"] = "Starting Quick Hull algorithm with " + std::to_string(g_points.size()) + " points.";
    simulationSteps.push_back(step);

    // initial leftmost and rightmost point
    int min_x = 0, max_x = 0;
    for (int i = 1; i < static_cast<int>(g_points.size()); ++i)
    {
        if (g_points[i].first < g_points[min_x].first)
            min_x = i;
            else if (g_points[i].first == g_points[min_x].first) {
                // Tie in x-coordinate, use y-coordinate to break tie
                if (g_points[i].second < g_points[min_x].second) {
                    min_x = i;
                }
            }
        if (g_points[i].first > g_points[max_x].first)
            max_x = i;
            else if (g_points[i].first == g_points[max_x].first) {
                // Tie in x-coordinate, use y-coordinate to break tie
                if (g_points[i].second > g_points[max_x].second) {
                    max_x = i;
                }
            }
    }

    std::vector<int> left, right;
    left.reserve(g_points.size() / 2);
    right.reserve(g_points.size() / 2);

    const Point &pmin = g_points[min_x];
    const Point &pmax = g_points[max_x];

    simulationSteps.push_back({{"type", "find_extremes"},
                               {"line", {min_x, max_x}},
                               {"explanation", "Find points with minimum and maximum X coordinates."}});

    for (int i = 0; i < static_cast<int>(g_points.size()); ++i)
    {
        int s = findSide(pmin, pmax, g_points[i]);
        if (s == 1)
            left.push_back(i);
        else if (s == -1)
            right.push_back(i);
    }

    quickHull(left, min_x, max_x, 1);
    quickHull(right, min_x, max_x, -1);

    json hullPoints = json::array();
    for (int idx : hull)
    {
        hullPoints.push_back(idx);
    }
    simulationSteps.push_back({{"type", "end"},
                               {"hull", hullPoints},
                               {"explanation", "Algorithm complete. The convex hull has been found."}});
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
            pts.emplace_back(dist(rng), dist(rng));
    }
    else {
        static auto seed_data = getRandomSeed();
        static std::seed_seq seq(seed_data.begin(), seed_data.end());
        std::mt19937_64 rng(seq);
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        for (std::size_t i = 0; i < N; ++i)
            pts.emplace_back(dist(rng), dist(rng));
    }
    return pts;
}

bool loadPointsFromCSV(const std::string &path, std::vector<Point> &out)
{
    auto data = readCSV(path);
    for (const auto &row : data)
    {
        if (row.size() < 2)
            continue;
        float x = std::stof(row[0]);
        float y = std::stof(row[1]);
        out.emplace_back(x, y);
    }
    return !out.empty();
}

bool loadPointsFromFile(const std::string &path, std::vector<Point> &out)
{
    std::ifstream in(path);
    if (!in)
        return false;

    std::size_t n = 0;
    if (!(in >> n))
        return false;

    out.clear();
    out.reserve(n);

    std::string line;
    std::getline(in, line); // consume rest of first line

    for (std::size_t i = 0; i < n; ++i)
    {
        if (!std::getline(in, line))
            return false;
        std::size_t comma = line.find(',');
        if (comma == std::string::npos)
            return false;
        double x = std::stod(line.substr(0, comma));
        double y = std::stod(line.substr(comma + 1));
        out.emplace_back(x, y);
    }
    return out.size() == n;
}

// same as computeHull but records steps
// new: recursive step collection
static void quickHull_rec_steps(const std::vector<int> &idxs,
                                int p1_idx, int p2_idx, int side,
                                std::vector<Step> &steps)
{
    // draw: current baseline between p1 and p2
    steps.push_back({Step::BaseLine, p1_idx, p2_idx, -1});

    int ind = -1;
    double max_dist = 0.0;

    const Point &p1 = g_points[p1_idx];
    const Point &p2 = g_points[p2_idx];

    // find farthest point on the given side
    for (int id : idxs)
    {
        const Point &pt = g_points[id];
        int s = findSide(p1, p2, pt);
        if (s == side)
        {
            double d = lineDistAbs(p1, p2, pt);
            if (d > max_dist)
            {
                max_dist = d;
                ind = id;
            }
        }
    }
    if (ind == -1)
    {
        hull.insert(p1_idx);
        hull.insert(p2_idx);
        // draw: edge between p1 and p2 is part of the hull
        steps.push_back({Step::AddEdge, p1_idx, p2_idx, -1});
        return;
    }

    // draw: mark the chosen apex point with respect to p1�p2
    steps.push_back({Step::ChosenApex, p1_idx, p2_idx, ind});

    const Point &apex = g_points[ind];
    int sideApexP1_P2 = -findSide(apex, p1, p2);
    int sideApexP2_P1 = -findSide(apex, p2, p1);

    std::vector<int> leftA;
    leftA.reserve(idxs.size() / 2);
    std::vector<int> leftB;
    leftB.reserve(idxs.size() / 2);

    for (int id : idxs)
    {
        const Point &pt = g_points[id];
        if (findSide(apex, p1, pt) == sideApexP1_P2)
            leftA.push_back(id);
        if (findSide(apex, p2, pt) == sideApexP2_P1)
            leftB.push_back(id);
    }

    quickHull_rec_steps(leftA, ind, p1_idx, sideApexP1_P2, steps);
    quickHull_rec_steps(leftB, ind, p2_idx, sideApexP2_P1, steps);
}

// --- NEU: �ffentliche History-API
std::vector<Step> computeHullSteps()
{
    std::vector<Step> steps;
    hull.clear();

    if (g_points.size() < 3)
        return steps;

    // linkesten und rechtesten Punkt finden
    int min_x = 0, max_x = 0;
    for (int i = 1; i < static_cast<int>(g_points.size()); ++i)
    {
        if (g_points[i].first < g_points[min_x].first)
            min_x = i;
        if (g_points[i].first > g_points[max_x].first)
            max_x = i;
    }

    // Punkte nach Seiten aufteilen
    std::vector<int> left;
    left.reserve(g_points.size() / 2);
    std::vector<int> right;
    right.reserve(g_points.size() / 2);

    const Point &pmin = g_points[min_x];
    const Point &pmax = g_points[max_x];

    for (int i = 0; i < static_cast<int>(g_points.size()); ++i)
    {
        int s = findSide(pmin, pmax, g_points[i]);
        if (s == 1)
            left.push_back(i);
        else if (s == -1)
            right.push_back(i);
    }

    // zwei Rekursionen starten und Steps sammeln
    quickHull_rec_steps(left, min_x, max_x, 1, steps);
    quickHull_rec_steps(right, min_x, max_x, -1, steps);

    return steps;
}
