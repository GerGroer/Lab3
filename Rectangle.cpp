#include "Rectangle.h"

#include <sstream>

using std::stringstream;

string Rectangle::to_string() {
    stringstream ss;

    ss << "{"
        << "\n\t"
        << "\"figure_type\": \"rectangle\","
        << "\n\t"
        << "\"area\": " << this->calc_area()
        << "\n"
        << "}";

    return ss.str();
}
