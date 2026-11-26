#include <iostream>
#include "StudentManager.cpp"

void lab5() {

    int choice = -1;
    StudentManager manager;

    manager.loadFromFile("students.txt");

    while(choice != 0) {
        cout << "\n" << string(50, '=') << endl;
        cout << "\n\t1. Добавить студента" << endl;
        cout << "\t2. Удалить студента" << endl;
        cout << "\t3. Редактировать студента" << endl;
        cout << "\t4. Найти студента" << endl;
        cout << "\t5. Фильтр студентов" << endl;
        cout << "\t6. Показать всех" << endl;
        cout << "\t7. Добавить заявку в очередь" << endl;
        cout << "\t8. Обработать заявку из очереди" << endl;
        cout << "\t9. Обработать заявку из очереди с приоритетом" << endl;
        cout << "\t10. Показать очередь заявок" << endl;
        cout << "\t11. Показать очередь с приоритетом" << endl;
        cout << "\t12. Отменить последнее действие" << endl;
        cout << "\t13. Показать историю" << endl;
        cout << "\t0. Выход\n" << endl;
        cout << string(50, '=') << endl;

        while(true) {
            cout << "\nВаш выбор: ";
            cin >> choice;
            if(cin.good()) {
                cin.ignore(100, '\n');
                break;
            }
            cin.clear();
            cout << "Ошибка. Введите число" << endl;
            cin.ignore(100, '\n');
        }

        switch (choice) {
            case 1: {
                Student s;
                cin >> s;
                manager.addStudent(s);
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
            case 5: {
                manager.filterStudents();
                break;
            }
            case 6: {
                manager.printAll();
                break;
            }
            case 7: {
                Student s;
                string rbn;
                cout << "Введите номер зачётки: ";
                getline(cin, rbn);
                s.setRecordBookNumber(rbn);
                manager.enqueueApplication(s);
                break;
            }
            case 8: {
                manager.processApplication();
                break;
            }
            case 9: {
                manager.processPriorityApplication();
                break;
            }
            case 10: {
                manager.showQueue();
                break;
            }
            case 11: {
                manager.showPriorityQueue();
                break;
            }
            case 12: {
                manager.undoLastAction();
                break;
            }
            case 13: {
                manager.showHistory();
                break;
            }
            case 0: {
                manager.saveToFile("students.txt");
                break;
            }
            default: {
                cout << "Ошибка. Повторите попытку\n";
                break;
            }
        }
    }
}