#include "Triangle.h"
#include <sstream>
#include <cmath>

using std::stringstream;

string Triangle::to_string() {
    stringstream ss;
    ss << "{"
        << "\n\t\"figure_type\": \"triangle\","
        << "\n\t\"sides\": [" << *a << ", " << *b << ", " << *c << "],"
        << "\n\t\"area\": " << this->calc_area()
        << "\n}";
    return ss.str();
}
