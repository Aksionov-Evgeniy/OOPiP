#pragma once
#include "Student2.h"

class CompareByDebtsAndMarkPtr {
public:
    bool operator()(const Student2* a, const Student2* b) const {
        if (a->hasDebts() != b->hasDebts())
            return !a->hasDebts();
        return a->getAverageMark() < b->getAverageMark();
    }
};