#include "Teacher.h"
#include <sstream>

static std::string positionToString(Position pos) {
    switch (pos) {
    case Position::Assistant: return "ассистент";
    case Position::SeniorLecturer: return "ст.преподаватель";
    case Position::Docent: return "доцент";
    case Position::Professor: return "профессор";
    default: return "Неизвестно";
    }
}

Teacher::Teacher() : Human(), position(Position::Unknown) {}

Teacher::Teacher(const std::string& lastName, const std::string& firstName, const std::string& patronymic, Position pos, const std::vector<std::string>& subjects)
    : Human(lastName, firstName, patronymic), position(pos), subjects(subjects) {
}

void Teacher::addSubject(const std::string& subject) {
    subjects.push_back(subject);
}

std::string Teacher::getShortTeacherInfo() const {
    std::ostringstream oss;
    oss << getSurnameAndInitials() << " " << positionToString(position) << ": " << subjects.size();
    return oss.str();
}

std::string Teacher::getFullTeacherInfo() const {
    std::ostringstream oss;
    oss << getFullName() << " " << positionToString(position) << ": ";
    for (size_t i = 0; i < subjects.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << subjects[i];
    }
    return oss.str();
}