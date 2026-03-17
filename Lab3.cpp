#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <numeric>
#include <sstream>
#include <iomanip>

// Задание 2
#include "Fish.h"
#include "Bird.h"
#include "FlyingBird.h"

// Задание 3
#include "Student.h"
#include "Teacher.h"

// Задание 4
#include "Summator.h"
#include "SquareSummator.h"
#include "CubeSummator.h"

// Прототипы функций для работы с файлами (Задание 3)
void saveStudentsToFile(const std::vector<Student>& students, const std::string& filename);
void loadStudentsFromFile(std::vector<Student>& students, const std::string& filename);
void saveTeachersToFile(const std::vector<Teacher>& teachers, const std::string& filename);
void loadTeachersFromFile(std::vector<Teacher>& teachers, const std::string& filename);

// Вспомогательная функция для конвертации строки в Position (для загрузки из файла)
Position stringToPosition(const std::string& posStr);

int main() {
    std::cout << "=== Задание 2: Иерархия Animal ===" << std::endl;
    // Раннее связывание (объекты созданы как конкретные типы)
    Fish fish1;
    Bird bird1;
    FlyingBird flyingBird1;
    std::cout << "--- Раннее связывание ---" << std::endl;
    fish1.breathe();
    fish1.eat();
    fish1.swim();
    std::cout << std::endl;
    bird1.breathe();
    bird1.eat();
    bird1.lay_eggs();
    std::cout << std::endl;
    flyingBird1.breathe();
    flyingBird1.eat();
    flyingBird1.lay_eggs();
    flyingBird1.fly();
    std::cout << std::endl;

    // Позднее связывание (указатели на базовый класс)
    std::cout << "--- Позднее связывание ---" << std::endl;
    Animal* animalPtr1 = new Fish();
    Animal* animalPtr2 = new Bird();
    Animal* animalPtr3 = new FlyingBird();

    animalPtr1->breathe();
    animalPtr1->eat();
    // animalPtr1->swim(); // Нельзя, метод не в интерфейсе Animal
    std::cout << std::endl;
    animalPtr2->breathe();
    animalPtr2->eat();
    std::cout << std::endl;
    animalPtr3->breathe();
    animalPtr3->eat();

    // Чтобы вызвать специфические методы, нужно привести тип (downcast)
    std::cout << "--- Вызов специфических методов через downcast ---" << std::endl;
    dynamic_cast<Fish*>(animalPtr1)->swim();
    dynamic_cast<Bird*>(animalPtr2)->lay_eggs();
    dynamic_cast<FlyingBird*>(animalPtr3)->lay_eggs();
    dynamic_cast<FlyingBird*>(animalPtr3)->fly();

    delete animalPtr1;
    delete animalPtr2;
    delete animalPtr3;

    std::cout << "\n=== Задание 3: Human, Student, Teacher ===" << std::endl;

    // Создание массивов студентов и преподавателей
    std::vector<Student> students;
    std::vector<Teacher> teachers;

    // Заполнение студентов
    students.emplace_back("Иванов", "Иван", "Иванович", std::vector<int>{5, 4, 5, 4, 5}); // Средний 4.6
    students.emplace_back("Петров", "Петр", "Петрович", std::vector<int>{3, 3, 2, 3, 3}); // Средний 2.8
    students.emplace_back("Сидоров", "Сидр", "Сидорович", std::vector<int>{4, 4, 4, 4}); // Средний 4.0
    students.emplace_back("Смирнова", "Анна", "Александровна", std::vector<int>{5, 5, 5, 5, 5, 5}); // Средний 5.0, 6 оценок
    students.emplace_back("Кузнецов", "Алексей", "Михайлович", std::vector<int>{2, 2, 3, 2}); // Средний 2.25
    students.emplace_back("Попова", "Елена", "Владимировна", std::vector<int>{4, 5, 4, 5, 4}); // Средний 4.4
    students.emplace_back("Васильев", "Дмитрий", "Сергеевич", std::vector<int>{3, 3, 3, 3, 3}); // Средний 3.0
    students.emplace_back("Соколов", "Андрей", "Павлович", std::vector<int>{4, 3, 4, 3, 4}); // Средний 3.6
    students.emplace_back("Михайлова", "Ольга", "Игоревна", std::vector<int>{5, 5, 4, 5}); // Средний 4.75
    students.emplace_back("Новиков", "Игорь", "Викторович", std::vector<int>{2, 2, 2, 2, 2, 2}); // Средний 2.0, 6 оценок

    // Заполнение преподавателей
    teachers.emplace_back("Лекторова", "Лариса", "Николаевна", Position::Professor, std::vector<std::string>{"ОС", "Информатика", "Языки программирования", "Структуры данных"});
    teachers.emplace_back("Доцентов", "Дмитрий", "Иванович", Position::Docent, std::vector<std::string>{"Физика", "Математика"});
    teachers.emplace_back("Ассистентов", "Антон", "Сергеевич", Position::Assistant, std::vector<std::string>{"Информатика"});
    teachers.emplace_back("Старшев", "Семен", "Петрович", Position::SeniorLecturer, std::vector<std::string>{"История", "Философия", "Культурология"});
    teachers.emplace_back("Профессоров", "Петр", "Николаевич", Position::Professor, std::vector<std::string>{"Физика", "Астрономия", "Космология", "Математика", "Диффуры"}); // Много предметов
    teachers.emplace_back("Доцентова", "Дарья", "Алексеевна", Position::Docent, std::vector<std::string>{"Биология", "Химия"});
    teachers.emplace_back("Лекторов", "Лев", "Львович", Position::Professor, std::vector<std::string>{"Литература"});
    teachers.emplace_back("Старцева", "София", "Романовна", Position::SeniorLecturer, std::vector<std::string>{"Английский", "Немецкий"});
    teachers.emplace_back("Ассистенкова", "Алина", "Олеговна", Position::Assistant, std::vector<std::string>{"Информатика", "Программирование"});
    teachers.emplace_back("Доцентов", "Даниил", "Эдуардович", Position::Docent, std::vector<std::string>{"Информатика", "Вычислительная математика", "Методы оптимизации"});

    std::cout << "Массивы студентов и преподавателей созданы." << std::endl;

    // --- Демонстрация работы с файлами ---
    std::cout << "\n--- Демонстрация сохранения/загрузки в файл ---" << std::endl;
    saveStudentsToFile(students, "students.txt");
    saveTeachersToFile(teachers, "teachers.txt");
    std::cout << "Данные сохранены в файлы students.txt и teachers.txt" << std::endl;

    std::vector<Student> loadedStudents;
    std::vector<Teacher> loadedTeachers;
    loadStudentsFromFile(loadedStudents, "students.txt");
    loadTeachersFromFile(loadedTeachers, "teachers.txt");

    std::cout << "Загружено студентов: " << loadedStudents.size() << std::endl;
    std::cout << "Загружено преподавателей: " << loadedTeachers.size() << std::endl;
    if (!loadedStudents.empty()) {
        std::cout << "Пример загруженного студента: " << loadedStudents[0].getShortStudentInfo() << std::endl;
    }
    if (!loadedTeachers.empty()) {
        std::cout << "Пример загруженного преподавателя: " << loadedTeachers[0].getShortTeacherInfo() << std::endl;
    }
    std::cout << "-------------------------------------------" << std::endl;

    // Используем загруженные данные для дальнейшей работы
    students = loadedStudents;
    teachers = loadedTeachers;

    // --- Вывод информации по заданию ---
    std::cout << "\n=== Результаты запросов (по загруженным данным) ===" << std::endl;

    // 1. Студенты со средним баллом > 4
    std::cout << "1. Студенты со средним баллом > 4:" << std::endl;
    for (const auto& student : students) {
        if (student.getAverageScore() > 4.0) {
            std::cout << "   " << student.getShortStudentInfo() << std::endl;
        }
    }

    // 2. Студенты со средним баллом < 3
    std::cout << "\n2. Студенты со средним баллом < 3:" << std::endl;
    for (const auto& student : students) {
        if (student.getAverageScore() < 3.0) {
            std::cout << "   " << student.getShortStudentInfo() << std::endl;
        }
    }

    // 3. Полная информация о студенте с наибольшим количеством оценок
    std::cout << "\n3. Студент с наибольшим количеством оценок:" << std::endl;
    if (!students.empty()) {
        auto maxScoreStudentIt = std::max_element(students.begin(), students.end(),
            [](const Student& a, const Student& b) {
                return a.getScoreCount() < b.getScoreCount();
            });
        std::cout << "   " << maxScoreStudentIt->getFullStudentInfo() << std::endl;
    }

    // 4. Краткая информация обо всех доцентах
    std::cout << "\n4. Информация о доцентах:" << std::endl;
    for (const auto& teacher : teachers) {
        if (teacher.getPosition() == Position::Docent) {
            std::cout << "   " << teacher.getShortTeacherInfo() << std::endl;
        }
    }

    // 5. Полная информация о профессоре с наибольшим количеством предметов
    std::cout << "\n5. Профессор с наибольшим количеством предметов:" << std::endl;
    Teacher* professorWithMostSubjects = nullptr;
    size_t maxSubjects = 0;
    for (const auto& teacher : teachers) {
        if (teacher.getPosition() == Position::Professor && teacher.getSubjectCount() > maxSubjects) {
            maxSubjects = teacher.getSubjectCount();
            professorWithMostSubjects = const_cast<Teacher*>(&teacher); // Убираем константность для вывода
        }
    }
    if (professorWithMostSubjects) {
        std::cout << "   " << professorWithMostSubjects->getFullTeacherInfo() << std::endl;
    }

    // 6. Полная информация о преподавателях, ведущих информатику
    std::cout << "\n6. Преподаватели, ведущие 'Информатику':" << std::endl;
    for (const auto& teacher : teachers) {
        const auto& subjects = teacher.getSubjects();
        if (std::find(subjects.begin(), subjects.end(), "Информатика") != subjects.end()) {
            std::cout << "   " << teacher.getFullTeacherInfo() << std::endl;
        }
    }

    std::cout << "\n=== Задание 4: Сумматоры ===" << std::endl;
    int N = 5;
    std::cout << "N = " << N << std::endl;

    // Раннее связывание
    Summator simpleSum;
    SquareSummator squareSum;
    CubeSummator cubeSum;

    std::cout << "--- Раннее связывание ---" << std::endl;
    std::cout << "Сумма 1..N: " << simpleSum.sum(N) << " (ожидаем " << (N * (N + 1) / 2) << ")" << std::endl;
    std::cout << "Сумма квадратов: " << squareSum.sum(N) << " (ожидаем " << (N * (N + 1) * (2 * N + 1) / 6) << ")" << std::endl;
    std::cout << "Сумма кубов: " << cubeSum.sum(N) << " (ожидаем " << (N * N * (N + 1) * (N + 1) / 4) << ")" << std::endl;

    // Позднее связывание
    std::cout << "--- Позднее связывание ---" << std::endl;
    Summator* sumPtr1 = new Summator();
    Summator* sumPtr2 = new SquareSummator();
    Summator* sumPtr3 = new CubeSummator();

    std::cout << "Сумма 1..N: " << sumPtr1->sum(N) << std::endl;
    std::cout << "Сумма квадратов: " << sumPtr2->sum(N) << std::endl;
    std::cout << "Сумма кубов: " << sumPtr3->sum(N) << std::endl;

    delete sumPtr1;
    delete sumPtr2;
    delete sumPtr3;

    return 0;
}

