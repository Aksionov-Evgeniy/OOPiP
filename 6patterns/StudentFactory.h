#pragma once
#include <memory>
#include "Student2.h"
#include "StudentSpec.h"
#include "BudgetStudent.h"
#include "ContractStudent.h"
#include "TargetStudent.h"
#include "ForeignStudent.h"

class StudentFactory {
public:
    static unique_ptr<Student2> create(StudentType type) {
        switch (type) {
            case StudentType::BUDGET:   return make_unique<BudgetStudent>();
            case StudentType::CONTRACT: return make_unique<ContractStudent>();
            case StudentType::TARGET:   return make_unique<TargetStudent>();
            case StudentType::FOREIGN:  return make_unique<ForeignStudent>();
        }
        return nullptr;
    }

    static unique_ptr<Student2> create(const StudentSpec& spec) {
        switch (spec.type()) {
            case StudentType::BUDGET:   return make_unique<BudgetStudent>();
            case StudentType::CONTRACT: return make_unique<ContractStudent>();
            case StudentType::TARGET:   return make_unique<TargetStudent>();
            case StudentType::FOREIGN:  return make_unique<ForeignStudent>();
        }
        return nullptr;
    }

    static StudentType typeFromString(const string& s) {
        if (s == "бюджет")   return StudentType::BUDGET;
        if (s == "контракт") return StudentType::CONTRACT;
        if (s == "целевой")  return StudentType::TARGET;
        return StudentType::FOREIGN;
    }
};