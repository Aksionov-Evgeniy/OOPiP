#include "StudentManager2.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>
using namespace std;

vector<unique_ptr<Student2>> StudentManager2::makeSnapshot() const {
    vector<unique_ptr<Student2>> snap;
    snap.reserve(students.size());
    for (size_t i = 0; i < students.size(); i++) {
        snap.push_back(students[i]->clone());
    }
    return snap;
}

void StudentManager2::clearQueues() {
    queue<Student2*> emptyQ;
    swap(applicationQueue, emptyQ);

    priority_queue<Student2*, vector<Student2*>, CompareByDebtsAndMarkPtr> emptyPQ;
    swap(serviceQueue, emptyPQ);
}

bool StudentManager2::confirmQueueReset() const {
    if (applicationQueue.empty() && serviceQueue.empty())
        return true;

    cout << "\n[ВНИМАНИЕ] В очередях есть данные (FIFO: "
         << applicationQueue.size()
         << ", приоритетных: " << serviceQueue.size() << ").\n"
         << "Изменение записей о студентах приведёт к ОЧИСТКЕ очередей.\n"
         << "Продолжить? (1 — да, 0 — отмена): ";

    int ans = 0;
    while (true) {
        cin >> ans;
        if (cin.good()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
        cin.clear();
        cout << "Ошибка. Введите число: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return ans == 1;
}

void StudentManager2::removeFromApplicationQueue(const string& recordBook) {
    queue<Student2*> rebuilt;
    while (!applicationQueue.empty()) {
        Student2* s = applicationQueue.front();
        applicationQueue.pop();
        if (s->getRecordBookNumber() != recordBook)
            rebuilt.push(s);
    }
    swap(applicationQueue, rebuilt);
}

void StudentManager2::removeFromServiceQueue(const string& recordBook) {
    priority_queue<Student2*, vector<Student2*>, CompareByDebtsAndMarkPtr> rebuilt;
    while (!serviceQueue.empty()) {
        Student2* s = serviceQueue.top();
        serviceQueue.pop();
        if (s->getRecordBookNumber() != recordBook)
            rebuilt.push(s);
    }
    swap(serviceQueue, rebuilt);
}

void StudentManager2::addStudent(unique_ptr<Student2> s) {
    if (!s) { cout << "Ошибка: пустой указатель.\n"; return; }
    if (!confirmQueueReset()) { cout << "Операция отменена.\n"; return; }

    history.push(makeSnapshot());
    students.push_back(std::move(s));
    clearQueues();
    cout << "Студент добавлен. Очереди очищены.\n";
}

bool StudentManager2::removeStudent(const string& recordBook) {
    int foundIndex = -1;
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i]->getRecordBookNumber() == recordBook) {
            foundIndex = (int)i;
            break;
        }
    }
    if (foundIndex == -1) {
        cout << "Студент с такой зачёткой не найден.\n";
        return false;
    }

    if (!confirmQueueReset()) { cout << "Операция отменена.\n"; return false; }

    history.push(makeSnapshot());
    students.erase(students.begin() + foundIndex);
    clearQueues();
    cout << "Студент удалён. Очереди очищены.\n";
    return true;
}

bool StudentManager2::editStudent(const string& recordBook) {
    int foundIndex = -1;
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i]->getRecordBookNumber() == recordBook) {
            foundIndex = (int)i;
            break;
        }
    }
    if (foundIndex == -1) {
        cout << "Студент не найден.\n";
        return false;
    }

    if (!confirmQueueReset()) { cout << "Операция отменена.\n"; return false; }

    history.push(makeSnapshot());

    fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
    fmt::print("|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
    fmt::print("|{name:^40}|{rbn:^10}|{course:^5}|{group:^10}|{avgmark:^10}|{debts:^15}|\n",

        "name"_a = (*students[foundIndex]).getFullName(),
        "rbn"_a = (*students[foundIndex]).getRecordBookNumber(),
        "course"_a = (*students[foundIndex]).getCourse(),
        "group"_a = (*students[foundIndex]).getGroup(),
        "avgmark"_a = (*students[foundIndex]).getAverageMark(),
        "debts"_a = (*students[foundIndex]).hasDebts()? "да" : "нет");

    fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
    cout << "Введите новые данные:\n";
    cin >> *students[foundIndex];
    
    clearQueues();
    cout << "Данные обновлены. Очередь заявок очищена.\n";
    return true;
}

