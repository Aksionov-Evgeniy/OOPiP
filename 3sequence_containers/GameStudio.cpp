#pragma once
#include "GameStudio.h"
#include <fstream>
#include <iomanip>
#include <algorithm>
using namespace std;

GameStudio::GameStudio() {
    studio_name = "Studio";
    budget = 0.0;
    next_game_id = 1;
    next_dev_id = 1;
    next_platform_id = 1;
    for (int i = 0; i < 6; i++)
        platforms[i] = NULL;
}

GameStudio::GameStudio(string name, double b) {
    studio_name = name;
    budget = b;
    next_game_id = 1;
    next_dev_id = 1;
    next_platform_id = 1;
    for (int i = 0; i < 6; i++)
        platforms[i] = NULL;
}

GameStudio::~GameStudio() {
    for (unsigned int i = 0; i < games.size(); i++)
        delete games[i];
    list<Developer*>::iterator it;
    for (it = developers.begin(); it != developers.end(); ++it)
        delete *it;
    for (int i = 0; i < 6; i++)
        delete platforms[i];
}

int GameStudio::FindGameIndexById(int id) {
    for (unsigned int i = 0; i < games.size(); i++)
        if (games[i]->get_id() == id)
            return i;
    return -1;
}

int GameStudio::FindDeveloperIndexById(int id) {
    int index = 0;
    list<Developer*>::iterator it;
    for (it = developers.begin(); it != developers.end(); ++it) {
        if ((*it)->get_id() == id)
            return index;
        index++;
    }
    return -1;
}

int GameStudio::FindPlatformIndexById(int id) {
    for (int i = 0; i < 5; i++)
        if (platforms[i] != NULL && platforms[i]->get_id() == id)
            return i;
    return -1;
}

