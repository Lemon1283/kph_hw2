#pragma once

#include "domain/total.hpp"
#include <vector>

struct CourseRepository {
    virtual ~CourseRepository() = default;
    virtual Course& get() = 0;
};

struct Result {
    Student student;
    double total;
};

struct Exporter {
    virtual ~Exporter() = default;
    virtual void save(const std::vector<Result>& results) = 0;
};

class Journal {
    CourseRepository& repository;
    Exporter& exporter;
    Total finalScore{finalWeight};
    Total currentScore{currentWeight};

public:
    Journal(CourseRepository& repository, Exporter& exporter)
        : repository(repository), exporter(exporter) {}

    const Course& course() const { return repository.get(); }

    void enroll(int id, const std::string& name) {
        repository.get().addStudent(id, name);
    }

    void addCriterion(int id, const std::string& name, int maximum, double weight) {
        repository.get().addCriterion(id, name, maximum, weight);
    }

    void grade(int student, int criterion, int score) {
        repository.get().grade(student, criterion, score);
    }

    void cancel(int student, int criterion) {
        repository.get().cancel(student, criterion);
    }

    double total(int student) const {
        return finalScore.calculate(course(), student);
    }

    double current(int student) const {
        return currentScore.calculate(course(), student);
    }

    void exportResults() const {
        std::vector<Result> results;
        for (const auto& [id, student] : course().roster()) {
            results.push_back({student, total(id)});
        }
        exporter.save(results);
    }
};