void StudentManager2::findStudent(const string& query) const {
    bool found = false;
    fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
    fmt::print("|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i]->getFullName().find(query) != string::npos ||
            students[i]->getRecordBookNumber() == query ||
            students[i]->getGroup() == query) {
            fmt::print("|{name:^40}|{rbn:^10}|{course:^5}|{group:^10}|{avgmark:^10}|{debts:^15}|\n",

            "name"_a = (*students[i]).getFullName(),
            "rbn"_a = (*students[i]).getRecordBookNumber(),
            "course"_a = (*students[i]).getCourse(),
            "group"_a = (*students[i]).getGroup(),
            "avgmark"_a = (*students[i]).getAverageMark(),
            "debts"_a = (*students[i]).hasDebts()? "да" : "нет");

            fmt::print("+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "");
            found = true;
        }
    }
    if (!found) { system("clear"); system("clear"); cout << "Ничего не найдено.\n"; }
}

void StudentManager2::filterStudents() const {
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
        if (course != 0 && students[i]->getCourse() != course) continue;
        if (minMark != 0 && students[i]->getAverageMark() < minMark) continue;
        if (debtChoice == 1 && !students[i]->hasDebts()) continue;
        if (debtChoice == 0 && students[i]->hasDebts()) continue;
        fmt::print("|{index:^5}|{name:^40}|{rbn:^10}|{course:^5}|{group:^10}|{avgmark:^10}|{debts:^15}|\n",

            "index"_a = i + 1,
            "name"_a = students[i]->getFullName(),
            "rbn"_a = students[i]->getRecordBookNumber(),
            "course"_a = students[i]->getCourse(),
            "group"_a = students[i]->getGroup(),
            "avgmark"_a = students[i]->getAverageMark(),
            "debts"_a = students[i]->hasDebts()? "да" : "нет");

        fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
        any = true;
    }
    if (!any) { system("clear"); system("clear"); cout << "Нет студентов, удовлетворяющих условию.\n"; }
}

void StudentManager2::printAll() const {
    if (students.empty()) { cout << "Список пуст.\n"; return; }
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    fmt::print("|{:^5}|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "№", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    for (size_t i = 0; i < students.size(); i++) {
        fmt::print("|{index:^5}|{name:^40}|{rbn:^10}|{course:^5}|{group:^10}|{avgmark:^10}|{debts:^15}|\n",

        "index"_a = i + 1,
        "name"_a = students[i]->getFullName(),
        "rbn"_a = students[i]->getRecordBookNumber(),
        "course"_a = students[i]->getCourse(),
        "group"_a = students[i]->getGroup(),
        "avgmark"_a = students[i]->getAverageMark(),
        "debts"_a = students[i]->hasDebts()? "да" : "нет");

        fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    }
}

void StudentManager2::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out) { cout << "Ошибка открытия файла.\n"; return; }
    out << students.size() << "\n";
    for (size_t i = 0; i < students.size(); i++) {
        out << students[i]->category() << "\n"
            << students[i]->getFullName() << "\n"
            << students[i]->getRecordBookNumber() << "\n"
            << students[i]->getCourse() << "\n"
            << students[i]->getGroup() << "\n"
            << students[i]->getAverageMark() << "\n"
            << students[i]->hasDebts() << "\n";
    }
}