void GameStudio::ShowAllGames() {
    if (games.size() == 0) {
        cout << "Игр нет" << endl;
        return;
    }

    int choice = -1;
    cout << string(50, '=') << endl;
    cout << "По какому полю сортировать?" << endl;
    cout << "1. По ID" << endl;
    cout << "2. По названию" << endl;
    cout << "3. По жанру" << endl;
    cout << "4. По цене" << endl;
    cout << "5. По рейтингу" << endl;
    cout << "6. По дате выпуска" << endl;
    cout << "0. Отмена" << endl;
    cout << string(50, '=') << endl;

    while (true) {
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    if (choice == 0) return;

    vector<Game*> sorted_games = games;

    Game* temp;
    for (unsigned int i = 0; i < sorted_games.size() - 1; i++) {
        for (unsigned int j = 0; j < sorted_games.size() - i - 1; j++) {
            bool need_swap = false;
            if (choice == 1) need_swap = sorted_games[j]->get_id()     > sorted_games[j+1]->get_id();
            if (choice == 2) need_swap = sorted_games[j]->get_name()   > sorted_games[j+1]->get_name();
            if (choice == 3) need_swap = sorted_games[j]->get_genre()  > sorted_games[j+1]->get_genre();
            if (choice == 4) need_swap = sorted_games[j]->get_price()  > sorted_games[j+1]->get_price();
            if (choice == 5) need_swap = sorted_games[j]->get_rating() > sorted_games[j+1]->get_rating();
            if (choice == 6) need_swap = sorted_games[j]->get_date().get_year() > sorted_games[j+1]->get_date().get_year();
            if (need_swap) {
                temp = sorted_games[j];
                sorted_games[j] = sorted_games[j+1];
                sorted_games[j+1] = temp;
            }
        }
    }

    for (unsigned int i = 0; i < sorted_games.size(); i++)
        sorted_games[i]->ShowEntity();

    cout << "Всего игр: " << sorted_games.size() << endl;
}

void GameStudio::AddGame() {
    int d, m, y, type_choice;
    int id = next_game_id;
    string name, genre, publisher;
    double price, rating;

    cout << "Название: ";
    getline(cin, name);
    cout << "Жанр: ";
    getline(cin, genre);
    cout << "Цена: ";
    while (true) {
        cin >> price;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cout << "Рейтинг: ";
    while (true) {
        cin >> rating;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cout << "Дата (день месяц год): ";
    while (true) {
        cin >> d >> m >> y;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите три числа" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    cout << "Инди-игра? (1 - да, 0 - нет): ";
    while (true) {
        cin >> type_choice;
        if (cin.good() && (type_choice == 0 || type_choice == 1)) break;
        cin.clear();
        cout << "Ошибка. Введите 0 или 1" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    Date date(d, m, y);

    if (type_choice == 1) {
        cout << "Издатель: "; getline(cin, publisher);
        games.push_back(new IndieGame(id, name, genre, price, rating, date, publisher));
    } else {
        games.push_back(new Game(id, name, genre, price, rating, date));
    }

    next_game_id++;
}

void GameStudio::DeleteGame() {
    int id;
    cout << "Введите ID игры для удаления: ";
    while (true) {
        cin >> id;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    int index = FindGameIndexById(id);
    if (index == -1) {
        cout << "Игра не найдена" << endl;
        return;
    }

    delete games[index];
    games.erase(games.begin() + index);
    cout << "Игра удалена" << endl;
}

void GameStudio::RedactGame() {
    int id;
    cout << "Введите ID игры для редактирования: ";
    while (true) {
        cin >> id;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    int index = FindGameIndexById(id);
    if (index == -1) {
        cout << "Игра не найдена" << endl;
        return;
    }

    Game *g = games[index];
    string name, genre;
    double price, rating;
    int d, m, y;

    cout << "Новое название (" << g->get_name() << "): ";
    getline(cin, name);
    cout << "Новый жанр ("     << g->get_genre() << "): ";
    getline(cin, genre);
    cout << "Новая цена ("     << g->get_price() << "): ";
    while (true) {
        cin >> price;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cout << "Новый рейтинг ("  << g->get_rating() << "): ";
    while (true) {
        cin >> rating;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cout << "Новая дата (день месяц год): ";
    while (true) {
        cin >> d >> m >> y;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите три числа" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    g->set_name(name);
    g->set_genre(genre);
    g->set_price(price);
    g->set_rating(rating);
    Date nd(d, m, y);
    g->set_date(nd);

    IndieGame *ig = dynamic_cast<IndieGame*>(g);
    if (ig != NULL) {
        string publisher;
        cout << "Новый издатель (" << ig->get_publisher() << "): ";
        getline(cin, publisher);
        ig->set_publisher(publisher);
    }

    cout << "Игра изменена" << endl;
}

void GameStudio::FindGame() {
    int id;
    cout << "Введите ID игры для поиска: ";
    while (true) {
        cin >> id;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    int index = FindGameIndexById(id);
    if (index == -1) {
        cout << "Игра не найдена" << endl;
        return;
    }
    games[index]->ShowEntity();
}

void GameStudio::ShowAllDevelopers() {
    if (developers.size() == 0) {
        cout << "Разработчиков нет" << endl;
        return;
    }

    int choice = -1;
    cout << string(50, '=') << endl;
    cout << "По какому полю сортировать?" << endl;
    cout << "1. По ID" << endl;
    cout << "2. По имени" << endl;
    cout << "3. По стране" << endl;
    cout << "4. По году основания" << endl;
    cout << "0. Отмена" << endl;
    cout << string(50, '=') << endl;

    while (true) {
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    if (choice == 0) return;

    vector<Developer*> sorted_devs;
    list<Developer*>::iterator it;
    for (it = developers.begin(); it != developers.end(); ++it)
        sorted_devs.push_back(*it);

    Developer* temp;
    for (unsigned int i = 0; i < sorted_devs.size() - 1; i++) {
        for (unsigned int j = 0; j < sorted_devs.size() - i - 1; j++) {
            bool need_swap = false;
            if (choice == 1) need_swap = sorted_devs[j]->get_id()           > sorted_devs[j+1]->get_id();
            if (choice == 2) need_swap = sorted_devs[j]->get_name()         > sorted_devs[j+1]->get_name();
            if (choice == 3) need_swap = sorted_devs[j]->get_country()      > sorted_devs[j+1]->get_country();
            if (choice == 4) need_swap = sorted_devs[j]->get_founded_year() > sorted_devs[j+1]->get_founded_year();
            if (need_swap) {
                temp = sorted_devs[j];
                sorted_devs[j] = sorted_devs[j+1];
                sorted_devs[j+1] = temp;
            }
        }
    }

    for (unsigned int i = 0; i < sorted_devs.size(); i++)
        sorted_devs[i]->ShowEntity();

    cout << "Всего разработчиков: " << sorted_devs.size() << endl;
}

void GameStudio::AddDeveloper() {
    int year;
    int id = next_dev_id;
    string name, country;

    if (FindDeveloperIndexById(id) != -1) {
        cout << "Разработчик с таким ID уже существует" << endl;
        return;
    }

    cout << "Имя: ";
    getline(cin, name);
    cout << "Страна: ";
    getline(cin, country);
    cout << "Год основания: ";
    while (true) {
        cin >> year;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    developers.push_back(new Developer(id, name, country, year));
    next_dev_id++;
    cout << "Разработчик добавлен" << endl;
}

void GameStudio::DeleteDeveloper() {
    int id;
    cout << "Введите ID разработчика для удаления: ";
    while (true) {
        cin >> id;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    list<Developer*>::iterator it;
    for (it = developers.begin(); it != developers.end(); ++it) {
        if ((*it)->get_id() == id) {
            delete *it;
            developers.erase(it);
            cout << "Разработчик удалён" << endl;
            return;
        }
    }
    cout << "Разработчик не найден" << endl;
}

void GameStudio::RedactDeveloper() {
    int id;
    cout << "Введите ID разработчика для редактирования: ";
    while (true) {
        cin >> id;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    list<Developer*>::iterator it;
    for (it = developers.begin(); it != developers.end(); ++it) {
        if ((*it)->get_id() == id) {
            string name, country;
            int year;
            cout << "Новое имя (" << (*it)->get_name() << "): "; getline(cin, name);
            cout << "Новая страна (" << (*it)->get_country() << "): "; getline(cin, country);
            cout << "Новый год (" << (*it)->get_founded_year() << "): ";
            while (true) {
                cin >> year;
                if (cin.good()) break;
                cin.clear();
                cout << "Ошибка. Введите число" << endl;
                cin.ignore(100, '\n');
            }
            cin.ignore();
            (*it)->set_name(name);
            (*it)->set_country(country);
            (*it)->set_founded_year(year);
            cout << "Разработчик изменён" << endl;
            return;
        }
    }
    cout << "Разработчик не найден" << endl;
}

void GameStudio::FindDeveloper() {
    int id;
    cout << "Введите ID разработчика для поиска: ";
    while (true) {
        cin >> id;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    list<Developer*>::iterator it;
    for (it = developers.begin(); it != developers.end(); ++it) {
        if ((*it)->get_id() == id) {
            (*it)->ShowEntity();
            return;
        }
    }
    cout << "Разработчик не найден" << endl;
}

void GameStudio::ShowAllPlatforms() {
    bool has_any = false;
    for (int i = 0; i < 6; i++)
        if (platforms[i] != NULL)
            has_any = true;
    if (!has_any) {
        cout << "Платформ нет" << endl;
        return;
    }

    int choice = -1;
    cout << string(50, '=') << endl;
    cout << "По какому полю сортировать?" << endl;
    cout << "1. По ID" << endl;
    cout << "2. По названию" << endl;
    cout << "3. По типу" << endl;
    cout << "4. По вендору" << endl;
    cout << "0. Отмена" << endl;
    cout << string(50, '=') << endl;

    while (true) {
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    if (choice == 0) return;

    vector<Platform*> sorted_plats;
    for (int i = 0; i < 6; i++)
        if (platforms[i] != NULL) sorted_plats.push_back(platforms[i]);

    Platform* temp;
    for (unsigned int i = 0; i < sorted_plats.size() - 1; i++) {
        for (unsigned int j = 0; j < sorted_plats.size() - i - 1; j++) {
            bool need_swap = false;
            if (choice == 1) need_swap = sorted_plats[j]->get_id()     > sorted_plats[j+1]->get_id();
            if (choice == 2) need_swap = sorted_plats[j]->get_name()   > sorted_plats[j+1]->get_name();
            if (choice == 3) need_swap = sorted_plats[j]->get_type()   > sorted_plats[j+1]->get_type();
            if (choice == 4) need_swap = sorted_plats[j]->get_vendor() > sorted_plats[j+1]->get_vendor();
            if (need_swap) {
                temp = sorted_plats[j];
                sorted_plats[j] = sorted_plats[j+1];
                sorted_plats[j+1] = temp;
            }
        }
    }

    for (unsigned int i = 0; i < sorted_plats.size(); i++)
        sorted_plats[i]->ShowEntity();

    cout << "Всего платформ: " << sorted_plats.size() << endl;
}

void GameStudio::AddPlatform() {
    int free_index = -1;
    for (int i = 0; i < 6; i++)
        if (platforms[i] == NULL) { 
            free_index = i;
            break;
        }

    if (free_index == -1) {
        cout << "Нет свободного места для платформы (массив заполнен)" << endl;
        return;
    }

    int id = next_platform_id;
    string name, type, vendor;

    if (FindPlatformIndexById(id) != -1) {
        cout << "Платформа с таким ID уже существует" << endl;
        return;
    }

    cout << "Название: ";
    getline(cin, name);
    cout << "Тип: ";
    getline(cin, type);
    cout << "Вендор: ";
    getline(cin, vendor);

    platforms[free_index] = new Platform(id, name, type, vendor);
    next_platform_id++;
    cout << "Платформа добавлена" << endl;
}

void GameStudio::DeletePlatform() {
    int id;
    cout << "Введите ID платформы для удаления: ";
    while (true) {
        cin >> id;
        if (cin.good()) break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(100, '\n');
    }
    cin.ignore();

    int index = FindPlatformIndexById(id);
    if (index == -1) {
        cout << "Платформа не найдена" << endl;
        return;
    }
    delete platforms[index];
    platforms[index] = NULL;
    cout << "Платформа удалена" << endl;
}

void GameStudio::ShowStatistics() {
    if (games.size() == 0) {
        cout << "Игр нет" << endl;
        return;
    }
    double sum_rating = 0.0, sum_price = 0.0;
    for (unsigned int i = 0; i < games.size(); i++) {
        sum_rating += games[i]->get_rating();
        sum_price  += games[i]->get_price();
    }
    int plat_count = 0;
    for (int i = 0; i < 6; i++)
        if (platforms[i] != NULL)
            plat_count++;

    cout << string(98, '-') << endl;
    fmt::print("|{sn:^20}|{b:^10}|{g:^5}|{avgr:^15}|{avgp:^15}|{d:^15}|{p:^10}|\n", "sn"_a = "Название студии", "b"_a = "Бюджет", "g"_a = "Игр", "avgr"_a = "Ср. оценка", "avgp"_a = "Ср. цена", "d"_a = "Разработчиков", "p"_a = "Платформ");
    cout << string(98, '-') << endl;
    fmt::print("|{:^20}|{:^10}|{:^5}|{:^15}|{:^15}|{:^15}|{:^10}|\n", studio_name, budget, games.size(), round(sum_rating / games.size()), round(sum_price / games.size()), developers.size(), plat_count);
    cout << string(98, '_') << endl;
}

static void write_string(ofstream &ofs, const string &s) {
    size_t len = s.size();
    ofs.write((char*)&len, sizeof(len));
    if (len > 0) ofs.write(s.c_str(), len);
}

static bool read_string(ifstream &ifs, string &out) {
    size_t len = 0;
    ifs.read((char*)&len, sizeof(len));
    if (!ifs.good()) return false;
    out.clear();
    if (len == 0) return true;
    char *buf = new char[len + 1];
    ifs.read(buf, len);
    if (!ifs.good()) { delete[] buf; return false; }
    buf[len] = '\0';
    out = string(buf);
    delete[] buf;
    return true;
}

bool GameStudio::SaveToFile(string filename) {
    ofstream ofs(filename.c_str(), ios::binary);
    if (!ofs) return false;

    write_string(ofs, studio_name);
    ofs.write((char*)&budget, sizeof(budget));

    size_t gcount = games.size();
    ofs.write((char*)&gcount, sizeof(gcount));
    for (unsigned int i = 0; i < games.size(); i++) {
        Game *g = games[i];

        int is_indie = 0;
        IndieGame *ig = dynamic_cast<IndieGame*>(g);
        if (ig != NULL) is_indie = 1;
        ofs.write((char*)&is_indie, sizeof(is_indie));

        int gid = g->get_id();
        ofs.write((char*)&gid, sizeof(gid));
        write_string(ofs, g->get_name());
        write_string(ofs, g->get_genre());

        double price_t  = g->get_price();
        double rating_t = g->get_rating();
        ofs.write((char*)&price_t,  sizeof(price_t));
        ofs.write((char*)&rating_t, sizeof(rating_t));

        Date d = g->get_date();
        int day   = d.get_day();
        int month = d.get_month();
        int year  = d.get_year();
        ofs.write((char*)&day,   sizeof(day));
        ofs.write((char*)&month, sizeof(month));
        ofs.write((char*)&year,  sizeof(year));

        if (is_indie == 1) {
            write_string(ofs, ig->get_publisher());
        }
    }

    size_t dcount = developers.size();
    ofs.write((char*)&dcount, sizeof(dcount));
    list<Developer*>::iterator dit;
    for (dit = developers.begin(); dit != developers.end(); ++dit) {
        Developer *d = *dit;
        int did = d->get_id();
        ofs.write((char*)&did, sizeof(did));
        write_string(ofs, d->get_name());
        write_string(ofs, d->get_country());
        int year = d->get_founded_year();
        ofs.write((char*)&year, sizeof(year));
    }

    for (int i = 0; i < 6; i++) {
        int is_null = (platforms[i] == NULL) ? 1 : 0;
        ofs.write((char*)&is_null, sizeof(is_null));
        if (is_null == 0) {
            Platform *p = platforms[i];
            int pid = p->get_id();
            ofs.write((char*)&pid, sizeof(pid));
            write_string(ofs, p->get_name());
            write_string(ofs, p->get_type());
            write_string(ofs, p->get_vendor());
        }
    }

    ofs.close();
    return true;
}

bool GameStudio::LoadFromFile(string filename) {
    ifstream ifs(filename.c_str(), ios::binary);
    if (!ifs) return false;

    for (unsigned int i = 0; i < games.size(); i++) delete games[i];
    games.clear();
    list<Developer*>::iterator dit;
    for (dit = developers.begin(); dit != developers.end(); ++dit) delete *dit;
    developers.clear();
    for (int i = 0; i < 5; i++) {
        if (platforms[i] != NULL) { delete platforms[i]; platforms[i] = NULL; }
    }

    next_game_id     = 1;
    next_dev_id      = 1;
    next_platform_id = 1;

    if (!read_string(ifs, studio_name)) return false;
    ifs.read((char*)&budget, sizeof(budget));
    if (!ifs.good()) return false;

    size_t gcount = 0;
    ifs.read((char*)&gcount, sizeof(gcount));
    if (!ifs.good()) return false;
    for (size_t i = 0; i < gcount; i++) {
        int is_indie = 0;
        ifs.read((char*)&is_indie, sizeof(is_indie));
        if (!ifs.good()) return false;

        int id = 0;
        ifs.read((char*)&id, sizeof(id));
        if (!ifs.good()) return false;

        string name, genre;
        if (!read_string(ifs, name))  return false;
        if (!read_string(ifs, genre)) return false;

        double price = 0.0, rating = 0.0;
        ifs.read((char*)&price,  sizeof(price));
        ifs.read((char*)&rating, sizeof(rating));
        if (!ifs.good()) return false;

        int day = 1, month = 1, year = 2000;
        ifs.read((char*)&day,   sizeof(day));
        ifs.read((char*)&month, sizeof(month));
        ifs.read((char*)&year,  sizeof(year));
        if (!ifs.good()) return false;
        Date d(day, month, year);

        if (is_indie == 1) {
            string publisher;
            if (!read_string(ifs, publisher)) return false;
            games.push_back(new IndieGame(id, name, genre, price, rating, d, publisher));
        } else {
            games.push_back(new Game(id, name, genre, price, rating, d));
        }
        if (id >= next_game_id) next_game_id = id + 1;
    }

    size_t dcount = 0;
    ifs.read((char*)&dcount, sizeof(dcount));
    if (!ifs.good()) return false;
    for (size_t i = 0; i < dcount; i++) {
        int id = 0;
        ifs.read((char*)&id, sizeof(id));
        if (!ifs.good()) return false;

        string name, country;
        if (!read_string(ifs, name))    return false;
        if (!read_string(ifs, country)) return false;

        int year = 2000;
        ifs.read((char*)&year, sizeof(year));
        if (!ifs.good()) return false;

        developers.push_back(new Developer(id, name, country, year));
        if (id >= next_dev_id) next_dev_id = id + 1;
    }

    for (int i = 0; i < 6; i++) {
        int is_null = 1;
        ifs.read((char*)&is_null, sizeof(is_null));
        if (!ifs.good()) return false;
        if (is_null == 1) continue;

        int id = 0;
        ifs.read((char*)&id, sizeof(id));
        if (!ifs.good()) return false;

        string name, type, vendor;
        if (!read_string(ifs, name))   return false;
        if (!read_string(ifs, type))   return false;
        if (!read_string(ifs, vendor)) return false;

        platforms[i] = new Platform(id, name, type, vendor);
        next_platform_id++;
    }

    ifs.close();
    return true;
}