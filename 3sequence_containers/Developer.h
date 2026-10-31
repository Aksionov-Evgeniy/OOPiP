#pragma once
#include "Entity.h"

class Developer : public Entity {
    private:
        string country;
        int founded_year;
    public:
        Developer() : Entity() {
            country = "Country";
            founded_year = 2000;
        }
        Developer(int i, string n, string c, int y) : Entity(i, n) {
            country = c;
            founded_year = y;
        }
        Developer(const Developer &obj) : Entity(obj) {
            country = obj.country;
            founded_year = obj.founded_year;
        }
        virtual ~Developer() {}

        string get_country()      { return country; }
        int    get_founded_year() { return founded_year; }
        void   set_country(string c) { country = c; }
        void   set_founded_year(int y) { founded_year = y; }


        virtual void ShowEntity() {
            cout << string(45, '-') << endl;
            fmt::print("|{:^5}|{:^15}|{:^15}|{:^5}|\n", id, name, country, founded_year);
            cout << string(45, '-') << endl;
        }
        string GetType() { return "Developer"; }
};