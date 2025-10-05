#pragma once
#include <functional>
#include <string>
#include <utility>
#include <vector>

using Point = std::pair<double, double>;

struct Step {
    enum Kind { BaseLine, ChosenApex, AddEdge } kind;
    int a = -1;  // index punkt A
    int b = -1;  // index punkt B
    int c = -1;  // optionaler punkt (z. B. apex)
};

using StepSink = std::function<void(const Step&)>;

// schreibt Punkte + Steps als JSON auf die Platte
bool write_steps_json(const std::string& path,
    const std::vector<Point>& pts,
    const std::vector<Step>& steps);
