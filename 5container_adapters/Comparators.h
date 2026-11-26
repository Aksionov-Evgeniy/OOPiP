#pragma once
#include "Student.h"

class CompareByDebtsAndMark {
public:
    bool operator()(const Student& a, const Student& b) const {
        if (a.hasDebts() != b.hasDebts())
            return !a.hasDebts();
        return a.getAverageMark() < b.getAverageMark();
    }
};