#ifndef FRACTAL_TREE_H
#define FRACTAL_TREE_H

#include "Graph.h"

namespace Graph_lib {

class FractalTree : public Shape {
public:
    FractalTree(int width, int height, int iterations);

    void set_iterations(int value);

    void draw_lines() const override;

private:
    int area_width;
    int area_height;
    int iterations;

    void draw_branch(
        double x,
        double y,
        double length,
        double angle,
        int depth,
        unsigned int seed
    ) const;
};

}

#endif