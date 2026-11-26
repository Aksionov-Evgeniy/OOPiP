#pragma once
#include "Student2.h"

class ForeignStudent : public Student2 {
public:
    using Student2::Student2;

    double scholarship() const override {
        if (debts || averageMark < 7.0f) return 0.0;
        return 80.0 + averageMark * 8.0;
    }

    string category() const override { return "иностранный"; }

    unique_ptr<Student2> clone() const override {
        return make_unique<ForeignStudent>(*this);
    }

    static unique_ptr<Student2> make() {
        return make_unique<ForeignStudent>();
    }
};