#pragma once
#include <memory>
#include "Student2.h"
#include "BudgetStudent.h"
#include "ContractStudent.h"
#include "TargetStudent.h"
#include "ForeignStudent.h"

class StudentFactoryBase {
public:
    virtual ~StudentFactoryBase() = default;
    virtual unique_ptr<Student2> create() const = 0;
};

class BudgetFactory : public StudentFactoryBase {
public:
    unique_ptr<Student2> create() const override {
        return make_unique<BudgetStudent>();
    }
};

class ContractFactory : public StudentFactoryBase {
public:
    unique_ptr<Student2> create() const override {
        return make_unique<ContractStudent>();
    }
};

class TargetFactory : public StudentFactoryBase {
public:
    unique_ptr<Student2> create() const override {
        return make_unique<TargetStudent>();
    }
};

class ForeignFactory : public StudentFactoryBase {
public:
    unique_ptr<Student2> create() const override {
        return make_unique<ForeignStudent>();
    }
};