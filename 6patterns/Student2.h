#pragma once
#include <iostream>
using namespace std;

class Student2 {
protected:
    string fullName;
    string recordBookNumber;
    int course;
    string group;
    float averageMark;
    bool debts;

public:
    Student2() {
        fullName = "";
        recordBookNumber = "";
        course = 0;
        group = "";
        averageMark = 0.0;
        debts = false;
    }
    Student2(string name, string recNum, int crs, string grp, float avgMark, bool hasDebts) {
        fullName = name;
        recordBookNumber = recNum;
        course = crs;
        group = grp;
        averageMark = avgMark;
        debts = hasDebts;
    }
    virtual ~Student2() = default;

    virtual double scholarship() const = 0;
    virtual string category() const = 0;
    virtual unique_ptr<Student2> clone() const = 0;

    string getFullName() const { return fullName; }
    string getRecordBookNumber() const { return recordBookNumber; }
    int getCourse() const { return course; }
    string getGroup() const { return group; }
    float getAverageMark() const { return averageMark; }
    bool hasDebts() const { return debts; }

    void setFullName(string name) { fullName = name; }
    void setRecordBookNumber(string rbn) { recordBookNumber = rbn; }
    void setCourse(int c) { course = c; }
    void setGroup(string g) { group = g; }
    void setAverageMark(float m) { averageMark = m; }
    void setHasDebts(bool d) { debts = d; }

    friend ostream& operator<<(ostream& os, const Student2& s) {
        os << s.fullName << " | Зачётка: " << s.recordBookNumber
           << " | Курс: " << s.course
           << " | Группа: " << s.group
           << " | Ср. балл: " << s.averageMark
           << " | Задолженности: " << (s.debts ? "да" : "нет");
        return os;
    }

    friend istream& operator>>(istream& is, Student2& s) {
        cout << "ФИО: "; getline(is, s.fullName);
        cout << "Номер зачётки: "; getline(is, s.recordBookNumber);
        cout << "Курс: ";
        while(true) {
            is >> s.course;
            if(cin.good() && s.course > 0 && s.course < 5) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
            cin.clear();
            cout << "Ошибка. Введите число" << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Группа: "; getline(is, s.group);
        cout << "Средний балл: ";
        while(true) {
            is >> s.averageMark;
            if(cin.good() && s.averageMark >= 0 && s.averageMark <= 10) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
            cin.clear();
            cout << "Ошибка. Введите число" << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Есть задолженности (1/0): ";
        while(true) {
            is >> s.debts;
            if(cin.good() && (s.debts == 0 || s.debts == 1)) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
            cin.clear();
            cout << "Ошибка. Введите число" << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        return is;
    }

    bool operator==(const Student2& other) const {
        return recordBookNumber == other.recordBookNumber;
    }
};