#include "include/steps.h"
#include <fstream>

static void write_point(std::ostream& out, const Point& p) {
    out << "[" << p.first << "," << p.second << "]";
}
static void write_step(std::ostream& out, const Step& s) {
    out << "{\"k\":" << int(s.kind)
        << ",\"a\":" << s.a
        << ",\"b\":" << s.b
        << ",\"c\":" << s.c
        << "}";
}

bool write_steps_json(const std::string& path,
                      const std::vector<Point>& pts,
                      const std::vector<Step>& steps)
{
    std::ofstream out(path);
    if (!out) return false;

    out << "{\n  \"points\":[";
    for (size_t i=0;i<pts.size();++i) {
        if (i) out << ",";
        write_point(out, pts[i]);
    }
    out << "],\n  \"steps\":[";
    for (size_t i=0;i<steps.size();++i) {
        if (i) out << ",";
        write_step(out, steps[i]);
    }
    out << "]\n}\n";
    return true;
}
