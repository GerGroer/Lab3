#pragma once
#include "Figures.h"
#include <cmath>
#include <string>

class Triangle : public Figure{
	double* a;
	double* b;
	double* c;

public:
	Triangle(double a, double b, double c) {
		this->a = new double(a);
		this->b = new double(b);
		this->c = new double(c);
	}

	~Triangle() override {
		delete a;
		delete b;
		delete c;
	}
	
	double calc_area() override {
		double p = (*a + *b + *c) / 2.0;
		return sqrt(p * (p - *a) * (p - *b) * (p - *c));
	}

	string to_string() override;
};

