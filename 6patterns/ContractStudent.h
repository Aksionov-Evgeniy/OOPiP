#pragma once
#include "Student2.h"

class ContractStudent : public Student2 {
public:
    using Student2::Student2;

    double scholarship() const override { return 0.0; }

    string category() const override { return "контракт"; }

    unique_ptr<Student2> clone() const override {
        return make_unique<ContractStudent>(*this);
    }

    static unique_ptr<Student2> make() {
        return make_unique<ContractStudent>();
    }
};