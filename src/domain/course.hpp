#pragma once

#include <cmath>
#include <map>
#include <stdexcept>
#include <string>

struct Student {
    int id;
    std::string name;
};

struct Criterion {
    int id;
    std::string name;
    int maximum;
    double weight;
};

using Rubric = std::map<int, Criterion>;

class Evaluation {
    int points;

    explicit Evaluation(int points) : points(points) {}

public:
    static Evaluation create(const Rubric& rubric, int criterionId, int score) {
        auto criterion = rubric.find(criterionId);
        if (criterion == rubric.end()) {
            throw std::invalid_argument("Критерия нет в рубрикаторе");
        }
        if (score < 0 || score > criterion->second.maximum) {
            throw std::invalid_argument("Балл за пределами критерия");
        }
        return Evaluation(score);
    }

    int score() const { return points; }
};

using Grades = std::map<int, Evaluation>;

class Course {
    std::map<int, Student> students;
    Rubric criteria;
    std::map<int, Grades> grades;

    void requireStudent(int id) const {
        if (!students.count(id)) {
            throw std::invalid_argument("Студент не найден");
        }
    }

public:
    void addStudent(int id, const std::string& name) {
        if (id <= 0 || name.find_first_not_of(" \t\r\n") == std::string::npos) {
            throw std::invalid_argument("Укажите положительный номер и имя");
        }
        if (!students.emplace(id, Student{id, name}).second) {
            throw std::invalid_argument("Номер студента занят");
        }
        grades.emplace(id, Grades{});
    }

    void addCriterion(int id, const std::string& name, int maximum, double weight) {
        if (id <= 0 || maximum <= 0 || weight <= 0 || !std::isfinite(weight)
            || name.find_first_not_of(" \t\r\n") == std::string::npos) {
            throw std::invalid_argument("Нужны название, положительные номер, максимум и вес");
        }
        if (!criteria.emplace(id, Criterion{id, name, maximum, weight}).second) {
            throw std::invalid_argument("Номер критерия занят");
        }
    }

    void grade(int student, int criterion, int score) {
        requireStudent(student);
        auto evaluation = Evaluation::create(criteria, criterion, score);
        grades.at(student).insert_or_assign(criterion, evaluation);
    }

    void cancel(int student, int criterion) {
        requireStudent(student);
        if (!grades.at(student).erase(criterion)) {
            throw std::invalid_argument("Оценка не найдена");
        }
    }

    const Grades& gradesOf(int student) const {
        requireStudent(student);
        return grades.at(student);
    }

    const auto& roster() const { return students; }
    const Rubric& rubric() const { return criteria; }
};
