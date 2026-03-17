#pragma once
#include "Human.h"
#include <vector>
#include <string>

enum class Position { Assistant, SeniorLecturer, Docent, Professor, Unknown };

class Teacher : public Human {
private:
    Position position;
    std::vector<std::string> subjects;

public:
    Teacher();
    Teacher(const std::string& lastName, const std::string& firstName, const std::string& patronymic, Position pos, const std::vector<std::string>& subjects);

    void addSubject(const std::string& subject);
    std::string getShortTeacherInfo() const;
    std::string getFullTeacherInfo() const;

    Position getPosition() const { return position; }
    const std::vector<std::string>& getSubjects() const { return subjects; }
    size_t getSubjectCount() const { return subjects.size(); }
};

