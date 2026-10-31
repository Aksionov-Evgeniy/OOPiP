#pragma once
#include <iostream>
using namespace std;

class Date {
    private:
        int day, month, year;
    public:
        Date() {
            day = 1; 
            month = 1;
            year = 2000;
        }
        Date(int d, int m, int y) {
            day = d;
            month = m;
            year = y;
        }
        Date(const Date &obj) {
            day = obj.day;
            month = obj.month;
            year = obj.year;
        }
        ~Date() {}

        int get_day()   { return day; }
        int get_month() { return month; }
        int get_year()  { return year; }
        void set_day(int d)   { day = d; }
        void set_month(int m) { month = m; }
        void set_year(int y)  { year = y; }

        string to_string_date() {
            string result = "";
            if (day < 10)
                result += "0";
            result += to_string(day);
            result += ".";
            if (month < 10) 
                result += "0";
            result += to_string(month);
            result += ".";
            result += to_string(year);
            return result;
        }
};