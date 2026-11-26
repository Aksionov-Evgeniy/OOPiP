#pragma once
#include <vector>
#include <utility>
#include <memory>
#include "Student2.h"

using StudentMaker = unique_ptr<Student2>(*)();

class StudentRegistry {
    static vector<pair<int, StudentMaker>>& reg() {
        static vector<pair<int, StudentMaker>> r;
        return r;
    }
    static int& counter() { static int c = 0; return c; }
public:
    static int registerType(StudentMaker maker) {
        int id = counter()++;
        reg().push_back({id, maker});
        return id;
    }
    static unique_ptr<Student2> make(int id) {
        return reg().at(id).second();
    }
    static size_t count() { return reg().size(); }
};