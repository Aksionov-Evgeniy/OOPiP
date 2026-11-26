#include "StudentManager.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>
using namespace std;

void StudentManager::clearQueues() {
    queue<Student> emptyQ;
    swap(applicationQueue, emptyQ);

    priority_queue<Student, vector<Student>, CompareByDebtsAndMark> emptyPQ;
    swap(serviceQueue, emptyPQ);
}

bool StudentManager::confirmQueueReset() const {
    if (applicationQueue.empty() && serviceQueue.empty())
        return true;

    cout << "\n[ВНИМАНИЕ] В очереди заявок находятся данные ("
              << applicationQueue.size() << " шт.).\n"
              << "Изменение записей о студентах приведёт к ОЧИСТКЕ очереди.\n"
              << "Продолжить? (1 — да, 0 — отмена): ";
    int ans;
    while(true) {
        cin >> ans;
        if(cin.good()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if(ans == 1) return true;
    else return false;
}

void StudentManager::removeFromApplicationQueue(const string& recordBook) {
    queue<Student> rebuilt;
    while (!applicationQueue.empty()) {
        Student s = applicationQueue.front();
        applicationQueue.pop();
        if (s.getRecordBookNumber() != recordBook)
            rebuilt.push(s);
    }
    swap(applicationQueue, rebuilt);
}

void StudentManager::removeFromServiceQueue(const string& recordBook) {
    priority_queue<Student, vector<Student>, CompareByDebtsAndMark> rebuilt;
    while (!serviceQueue.empty()) {
        Student s = serviceQueue.top();
        serviceQueue.pop();
        if (s.getRecordBookNumber() != recordBook)
            rebuilt.push(s);
    }
    swap(serviceQueue, rebuilt);
}

void StudentManager::addStudent(const Student& s) {
    if (!confirmQueueReset()) { cout << "Операция отменена.\n"; return; }

    history.push(students);
    students.push_back(s);
    clearQueues();
    cout << "Студент добавлен. Очередь заявок очищена.\n";
}

bool StudentManager::removeStudent(const string& recordBook) {

    int foundIndex = -1;
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].getRecordBookNumber() == recordBook) {
            foundIndex = (int)i;
            break;
        }
    }

    if (foundIndex == -1) {
        cout << "Студент с такой зачёткой не найден.\n";
        return false;
    }

    if (!confirmQueueReset()) { cout << "Операция отменена.\n"; return false; }

    history.push(students);
    students.erase(students.begin() + foundIndex);
    clearQueues();
    cout << "Студент удалён. Очередь заявок очищена.\n";
    return true;
}

bool StudentManager::editStudent(const string& recordBook) {

    int foundIndex = -1;
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].getRecordBookNumber() == recordBook) {
            foundIndex = (int)i;
            break;
        }
    }

    if (foundIndex == -1) {
        cout << "Студент не найден.\n";
        return false;
    }

    if (!confirmQueueReset()) { cout << "Операция отменена.\n"; return false; }

    history.push(students);
    fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
    fmt::print("|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
    fmt::print("|{name:^40}|{rbn:^10}|{course:^5}|{group:^10}|{avgmark:^10}|{debts:^15}|\n",

        "name"_a = students[foundIndex].getFullName(),
        "rbn"_a = students[foundIndex].getRecordBookNumber(),
        "course"_a = students[foundIndex].getCourse(),
        "group"_a = students[foundIndex].getGroup(),
        "avgmark"_a = students[foundIndex].getAverageMark(),
        "debts"_a = students[foundIndex].hasDebts()? "да" : "нет");

    fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
    cout << "Введите новые данные:\n";
    cin >> students[foundIndex];
    
    clearQueues();
    cout << "Данные обновлены. Очередь заявок очищена.\n";
    return true;
}

