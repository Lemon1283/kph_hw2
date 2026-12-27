#include "adapters/storage.hpp"
#include <cmath>

struct TestExporter : Exporter {
    std::vector<Result> rows;
    void save(const std::vector<Result>& results) override {
        rows = results;
    }
};

void check(bool condition) {
    if (!condition) {
        throw std::runtime_error("Проверка не прошла");
    }
}

bool closeEnough(double actual, double expected) {
    return std::abs(actual - expected) < 1e-9;
}

template<class Action>
void expectError(Action action) {
    try {
        action();
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error("Ожидалась ошибка");
}

int main() {
    MemoryRepository repository;
    TestExporter exporter;
    Journal journal(repository, exporter);
    journal.enroll(1, "Иван");
    journal.enroll(2, "Анна");
    check(closeEnough(journal.total(1), 0));
    journal.addCriterion(1, "Тест", 20, 1);
    journal.addCriterion(2, "Экзамен", 10, 3);
    expectError([&] { journal.enroll(1, "Игорь"); });
    expectError([&] { journal.enroll(3, "  "); });
    expectError([&] { journal.addCriterion(1, "ДЗ", 5, 1); });
    expectError([&] { journal.addCriterion(3, "ДЗ", 0, 1); });
    expectError([&] { journal.addCriterion(3, "ДЗ", 5, -1); });
    expectError([&] { journal.grade(3, 1, 0); });
    expectError([&] { journal.grade(1, 3, 0); });
    expectError([&] { journal.grade(1, 1, -1); });
    journal.grade(1, 1, 20);
    expectError([&] { journal.grade(1, 1, 21); });
    check(closeEnough(journal.current(1), 10) && closeEnough(journal.total(1), 2.5));
    journal.grade(1, 2, 0);
    check(closeEnough(journal.current(1), 2.5));
    journal.grade(1, 2, 6);
    check(closeEnough(journal.total(1), 7));
    journal.exportResults();
    check(exporter.rows.size() == 2);
    check(closeEnough(exporter.rows[0].total, 7));
    check(closeEnough(exporter.rows[1].total, 0));
    journal.cancel(1, 1);
    check(closeEnough(journal.current(1), 6) && closeEnough(journal.total(1), 4.5));
    expectError([&] { journal.cancel(1, 1); });
}
