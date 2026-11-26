#pragma once
#include "Student2.h"

class BudgetStudent : public Student2 {
public:
    using Student2::Student2;

    double scholarship() const override {
        if (debts || averageMark < 6.0f) return 0.0;
        return 100.0 + averageMark * 10.0;
    }

    string category() const override { return "бюджет"; }

    unique_ptr<Student2> clone() const override {
        return make_unique<BudgetStudent>(*this);
    }

    static unique_ptr<Student2> make() {
        return make_unique<BudgetStudent>();
    }
};