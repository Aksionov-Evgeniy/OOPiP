#include <iostream>
#include <limits>
#include "StudentManager2.cpp"
#include "StudentFactory.h"
#include "StudentRegistry.h"
#include "StudentFactoryBase.h"

using namespace std;

void lab6() {
    StudentRegistry::registerType(&BudgetStudent::make);
    StudentRegistry::registerType(&ContractStudent::make);
    StudentRegistry::registerType(&TargetStudent::make);
    StudentRegistry::registerType(&ForeignStudent::make);

    int choice = -1;
    StudentManager2 manager;
    manager.loadFromFile("students2.txt");

    while (choice != 0) {
        cout << "\n" << string(50, '=') << "\n\n";
        cout << "\t1. Добавить студента\n";
        cout << "\t2. Удалить студента\n";
        cout << "\t3. Редактировать студента\n";
        cout << "\t4. Найти студента\n";
        cout << "\t5. Фильтр студентов\n";
        cout << "\t6. Показать всех\n";
        cout << "\t7. Добавить заявку в очередь\n";
        cout << "\t8. Обработать заявку из очереди (FIFO)\n";
        cout << "\t9. Обработать заявку из очереди с приоритетом\n";
        cout << "\t10. Показать очередь заявок\n";
        cout << "\t11. Показать очередь с приоритетом\n";
        cout << "\t12. Отменить последнее действие\n";
        cout << "\t13. Показать историю\n";
        cout << "\t0. Выход\n\n";
        cout << string(50, '=') << "\n";

        while (true) {
            cout << "\nВаш выбор: ";
            cin >> choice;
            if (cin.good()) {
                cin.ignore(100, '\n');
                break;
            }
            cin.clear();
            cout << "Ошибка. Введите число\n";
            cin.ignore(100, '\n');
        }

        switch (choice) {
            case 1: {
                cout << "Тип (1-бюджет, 2-контракт, 3-целевой, 4-иностранный): ";
                int t = -1;
                while (true) {
                    cout << "\nВаш выбор: ";
                    cin >> t;
                    if (cin.good() && t >= 1 && t <= 4 ) {
                        cin.ignore(100, '\n');
                        break;
                    }
                    cin.clear();
                    cout << "Ошибка. Введите число\n";
                    cin.ignore(100, '\n');
                }
                auto s = StudentFactory::create(static_cast<StudentType>(t - 1));
                if (!s) { cout << "Неверный тип.\n"; break; }
                cin >> *s;
                manager.addStudent(std::move(s));
                break;
            }
            case 2: {
                string rb;
                cout << "Номер зачётки: ";
                getline(cin, rb);
                manager.removeStudent(rb);
                break;
            }
            case 3: {
                string rb;
                cout << "Номер зачётки: ";
                getline(cin, rb);
                manager.editStudent(rb);
                break;
            }
            case 4: {
                string q;
                cout << "ФИО / зачётка / группа: ";
                getline(cin, q);
                manager.findStudent(q);
                break;
            }
            case 5:
                manager.filterStudents();
                break;
            case 6:
                manager.printAll();
                break;
            case 7: {
                string rbn;
                cout << "Введите номер зачётки: ";
                getline(cin, rbn);
                manager.enqueueApplication(rbn);
                break;
            }
            case 8:
                manager.processApplication();
                break;
            case 9:
                manager.processPriorityApplication();
                break;
            case 10:
                manager.showQueue();
                break;
            case 11:
                manager.showPriorityQueue();
                break;
            case 12:
                manager.undoLastAction();
                break;
            case 13:
                manager.showHistory();
                break;
            case 0:
                manager.saveToFile("students2.txt");
                break;
            default:
                cout << "Ошибка. Повторите попытку\n";
                break;
        }
    }
}