void StudentManager::findStudent(const string& query) const {
    bool found = false;
    fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
    fmt::print("|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].getFullName().find(query) != string::npos ||
            students[i].getRecordBookNumber() == query ||
            students[i].getGroup() == query) {
            fmt::print("|{name:^40}|{rbn:^10}|{course:^5}|{group:^10}|{avgmark:^10}|{debts:^15}|\n",

            "name"_a = students[i].getFullName(),
            "rbn"_a = students[i].getRecordBookNumber(),
            "course"_a = students[i].getCourse(),
            "group"_a = students[i].getGroup(),
            "avgmark"_a = students[i].getAverageMark(),
            "debts"_a = students[i].hasDebts()? "да" : "нет");

            fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
            found = true;
        }
    }
    if (!found) { system("clear"); system("clear"); cout << "Ничего не найдено.\n"; }
}

void StudentManager::filterStudents() const {
    int course; float minMark; int debtChoice;
    cout << "Фильтр по курсу (0 — не учитывать): ";
    while(true) {
        cin >> course;
        if(cin.good()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Мин. средний балл (0 — не учитывать): ";
    while(true) {
        cin >> minMark;
        if(cin.good()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Задолженности (1 — да, 0 — нет, -1 — не важно): ";
    while(true) {
        cin >> debtChoice;
        if(cin.good()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    bool any = false;
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    fmt::print("|{:^5}|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "№", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    for (size_t i = 0; i < students.size(); i++) {
        if (course != 0 && students[i].getCourse() != course) continue;
        if (minMark != 0 && students[i].getAverageMark() < minMark) continue;
        if (debtChoice == 1 && !students[i].hasDebts()) continue;
        if (debtChoice == 0 && students[i].hasDebts()) continue;
        fmt::print("|{index:^5}|{name:^40}|{rbn:^10}|{course:^5}|{group:^10}|{avgmark:^10}|{debts:^15}|\n",

            "index"_a = i + 1,
            "name"_a = students[i].getFullName(),
            "rbn"_a = students[i].getRecordBookNumber(),
            "course"_a = students[i].getCourse(),
            "group"_a = students[i].getGroup(),
            "avgmark"_a = students[i].getAverageMark(),
            "debts"_a = students[i].hasDebts()? "да" : "нет");

        fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
        any = true;
    }
    if (!any) { system("clear"); system("clear"); cout << "Нет студентов, удовлетворяющих условию.\n"; }
}

void StudentManager::printAll() const {
    if (students.empty()) { cout << "Список пуст.\n"; return; }
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    fmt::print("|{:^5}|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "№", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    for (size_t i = 0; i < students.size(); i++) {
        fmt::print("|{index:^5}|{name:^40}|{rbn:^10}|{course:^5}|{group:^10}|{avgmark:^10}|{debts:^15}|\n",

        "index"_a = i + 1,
        "name"_a = students[i].getFullName(),
        "rbn"_a = students[i].getRecordBookNumber(),
        "course"_a = students[i].getCourse(),
        "group"_a = students[i].getGroup(),
        "avgmark"_a = students[i].getAverageMark(),
        "debts"_a = students[i].hasDebts()? "да" : "нет");

        fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    }
}

void StudentManager::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out) { cout << "Ошибка открытия файла.\n"; return; }
    out << students.size() << "\n";
    for (size_t i = 0; i < students.size(); i++) {
        out << students[i].getFullName() << "\n"
            << students[i].getRecordBookNumber() << "\n"
            << students[i].getCourse() << "\n"
            << students[i].getGroup() << "\n"
            << students[i].getAverageMark() << "\n"
            << students[i].hasDebts() << "\n";
    }
}

void StudentManager::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) { cout << "Ошибка открытия файла.\n"; return; }
    if (!confirmQueueReset()) { cout << "Загрузка отменена.\n"; return; }

    size_t n; in >> n; in.ignore();
    students.clear();
    for (size_t i = 0; i < n; ++i) {
        string name, recNum, group;
        int course; float mark; bool debts;
        getline(in, name);
        getline(in, recNum);
        in >> course; in.ignore();
        getline(in, group);
        in >> mark >> debts; in.ignore();
        students.emplace_back(name, recNum, course, group, mark, debts);
    }
    clearQueues();
}

void StudentManager::enqueueApplication(const Student& s) {
    int foundIndex = -1;
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].getRecordBookNumber() == s.getRecordBookNumber()) {
            foundIndex = (int)i;
            break;
        }
    }
    if (foundIndex == -1) {
        cout << "Студент с такой зачёткой не найден — заявка не создана.\n";
        return;
    }

    queue<Student> tmpQ = applicationQueue;
    while (!tmpQ.empty()) {
        if (tmpQ.front().getRecordBookNumber() == s.getRecordBookNumber()) {
            cout << "Заявка этого студента уже в очереди.\n";
            return;
        }
        tmpQ.pop();
    }

    applicationQueue.push(students[foundIndex]);
    serviceQueue.push(students[foundIndex]);
    cout << "Заявка добавлена в очереди.\n";
}

