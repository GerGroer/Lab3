#pragma once
#include <numbers>       // C++20
#include <string>


#include "Figures.h"

using std::string;

class Circle : public Figure {
    protected:
    double* radius;
    const double pi = std::numbers::pi;         // C++20
public:
    Circle(double radius) {
        this->radius = new double(radius);
    }

    ~Circle() override {
        delete this->radius;
    }

    double calc_area() override {
        const double r = *this->radius;

        return r * r * pi;
    }

    string to_string() override;
};


