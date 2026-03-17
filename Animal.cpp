#include "Animal.h"
#include <iostream>

void Animal::breathe() const {
    std::cout << "Animal breathes." << std::endl;
}

void Animal::eat() const {
    std::cout << "Animal eats." << std::endl;
}