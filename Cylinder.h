#pragma once
#include "Circle.h"

class Cylinder : public Circle
{
	double* height;
public:
	Cylinder(double r, double h) : Circle(r) {
		this->height = new double(h);
	}
	~Cylinder() {
		delete this->height;
	}

	double calc_volume();
	std::string to_string() override;
};


