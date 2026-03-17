#include "Student.h"
#include <sstream>
#include <iomanip>
#include <numeric>

Student::Student() : Human(), scores() {}

Student::Student(const std::string& lastName, const std::string& firstName, const std::string& patronymic, const std::vector<int>& scores)
    : Human(lastName, firstName, patronymic), scores(scores) {
}

void Student::addScore(int score) {
    scores.push_back(score);
}

double Student::getAverageScore() const {
    if (scores.empty()) return 0.0;
    double sum = std::accumulate(scores.begin(), scores.end(), 0.0);
    return sum / scores.size();
}

std::string Student::getShortStudentInfo() const {
    std::ostringstream oss;
    oss << getSurnameAndInitials() << ": " << std::fixed << std::setprecision(2) << getAverageScore();
    return oss.str();
}

std::string Student::getFullStudentInfo() const {
    std::ostringstream oss;
    oss << getFullName() << ": ";
    for (int score : scores) {
        oss << score << " ";
    }
    oss << "- " << std::fixed << std::setprecision(2) << getAverageScore();
    return oss.str();
}