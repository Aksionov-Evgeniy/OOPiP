#pragma once
#include <vector>
#include <queue>
#include <stack>
#include "Student.h"
#include "Comparators.h"
#include <fmt/core.h>
#include <fmt/format.h>
using namespace fmt::literals;
using namespace std;

class StudentManager {
private:
    vector<Student> students;
    queue<Student> applicationQueue;
    priority_queue<Student, vector<Student>, CompareByDebtsAndMark> serviceQueue;
    stack<vector<Student>> history;

    void clearQueues();
    bool confirmQueueReset() const;

    void removeFromApplicationQueue(const string& recordBook);
    void removeFromServiceQueue(const string& recordBook);
public:
    void addStudent(const Student& s);
    bool removeStudent(const string& recordBook);
    bool editStudent(const string& recordBook);
    void findStudent(const string& query) const;
    void filterStudents() const;
    void printAll() const;
    void saveToFile(const string& filename) const;
    void loadFromFile(const string& filename);

    void enqueueApplication(const Student& s);
    void processApplication();
    void processPriorityApplication();
    void showQueue() const;
    void showPriorityQueue() const;
    void undoLastAction();
    void showHistory() const;
};