#pragma once
#include "Student2.h"

class TargetStudent : public Student2 {
public:
    using Student2::Student2;

    double scholarship() const override {
        if (debts) return 0.0;
        return 150.0 + averageMark * 5.0;
    }

    string category() const override { return "целевой"; }

    unique_ptr<Student2> clone() const override {
        return make_unique<TargetStudent>(*this);
    }

    static unique_ptr<Student2> make() {
        return make_unique<TargetStudent>();
    }
};