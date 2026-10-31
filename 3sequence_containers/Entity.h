#pragma once
#include <iostream>
#include <fmt/core.h>
#include <fmt/format.h>
using namespace fmt::literals;
using namespace std;

class Entity {
    protected:
        int id;
        string name;
    public:
        Entity() {
            id = 0;
            name = "Name";
        }
        Entity(int i, string n) {
            id = i;
            name = n;
        }
        Entity(const Entity &obj) {
            id = obj.id;
            name = obj.name;
        }
        virtual ~Entity() {}

        int get_id()         { return id; }
        string get_name()    { return name; }
        void set_id(int i)   { id = i; }
        void set_name(string n) { name = n; }

        virtual void ShowEntity() = 0;
        virtual string GetType() = 0;
};