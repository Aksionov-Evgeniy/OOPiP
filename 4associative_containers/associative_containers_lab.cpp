#include "GameStudio.cpp"


void lab4() {
    GameStudio2 studio("Dream Games", 1000000);
    int choice = -1;
    while (choice != 0) {
        cout << "\n" << string(50, '=') << endl;
        cout << "1. Работа с играми" << endl;
        cout << "2. Работа с разработчиками" << endl;
        cout << "3. Работа с платформами" << endl;
        cout << "4. Ассоциативные контейнеры" << endl;
        cout << "5. Статистика" << endl;
        cout << "6. Сохранить в файл" << endl;
        cout << "7. Загрузить из файла" << endl;
        cout << "0. Выход" << endl;
        cout << string(50, '=') << endl;

        choice = readInt2("Ваш выбор: ");

        switch (choice) {
            case 1:
                menuGames2(studio);
                break;
            case 2:
                menuDevelopers2(studio);
                break;
            case 3:
                menuPlatforms2(studio);
                break;
            case 4:
                menuAssociative2(studio);
                break;
            case 5:
                studio.ShowStatistics();
                break;
            case 6:
                if (studio.SaveToFile("studio2.bin"))
                    cout << "Сохранено" << endl;
                else
                    cout << "Ошибка" << endl;
                break;
            case 7:
                if (studio.LoadFromFile("studio2.bin"))
                    cout << "Загружено" << endl;
                else
                    cout << "Ошибка" << endl;
                break;
            case 0: break;
            default:
                cout << "Ошибка" << endl;
                break;
        }
    }
}