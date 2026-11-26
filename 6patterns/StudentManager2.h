#pragma once
#include <vector>
#include <queue>
#include <stack>
#include "StudentFactory.h"
#include "StudentRegistry.h"
#include "StudentFactoryBase.h"
#include "Comparators2.h"
#include <fmt/core.h>
#include <fmt/format.h>
using namespace fmt::literals;
using namespace std;

class StudentManager2 {
private:
    vector<unique_ptr<Student2>> students;
    queue<Student2*> applicationQueue;
    priority_queue<Student2*, vector<Student2*>, CompareByDebtsAndMarkPtr> serviceQueue;
    stack<vector<unique_ptr<Student2>>> history;

    vector<unique_ptr<Student2>> makeSnapshot() const;
    void clearQueues();
    bool confirmQueueReset() const;
    void removeFromApplicationQueue(const string& recordBook);
    void removeFromServiceQueue(const string& recordBook);
public:
    void addStudent(unique_ptr<Student2> s);
    bool removeStudent(const string& recordBook);
    bool editStudent(const string& recordBook);
    void findStudent(const string& query) const;
    void filterStudents() const;
    void printAll() const;
    void saveToFile(const string& filename) const;
    void loadFromFile(const string& filename);

    void enqueueApplication(const string& recordBook);
    void processApplication();
    void processPriorityApplication();
    void showQueue() const;
    void showPriorityQueue() const;
    void undoLastAction();
    void showHistory() const;
};