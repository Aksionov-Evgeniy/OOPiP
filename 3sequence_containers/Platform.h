#pragma once
#include "Entity.h"

class Platform : public Entity {
    private:
        string type;
        string vendor;
    public:
        Platform() : Entity() {
            type = "Type";
            vendor = "Vendor";
        }
        Platform(int i, string n, string t, string v) : Entity(i, n) {
            type = t;
            vendor = v;
        }
        Platform(const Platform &obj) : Entity(obj) {
            type = obj.type;
            vendor = obj.vendor;
        }
        virtual ~Platform() {}

        string get_type()   { return type; }
        string get_vendor() { return vendor; }
        void   set_type(string t)   { type = t; }
        void   set_vendor(string v) { vendor = v; }

        virtual void ShowEntity() {
            cout << string(55, '-') << endl;
            fmt::print("|{:^5}|{:^15}|{:^15}|{:^15}|\n", id, name, type, vendor);
            cout << string(55, '-') << endl;
        }
        string GetType() { return "Platform"; }
};