// ========== Реализация функций для работы с файлами (Задание 3) ==========

void saveStudentsToFile(const std::vector<Student>& students, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для записи студентов: " << filename << std::endl;
        return;
    }
    file << students.size() << std::endl;
    for (const auto& student : students) {
        file << student.getFullName() << std::endl; // Или можно сохранять по частям
        // Упрощенно: сохраняем имя, фамилию, отчество отдельно для надежности загрузки
        // В реальном проекте нужен более надежный парсинг, но для демо сойдет.
        const auto& scores = student.getScores();
        file << scores.size() << " ";
        for (int score : scores) {
            file << score << " ";
        }
        file << std::endl;
    }
    file.close();
}

void loadStudentsFromFile(std::vector<Student>& students, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для чтения студентов: " << filename << std::endl;
        return;
    }
    students.clear();
    size_t count;
    file >> count;
    file.ignore();

    for (size_t i = 0; i < count; ++i) {
        std::string lastName, firstName, patronymic;
        file >> lastName >> firstName >> patronymic;

        size_t scoreCount;
        file >> scoreCount;
        std::vector<int> scores(scoreCount);
        for (size_t j = 0; j < scoreCount; ++j) {
            file >> scores[j];
        }
        file.ignore(); 

        students.emplace_back(lastName, firstName, patronymic, scores);
    }
    file.close();
}

