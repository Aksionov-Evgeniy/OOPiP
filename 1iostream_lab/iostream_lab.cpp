#include "iostream_lab.h"

void lab1() {

    SmartHome smart_home;
    int choice = -1;

    do {
        cout << string(50, '=') << endl;
        cout << "\n1. Показать комнаты" << endl;
        cout << "2. Добавить комнату" << endl;
        cout << "3. Удалить комнату" << endl;
        cout << "4. Работа с комнатами" << endl;
        cout << "0. Выход\n" << endl;
        cout << string(50, '=') << endl;

        while(true) {
            cout << "Ваш выбор: ";
            cin >> choice;
            if(cin.eof()) {
                cin.clear();
                return;
            }
            if(!cin.fail())
                break;
            cin.clear();
            cout << "Ошибка введите число" << endl;
            cin.ignore(10, '\n');
        }
        cin.ignore();

        switch(choice) {
            case 1:
                if(smart_home.get_room_counter() <= 0) {
                    cout << "Нет комнат" << endl;
                    break;
                }
                smart_home.ShowRooms();
                break;
            case 2:
                smart_home.AddRoom();
                break;
            case 3:
                if(smart_home.get_room_counter() <= 0) {
                    cout << "Нет комнат" << endl;
                    break;
                }
                smart_home.DeleteRoom();
                break;
            case 4:
                if(smart_home.get_room_counter() <= 0) {
                    cout << "Нет комнат" << endl;
                    break;
                }
                smart_home.WorkWithRoom();
                break;
            case 0:
                break;
            default:
                cout << "Ошибка. Повторите попытку" << endl;
                break;
        }
    } while (choice != 0);
}