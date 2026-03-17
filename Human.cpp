#include "Human.h"

Human::Human() : firstName("Неизвестно"), lastName("Неизвестно"), patronymic("Неизвестно") {}

Human::Human(const std::string& lName, const std::string& fName, const std::string& patr)
    : lastName(lName), firstName(fName), patronymic(patr) {
}

std::string Human::getSurnameAndInitials() const {
    std::string result = lastName + " ";
    if (!firstName.empty() && firstName != "Неизвестно") {
        result += firstName[0];
        result += ".";
    }
    if (!patronymic.empty() && patronymic != "Неизвестно") {
        result += patronymic[0];
        result += ".";
    }
    return result;
}

std::string Human::getFullName() const {
    return lastName + " " + firstName + " " + patronymic;
}