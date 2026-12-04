#include "Graph.h"
#include "Window.h"
#include "fractal_tree.h"
#include <FL/Fl.H>
#include <iostream>

using namespace Graph_lib;

class TreeWindow : public Window {
public:
    TreeWindow(Point position, int width, int height, const std::string& title): Window(position, width, height, title), tree(width, height, iterations)
    {
        color(fl_rgb_color(34, 34, 34));
        attach(tree);
    }

    int handle(int event) override
    {
        if (event == FL_KEYDOWN) {
            int key = Fl::event_key();

            if (key == '+' || key == '=') {
                if (iterations < max_iterations) {
                    ++iterations;
                    update_tree();
                }
                return 1;
            }

            if (key == '-') {
                if (iterations > min_iterations) {
                    --iterations;
                    update_tree();
                }
                return 1;
            }
        }

        return Window::handle(event);
    }

private:
    static constexpr int min_iterations = 1;
    static constexpr int max_iterations = 20;

    int iterations = 11;

    FractalTree tree;

    void update_tree()
    {
        tree.set_iterations(iterations);
        redraw();
    }
};

int main()
{
    try {
        TreeWindow window(
            Point{100, 100},
            900,
            800,
            "Fractal Tree"
        );

        return Fl::run();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
