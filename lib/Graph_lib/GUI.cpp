// #include <sstream>
// #include <string>

// #include "GUI.h"

// using namespace Graph_lib;

// void Button::attach(Window& win)
// {
//   pw = new Fl_Button{loc.x, loc.y, width, height, label.c_str()};
//   // pass this widget with the callback function
//   pw->callback(reinterpret_cast<Fl_Callback*>(do_it), this);
//   own = &win;
// }

// int In_box::get_int()
// {
//   Fl_Input& pi = reference_to<Fl_Input>(pw);
//   const char* p = pi.value();
//   if (!isdigit(p[0]))
//     return -999999;
//   return atoi(p);
// }

// std::string In_box::get_string()
// {
//   Fl_Input& pi = reference_to<Fl_Input>(pw);
//   return std::string(pi.value());
// }

// void In_box::attach(Window& win)
// {
//   pw = new Fl_Input{loc.x, loc.y, width, height, label.c_str()};
//   own = &win;
// }

// void Out_box::put(int i)
// {
//   Fl_Output& po = reference_to<Fl_Output>(pw);
//   std::stringstream ss;
//   ss << i;
//   po.value(ss.str().c_str());
// }

// void Out_box::put(const std::string& s) { reference_to<Fl_Output>(pw).value(s.c_str()); }

// void Out_box::attach(Window& win)
// {
//   pw = new Fl_Output{loc.x, loc.y, width, height, label.c_str()};
//   own = &win;
// }

// int Menu::attach(Button& b)
// {
//   b.width = width;
//   b.height = height;

//   switch (k)
//   {
//   case horizontal:
//     b.loc = Point{loc.x + offset, loc.y};
//     offset += b.width;
//     break;
//   case vertical:
//     b.loc = Point{loc.x, loc.y + offset};
//     offset += b.height;
//     break;
//   }
//   selection.push_back(&b);
//   return int(selection.size() - 1);
// }

// int Menu::attach(Button* p)
// {
//   //  owned.push_back(p);
//   return attach(*p);
// }



#include <sstream>
#include <string>
#include <cctype>
#include <cstdlib>

#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Output.H>
#include <FL/fl_draw.H>

#include "GUI.h"

using namespace Graph_lib;

// ------------------------------------------------------------
// Button
// ------------------------------------------------------------

void Button::attach(Window& win)
{
    auto* button = new Fl_Button{
        loc.x, loc.y, width, height, label.c_str()
    };

    // Цветовая схема
    button->color(fl_rgb_color(48, 58, 73));
    button->selection_color(fl_rgb_color(53, 200, 244));
    button->labelcolor(fl_rgb_color(220, 230, 240));

    // Шрифт
    button->labelfont(FL_HELVETICA_BOLD);
    button->labelsize(18);

    // Внешний вид
    button->box(FL_FLAT_BOX);

    // Обработчик нажатия
    button->callback(
        reinterpret_cast<Fl_Callback*>(do_it), this
    );

    pw = button;
    own = &win;
}

// ------------------------------------------------------------
// In_box
// ------------------------------------------------------------

int In_box::get_int()
{
    Fl_Input& pi = reference_to<Fl_Input>(pw);

    const char* p = pi.value();

    if (!p || !std::isdigit(
        static_cast<unsigned char>(p[0]))) {
        return -999999;
    }

    return std::atoi(p);
}

std::string In_box::get_string()
{
    Fl_Input& pi = reference_to<Fl_Input>(pw);

    return std::string(pi.value());
}

void In_box::attach(Window& win)
{
    auto* input = new Fl_Input{
        loc.x, loc.y, width, height, label.c_str()
    };

    pw = input;
    own = &win;
}

// ------------------------------------------------------------
// Out_box
// ------------------------------------------------------------

void Out_box::put(int i)
{
    Fl_Output& po = reference_to<Fl_Output>(pw);

    std::stringstream ss;
    ss << i;

    po.value(ss.str().c_str());
}

void Out_box::put(const std::string& s)
{
    reference_to<Fl_Output>(pw).value(s.c_str());
}

void Out_box::attach(Window& win)
{
    auto* output = new Fl_Output{
        loc.x, loc.y, width, height, label.c_str()
    };

    // Цвет информационного поля
    output->color(fl_rgb_color(35, 43, 55));
    output->textcolor(fl_rgb_color(53, 200, 244));

    // Шрифт информации
    output->textfont(FL_COURIER);
    output->textsize(14);

    // Оформление
    output->box(FL_FLAT_BOX);
    output->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    pw = output;
    own = &win;
}

// ------------------------------------------------------------
// Menu
// ------------------------------------------------------------

int Menu::attach(Button& b)
{
    b.width = width;
    b.height = height;

    switch (k) {
        case horizontal:
            b.loc = Point{loc.x + offset, loc.y};
            offset += b.width;
            break;

        case vertical:
            b.loc = Point{loc.x, loc.y + offset};
            offset += b.height;
            break;
    }

    selection.push_back(&b);

    return int(selection.size() - 1);
}

int Menu::attach(Button* p)
{
    return attach(*p);
}
