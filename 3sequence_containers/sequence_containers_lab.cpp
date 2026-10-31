
#include "GameStudio.cpp"
using namespace std;

int readInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.good()) {
            cin.ignore(100, '\n');
            return value;
        }
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
}

void menuGames(GameStudio &studio) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n" << string(50, '=') << endl;
        cout << "1. Показать игры (с выбором поля сортировки)" << endl;
        cout << "2. Добавить игру" << endl;
        cout << "3. Удалить игру" << endl;
        cout << "4. Редактировать игру" << endl;
        cout << "5. Найти игру по ID" << endl;
        cout << "0. Назад" << endl;
        cout << string(50, '=') << endl;

        choice = readInt("Ваш выбор: ");

        switch (choice) {
            case 1:
                studio.ShowAllGames();
                break;
            case 2:
                studio.AddGame();
                break;
            case 3:
                studio.DeleteGame();
                break;
            case 4:
                studio.RedactGame();
                break;
            case 5:
                studio.FindGame();
                break;
            case 0:
                break;
            default:
                cout << "Ошибка. Повторите попытку" << endl;
                break;
        }
    }
}

void menuDevelopers(GameStudio &studio) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n" << string(50, '=') << endl;
        cout << "1. Показать разработчиков (с выбором поля сортировки)" << endl;
        cout << "2. Добавить разработчика" << endl;
        cout << "3. Удалить разработчика" << endl;
        cout << "4. Редактировать разработчика" << endl;
        cout << "5. Найти разработчика по ID" << endl;
        cout << "0. Назад" << endl;
        cout << string(50, '=') << endl;

        choice = readInt("Ваш выбор: ");

        switch (choice) {
            case 1:
                studio.ShowAllDevelopers();
                break;
            case 2:
                studio.AddDeveloper();
                break;
            case 3:
                studio.DeleteDeveloper();
                break;
            case 4:
                studio.RedactDeveloper();
                break;
            case 5:
                studio.FindDeveloper();
                break;
            case 0:
                break;
            default:
                cout << "Ошибка. Повторите попытку" << endl;
                break;
        }
    }
}

void menuPlatforms(GameStudio &studio) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n" << string(50, '=') << endl;
        cout << "1. Показать платформы (с выбором поля сортировки)" << endl;
        cout << "2. Добавить платформу" << endl;
        cout << "3. Удалить платформу" << endl;
        cout << "0. Назад" << endl;
        cout << string(50, '=') << endl;

        choice = readInt("Ваш выбор: ");

        switch (choice) {
            case 1:
                studio.ShowAllPlatforms();
                break;
            case 2:
                studio.AddPlatform();
                break;
            case 3:
                studio.DeletePlatform();
                break;
            case 0:
                break;
            default:
                cout << "Ошибка. Повторите попытку" << endl;
                break;
        }
    }
}

void lab3() {

    GameStudio studio("Dream Games", 1000000);

    int choice = -1;

    while (choice != 0) {
        cout << "\n" << string(50, '=') << endl;
        cout << "1. Работа с играми" << endl;
        cout << "2. Работа с разработчиками" << endl;
        cout << "3. Работа с платформами" << endl;
        cout << "4. Статистика" << endl;
        cout << "5. Сохранить в файл" << endl;
        cout << "6. Загрузить из файла" << endl;
        cout << "0. Выход" << endl;
        cout << string(50, '=') << endl;

        choice = readInt("Ваш выбор: ");

        switch (choice) {
            case 1:
                menuGames(studio);
                break;
            case 2:
                menuDevelopers(studio);
                break;
            case 3:
                menuPlatforms(studio);
                break;
            case 4:
                studio.ShowStatistics();
                break;
            case 5: {
                if (studio.SaveToFile("studio.bin"))
                    cout << "Сохранено в studio.bin" << endl;
                else
                    cout << "Ошибка сохранения" << endl;
                break;
            }
            case 6: {
                if (studio.LoadFromFile("studio.bin"))
                    cout << "Загружено из studio.bin" << endl;
                else
                    cout << "Ошибка загрузки" << endl;
                break;
            }
            case 0:
                break;
            default:
                cout << "Ошибка. Повторите попытку" << endl;
                break;
        }
    }
}