void saveTeachersToFile(const std::vector<Teacher>& teachers, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для записи преподавателей: " << filename << std::endl;
        return;
    }
    file << teachers.size() << std::endl;
    for (const auto& teacher : teachers) {
        file << teacher.getFullName() << std::endl;
    
        file << static_cast<int>(teacher.getPosition()) << std::endl;
        const auto& subjects = teacher.getSubjects();
        file << subjects.size() << std::endl;
        for (const auto& subject : subjects) {
            file << subject << std::endl;
        }
    }
    file.close();
}

void loadTeachersFromFile(std::vector<Teacher>& teachers, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для чтения преподавателей: " << filename << std::endl;
        return;
    }
    teachers.clear();
    size_t count;
    file >> count;
    file.ignore();

    for (size_t i = 0; i < count; ++i) {
        std::string lastName, firstName, patronymic;
        file >> lastName >> firstName >> patronymic;

        int posInt;
        file >> posInt;
        Position pos = static_cast<Position>(posInt);
        file.ignore();

        size_t subjectCount;
        file >> subjectCount;
        file.ignore();
        std::vector<std::string> subjects(subjectCount);
        for (size_t j = 0; j < subjectCount; ++j) {
            std::getline(file, subjects[j]);
        }

        teachers.emplace_back(lastName, firstName, patronymic, pos, subjects);
    }
    file.close();
}


Position stringToPosition(const std::string& posStr) {
    if (posStr == "ассистент") return Position::Assistant;
    if (posStr == "ст.преподаватель") return Position::SeniorLecturer;
    if (posStr == "доцент") return Position::Docent;
    if (posStr == "профессор") return Position::Professor;
    r