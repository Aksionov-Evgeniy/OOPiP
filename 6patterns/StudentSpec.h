#pragma once
#include <string>

enum class StudentType { BUDGET, CONTRACT, TARGET, FOREIGN };

class StudentSpec {
public:
    virtual ~StudentSpec() = default;
    virtual StudentType type() const = 0;
};

class BudgetSpec : public StudentSpec {
public:
    double sessionScholarship = 0.0;
    StudentType type() const override { return StudentType::BUDGET; }
};

class ContractSpec : public StudentSpec {
public:
    double contractCost = 0.0;
    StudentType type() const override { return StudentType::CONTRACT; }
};

class TargetSpec : public StudentSpec {
public:
    std::string organization;
    StudentType type() const override { return StudentType::TARGET; }
};

class ForeignSpec : public StudentSpec {
public:
    std::string country;
    StudentType type() const override { return StudentType::FOREIGN; }
};