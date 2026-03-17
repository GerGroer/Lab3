#include "Cylinder.h"
#include <sstream>

using std::string;
using std::stringstream;

string Cylinder::to_string() {
    stringstream ss;

    ss << "{"
        << "\n\t\"figure_type\": \"cylinder\","
        << "\n\t\"height\": " << *height << ","
        << "\n\t\"volume\": " << this->calc_volume() 
        << "\n}";

    return ss.str();
}