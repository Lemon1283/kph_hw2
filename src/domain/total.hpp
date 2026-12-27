#pragma once

#include "course.hpp"

using WeightRule = double (*)(const Criterion&, bool);

inline double finalWeight(const Criterion& criterion, bool) {
    return criterion.weight;
}

inline double currentWeight(const Criterion& criterion, bool graded) {
    return graded ? criterion.weight : 0;
}

class Total {
    WeightRule weightOf;

public:
    explicit Total(WeightRule rule) : weightOf(rule) {}

    double calculate(const Course& course, int student) const {
        const auto& grades = course.gradesOf(student);
        long double sum = 0;
        long double weights = 0;
        for (const auto& [id, criterion] : course.rubric()) {
            auto grade = grades.find(id);
            double weight = weightOf(criterion, grade != grades.end());
            if (grade != grades.end()) {
                long double points = grade->second.score();
                sum += points / criterion.maximum * weight;
            }
            weights += weight;
        }
        return weights == 0 ? 0 : sum / weights * 10;
    }
};