void StudentManager2::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) { cout << "Ошибка открытия файла.\n"; return; }
    if (!confirmQueueReset()) { cout << "Загрузка отменена.\n"; return; }

    size_t n; in >> n; in.ignore();
    students.clear();

    for (size_t i = 0; i < n; ++i) {
        string category, name, recNum, group;
        int course; float mark; bool debts;

        getline(in, category);
        getline(in, name);
        getline(in, recNum);
        in >> course; in.ignore();
        getline(in, group);
        in >> mark >> debts; in.ignore();

        auto s = StudentFactory::create(StudentFactory::typeFromString(category));
        if (!s) { cout << "Неизвестная категория: " << category << "\n"; continue; }
        s->setFullName(name);
        s->setRecordBookNumber(recNum);
        s->setCourse(course);
        s->setGroup(group);
        s->setAverageMark(mark);
        s->setHasDebts(debts);
        students.push_back(std::move(s));
    }
    clearQueues();
}

void StudentManager2::enqueueApplication(const string& recordBook) {
    int foundIndex = -1;
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i]->getRecordBookNumber() == recordBook) {
            foundIndex = (int)i;
            break;
        }
    }
    if (foundIndex == -1) {
        cout << "Студент с такой зачёткой не найден — заявка не создана.\n";
        return;
    }

    queue<Student2*> tmpQ = applicationQueue;
    while (!tmpQ.empty()) {
        if (tmpQ.front()->getRecordBookNumber() == recordBook) {
            cout << "Заявка этого студента уже в очереди.\n";
            return;
        }
        tmpQ.pop();
    }

    Student2* p = students[foundIndex].get();
    applicationQueue.push(p);
    serviceQueue.push(p);
    cout << "Заявка добавлена в обе очереди.\n";
}

void StudentManager2::processApplication() {
    if (applicationQueue.empty()) {
        cout << "Очередь заявок пуста.\n";
        return;
    }
    Student2* s = applicationQueue.front();
    applicationQueue.pop();
    removeFromServiceQueue(s->getRecordBookNumber());
}

void StudentManager2::processPriorityApplication() {
    if (serviceQueue.empty()) {
        cout << "Очередь с приоритетом пуста.\n";
        return;
    }
    Student2* s = serviceQueue.top();
    serviceQueue.pop();
    removeFromApplicationQueue(s->getRecordBookNumber());
}

void StudentManager2::showQueue() const {
    if (applicationQueue.empty()) { cout << "Очередь FIFO пуста.\n"; return; }
    queue<Student2*> copy = applicationQueue;

    int i = 1;
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    fmt::print("|{:^5}|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "№", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    while (!copy.empty()) {
        const Student2& s = *copy.front();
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

void StudentManager2::showPriorityQueue() const {
    if (serviceQueue.empty()) { cout << "Очередь с приоритетом пуста.\n"; return; }
    priority_queue<Student2*, vector<Student2*>, CompareByDebtsAndMarkPtr> copy = serviceQueue;

    int i = 1;
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    fmt::print("|{:^5}|{:^40}|{:^10}|{:^5}|{:^10}|{:^10}|{:^15}|\n", "№", "ФИО", "Зачётка", "Курс", "Группа", "Балл", "Задолженность");
    fmt::print("+{:-^5}+{:-^40}+{:-^10}+{:-^5}+{:-^10}+{:-^10}+{:-^15}+\n", "", "", "", "", "", "", "");
    while (!copy.empty()) {
        const Student2& s = *copy.top();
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

void StudentManager2::undoLastAction() {
    if (history.empty()) { cout << "История пуста.\n"; return; }
    if (!confirmQueueReset()) { cout << "Отмена отменена.\n"; return; }

    students = std::move(history.top());
    history.pop();
    clearQueues();
    cout << "Последнее действие отменено. Очереди очищены.\n";
}

void StudentManager2::showHistory() const {
    if (history.empty()) { cout << "История пуста.\n"; return; }
    cout << "В истории " << history.size() << " шагов (стек, LIFO). Следующий undo откатит последнее изменение записей.\n";
}