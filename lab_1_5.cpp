#include "1iostream_lab/iostream_lab.cpp"
#include "2fstream_lab/fstream_lab.cpp"
#include "3sequence_containers/sequence_containers_lab.cpp"
#include "4associative_containers/associative_containers_lab.cpp"
#include "5container_adapters/conteiner_adapters_lab.cpp"
#include "6patterns/patterns_lab.cpp"
#include "../../Dop_files/Proverki/check.cpp"
using namespace std;


int main() {

    int choice = -1;

    do
    {
        cout << "\n1. Лабораторная работа №1 (Потоки ввода/вывода данных)" << endl;
        cout << "2. Лабораторная работа №2 (Файловые потоки ввода/вывода данных)" << endl;
        cout << "3. Лабораторная работа №3 (Последовательные контейнеры STL)" << endl;
        cout << "4. Лабораторная работа №4 (Ассоциативные контейнеры STL)" << endl;
        cout << "5. Лабораторная работа №5 (Контейнеры-адаптеры)" << endl;
        cout << "6. Лабораторная работа №6 (Паттерны проектирования)" << endl;
        cout << "0. Выход\n" << endl;

        cout << "Ваш выбор: ";
        choice = CheckInt(choice);
        cin.ignore();
        cout << endl;

        switch (choice) {
            case 1:
                lab1();
                break;
            case 2:
                lab2();
                break;
            case 3:
                lab3();
                break;
            case 4:
                lab4();
                break;
            case 5:
                lab5();
                break;
            case 6:
                lab6();
                break;
            case 0:
                break;
            default:
                cout << "Повторите попытку" << endl;
                break;
        }

    } while (choice != 0);
}