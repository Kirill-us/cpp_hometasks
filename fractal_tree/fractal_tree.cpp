#include "fractal_tree.h"
#include <FL/fl_draw.H>
#include <cmath>
#include <algorithm>
#include <string>

using namespace Graph_lib;

namespace {
    constexpr double PI = 3.14159265358979323846;
}

FractalTree::FractalTree(int width, int height, int level):
    area_width(width),
    area_height(height),
    iterations(level)
{
}

void FractalTree::set_iterations(int value)
{
    iterations = std::clamp(value, 1, 20);
}

void FractalTree::draw_branch(double x, double y, double length, double angle, int depth, unsigned int seed) const
{
    if (depth <= 0 || length < 1.0)
        return;

    double radians = angle * PI / 180.0;

    double next_x = x + std::sin(radians) * length;
    double next_y = y - std::cos(radians) * length;

    fl_line(
        static_cast<int>(x),
        static_cast<int>(y),
        static_cast<int>(next_x),
        static_cast<int>(next_y)
    );

    unsigned int value = seed * 1664525u + 1013904223u;

    double variation1 = (value % 1000) / 1000.0;
    value = value * 1664525u + 1013904223u;

    double variation2 = (value % 1000) / 1000.0;

    double left_angle = 23.0 + variation1 * 15.0;
    double right_angle = 23.0 + variation2 * 15.0;

    double factor_left = 0.70 + variation1 * 0.07;
    double factor_right = 0.70 + variation2 * 0.07;

    draw_branch(
        next_x,
        next_y,
        length * factor_left,
        angle - left_angle,
        depth - 1,
        seed * 2 + 1
    );

    draw_branch(
        next_x,
        next_y,
        length * factor_right,
        angle + right_angle,
        depth - 1,
        seed * 2 + 2
    );
}

void FractalTree::draw_lines() const
{
    if (iterations < 1)
        return;

    fl_color(fl_rgb_color(150, 255, 0));
    fl_line_style(FL_SOLID, 1);

    double center_x = area_width / 2.0;
    double bottom_y = area_height - 10.0;

    double trunk_length = area_height * 0.16;

    double trunk_top = bottom_y - trunk_length;

    fl_line(
        static_cast<int>(center_x),
        static_cast<int>(bottom_y),
        static_cast<int>(center_x),
        static_cast<int>(trunk_top)
    );

    draw_branch(
        center_x,
        trunk_top,
        area_height * 0.22,
        0.0,
        iterations,
        1
    );

    fl_color(fl_rgb_color(210, 210, 210));
    fl_font(FL_HELVETICA, 16);

    std::string info = "ITERATIONS: " + std::to_string(iterations);

    fl_draw(info.c_str(), 25, 30);

    fl_line_style(0);
}