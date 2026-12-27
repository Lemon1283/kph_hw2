#include "adapters/storage.hpp"
#include <cctype>
#include <iostream>
#include <sstream>

struct Container {
    MemoryRepository repository;
    CsvExporter exporter;
    Journal journal{repository, exporter};
};

void showCourse(const Course& course) {
    std::cout << "Студенты:\n";
    for (const auto& [id, student] : course.roster()) {
        std::cout << id << " " << student.name << '\n';
    }
    std::cout << "Критерии:\n";
    for (const auto& [id, criterion] : course.rubric()) {
        std::cout << id << " " << criterion.name << ", максимум " << criterion.maximum
                  << ", вес " << criterion.weight << '\n';
    }
}

void showGrades(const Journal& journal, int student) {
    const auto& course = journal.course();
    const auto& grades = course.gradesOf(student);
    std::cout << course.roster().at(student).name << '\n';
    for (const auto& [id, criterion] : course.rubric()) {
        std::cout << id << " " << criterion.name << ": ";
        if (grades.count(id)) {
            std::cout << grades.at(id).score() << "/" << criterion.maximum;
        } else {
            std::cout << "нет оценки";
        }
        std::cout << '\n';
    }
    std::cout << "По выставленным: " << journal.current(student)
              << ", итог: " << journal.total(student) << "/10\n";
}

void execute(Journal& journal, const std::string& line) {
    std::istringstream input(line);
    std::string command, name;
    int student, criterion, score, maximum;
    double weight;
    input >> command;
    auto number = [&input](auto& value) {
        if (!(input >> value)) {
            return false;
        }
        return input.eof() || std::isspace(input.peek());
    };
    auto finished = [&input] {
        input >> std::ws;
        return input.eof();
    };

    if (command == "student" && number(student) && std::getline(input >> std::ws, name)) {
        journal.enroll(student, name);
    } else if (command == "criterion" && number(criterion) && number(maximum) && number(weight)
               && std::getline(input >> std::ws, name)) {
        journal.addCriterion(criterion, name, maximum, weight);
    } else if (command == "list" && finished()) {
        showCourse(journal.course());
        return;
    } else if (command == "grade" && number(student) && number(criterion) && number(score) && finished()) {
        journal.grade(student, criterion, score);
    } else if (command == "cancel" && number(student) && number(criterion) && finished()) {
        journal.cancel(student, criterion);
    } else if (command == "show" && number(student) && finished()) {
        showGrades(journal, student);
        return;
    } else if (command == "export" && finished()) {
        journal.exportResults();
        std::cout << "Итоги записаны в results.csv\n";
        return;
    } else {
        throw std::invalid_argument("Проверьте команду и параметры");
    }
    std::cout << "Готово\n";
}

int main() {
    Container app;
    std::cout << "ПОС\nstudent номер имя\ncriterion номер максимум вес название\n"
                 "list — студенты и критерии\ngrade студент критерий балл — поставить или исправить\n"
                 "cancel студент критерий — отменить\nshow студент — оценки и итог\n"
                 "export — сохранить итоги в CSV, exit — выход\n";
    std::string line;
    while (std::cout << "> " && std::getline(std::cin, line) && line != "exit") {
        try {
            execute(app.journal, line);
        } catch (const std::exception& error) {
            std::cout << error.what() << '\n';
        }
    }
}