void StudentManager::processApplication() {
    if (applicationQueue.empty()) {
        cout << "Очередь заявок пуста.\n";
        return;
    }
    Student s = applicationQueue.front();
    applicationQueue.pop();
    removeFromServiceQueue(s.getRecordBookNumber());
}

void StudentManager::processPriorityApplication() {
    if (serviceQueue.empty()) {
        cout << "Очередь с приоритетом пуста.\n";
        return;
    }
    Student s = serviceQueue.top();
    serviceQueue.pop();
    removeFromApplicationQueue(s.getRecordBookNumber());
}

void StudentManager::showQueue() const {
    if (applicationQueue.empty()) { cout << "Очередь пуста.\n"; return; }
    queue<Student> copy = applicationQueue;

    int i = 1;
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    fmt::print("|{:^5}|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "№", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    while (!copy.empty()) {
        const Student& s = copy.front();
        fmt::print("|{index:^5}|{name:^40}|{rbn:^10}|{course:^5}|{group:^10}|{avgmark:^10}|{debts:^15}|\n",

        "index"_a = i++,
        "name"_a = s.getFullName(),
        "rbn"_a = s.getRecordBookNumber(),
        "course"_a = s.getCourse(),
        "group"_a = s.getGroup(),
        "avgmark"_a = s.getAverageMark(),
        "debts"_a = s.hasDebts() ? "да" : "нет");

        fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
        copy.pop();
    }
}

void StudentManager::showPriorityQueue() const {
    if (serviceQueue.empty()) { cout << "Очередь с приоритетом пуста.\n"; return; }
    priority_queue<Student, vector<Student>, CompareByDebtsAndMark> copy = serviceQueue;

    int i = 1;
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    fmt::print("|{:^5}|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "№", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    while (!copy.empty()) {
        const Student& s = copy.top();
        fmt::print("|{index:^5}|{name:^40}|{rbn:^10}|{course:^5}|{group:^10}|{avgmark:^10}|{debts:^15}|\n",

        "index"_a = i++,
        "name"_a = s.getFullName(),
        "rbn"_a = s.getRecordBookNumber(),
        "course"_a = s.getCourse(),
        "group"_a = s.getGroup(),
        "avgmark"_a = s.getAverageMark(),
        "debts"_a = s.hasDebts() ? "да" : "нет");

        fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
        copy.pop();
    }
}

void StudentManager::undoLastAction() {
    if (history.empty()) { cout << "История пуста.\n"; return; }
    if (!confirmQueueReset()) { cout << "Отмена отменена.\n"; return; }

    students = history.top();
    history.pop();
    clearQueues();
    cout << "Последнее действие отменено. Очередь заявок очищена.\n";
}

void StudentManager::showHistory() const {
    if (history.empty()) { cout << "История пуста.\n"; return; }
    cout << "В истории " << history.size() << " шагов (стек, LIFO). Следующий undo откатит последнее изменение записей.\n";
}