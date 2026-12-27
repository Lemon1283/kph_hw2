#pragma once

#include "application/journal.hpp"
#include <fstream>
#include <iomanip>

class MemoryRepository : public CourseRepository {
    Course course;

public:
    Course& get() override { return course; }
};

struct CsvExporter : Exporter {
    void save(const std::vector<Result>& results) override {
        std::ofstream file("results.csv");
        file << "id,name,total\n" << std::fixed << std::setprecision(2);
        for (const auto& row : results) {
            file << row.student.id << ',' << std::quoted(row.student.name, '"', '"')
                 << ',' << row.total << '\n';
        }
        file.close();
        if (!file) {
            throw std::runtime_error("Не удалось записать results.csv");
        }
    }
};
