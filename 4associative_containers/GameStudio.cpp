#pragma once
#include "GameStudio.h"
#include <fstream>
#include <iomanip>
#include <algorithm>
using namespace std;

GameStudio2::GameStudio2() {
    studio_name = "Studio";
    budget = 0.0;
    next_game_id = 1;
    next_dev_id = 1;
    next_platform_id = 1;
    for (int i = 0; i < 6; i++)
        platforms[i] = NULL;
}

GameStudio2::GameStudio2(string name, double b) {
    studio_name = name;
    budget = b;
    next_game_id = 1;
    next_dev_id = 1;
    next_platform_id = 1;
    for (int i = 0; i < 6; i++)
        platforms[i] = NULL;
}

GameStudio2::~GameStudio2() {
    for (unsigned int i = 0; i < games.size(); i++)
        delete games[i];
    list<Developer*>::iterator it;
    for (it = developers.begin(); it != developers.end(); ++it)
        delete *it;
    for (int i = 0; i < 6; i++)
        delete platforms[i];
}

int GameStudio2::FindGameIndexById(int id) {
    for (unsigned int i = 0; i < games.size(); i++)
        if (games[i]->get_id() == id)
            return i;
    return -1;
}

int GameStudio2::FindDeveloperIndexById(int id) {
    int index = 0;
    list<Developer*>::iterator it;
    for (it = developers.begin(); it != developers.end(); ++it) {
        if ((*it)->get_id() == id)
            return index;
        index++;
    }
    return -1;
}

int GameStudio2::FindPlatformIndexById(int id) {
    for (int i = 0; i < 5; i++)
        if (platforms[i] != NULL && platforms[i]->get_id() == id)
            return i;
    return -1;
}

void GameStudio2::indexGame(Game* g) {
    by_genre[g->get_genre()].push_back(g);

    unique_genres.insert(g->get_genre());
    
    by_year.insert(make_pair(g->get_date().get_year(), g));
    
    ratings.insert(g->get_rating());
    
    games_by_id[g->get_id()] = g;
    
    IndieGame* ig = dynamic_cast<IndieGame*>(g);
    if (ig != NULL) {
        by_publisher.insert(make_pair(ig->get_publisher(), g));
    
    }
    type_counts.insert(g->GetType());
}

void GameStudio2::unindexGame(Game* g) {
    map<string, vector<Game*> >::iterator git = by_genre.find(g->get_genre());
    if (git != by_genre.end()) {
        vector<Game*>& v = git->second;
        for (unsigned int i = 0; i < v.size(); i++) {
            if (v[i] == g) { v.erase(v.begin() + i); break; }
        }
        if (v.empty()) by_genre.erase(git);
    }

    pair<multimap<int, Game*>::iterator, multimap<int, Game*>::iterator> range =
        by_year.equal_range(g->get_date().get_year());
    multimap<int, Game*>::iterator it = range.first;
    while (it != range.second) {
        if (it->second == g) {
            by_year.erase(it);
            break;
        }
        ++it;
    }

    multiset<double>::iterator rit = ratings.find(g->get_rating());
    if (rit != ratings.end())
        ratings.erase(rit);

    games_by_id.erase(g->get_id());

    IndieGame* ig = dynamic_cast<IndieGame*>(g);
    if (ig != NULL) {
        pair<unordered_multimap<string, Game*>::iterator,
             unordered_multimap<string, Game*>::iterator> pr =
            by_publisher.equal_range(ig->get_publisher());
        unordered_multimap<string, Game*>::iterator pit = pr.first;
        while (pit != pr.second) {
            if (pit->second == g) {
                by_publisher.erase(pit);
                break; }
            ++pit;
        }
    }

    unordered_multiset<string>::iterator tit = type_counts.find(g->GetType());
    if (tit != type_counts.end())
        type_counts.erase(tit);

    if (by_genre.find(g->get_genre()) == by_genre.end()) {
        unique_genres.erase(g->get_genre());
    }
}

void GameStudio2::ShowByGenre() {
    cout << "Жанры в каталоге:" << endl;
    for (set<string>::iterator it = unique_genres.begin();
         it != unique_genres.end(); ++it)
        cout << " - " << *it << endl;

    string genre;
    cout << "Введите жанр: ";
    getline(cin, genre);

    map<string, vector<Game*> >::iterator git = by_genre.find(genre);
    if (git == by_genre.end()) {
        cout << "Игр этого жанра нет" << endl;
        return;
    }
    for (unsigned int i = 0; i < git->second.size(); i++)
        git->second[i]->ShowEntity();
}

void GameStudio2::ShowAllGenres() {
    cout << "Уникальные жанры (" << unique_genres.size() << "):" << endl;
    for (set<string>::iterator it = unique_genres.begin();
         it != unique_genres.end(); ++it)
        cout << " - " << *it << endl;
}

void GameStudio2::ShowByYear() {
    int year;
    cout << "Введите год: ";
    cin >> year;
    cin.ignore(100, '\n');

    pair<multimap<int, Game*>::iterator, multimap<int, Game*>::iterator> range =
        by_year.equal_range(year);
    int count = 0;
    for (multimap<int, Game*>::iterator it = range.first;
         it != range.second; ++it) {
        it->second->ShowEntity();
        count++;
    }
    if (count == 0) cout << "Игр за этот год нет" << endl;
    else cout << "Всего игр: " << count << endl;
}

void GameStudio2::ShowRatingStats() {
    if (ratings.empty()) {
        cout << "Игр нет" << endl;
        return;
    }
    double sum = 0.0;
    for (multiset<double>::iterator it = ratings.begin();
         it != ratings.end(); ++it)
        sum += *it;
    double avg = sum / ratings.size();

    double median = 0.0;
    unsigned int n = ratings.size();
    multiset<double>::iterator it = ratings.begin();
    for (unsigned int i = 0; i < n / 2; i++) ++it;
    if (n % 2 == 1) {
        median = *it;
    } else {
        double a = *it;
        ++it;
        median = (a + *it) / 2.0;
    }

    cout << "Количество игр:  " << n << endl;
    cout << "Средний рейтинг: " << avg << endl;
    cout << "Медианный рейтинг: " << median << endl;

    cout << "Распределение рейтингов:" << endl;
    set<double> keys;
    for (multiset<double>::iterator r = ratings.begin();
         r != ratings.end(); ++r)
        keys.insert(*r);
    for (set<double>::iterator k = keys.begin(); k != keys.end(); ++k)
        cout << "  " << *k << " : " << ratings.count(*k) << " игр(ы)" << endl;
}

void GameStudio2::FindGameFast() {
    int id;
    cout << "Введите ID: ";
    cin >> id;
    cin.ignore(100, '\n');

    unordered_map<int, Game*>::iterator it = games_by_id.find(id);
    if (it == games_by_id.end()) {
        cout << "Не найдено" << endl;
        return;
    }
    it->second->ShowEntity();
}

void GameStudio2::ShowPlatformNames() {
    cout << "Имена платформ (" << platform_names.size() << "):" << endl;
    for (unordered_set<string>::iterator it = platform_names.begin();
         it != platform_names.end(); ++it)
        cout << " - " << *it << endl;
}

void GameStudio2::ShowByPublisher() {
    string pub;
    cout << "Введите издателя: ";
    getline(cin, pub);

    pair<unordered_multimap<string, Game*>::iterator,
         unordered_multimap<string, Game*>::iterator> range =
        by_publisher.equal_range(pub);

    int count = 0;
    for (unordered_multimap<string, Game*>::iterator it = range.first;
         it != range.second; ++it) {
        it->second->ShowEntity();
        count++;
    }
    if (count == 0) cout << "Игр этого издателя нет" << endl;
    else cout << "Всего игр: " << count << endl;
}

void GameStudio2::ShowTypeCounts() {
    cout << "Количество игр по типам:" << endl;
    set<string> keys;
    for (unordered_multiset<string>::iterator it = type_counts.begin();
         it != type_counts.end(); ++it)
        keys.insert(*it);

    for (set<string>::iterator k = keys.begin(); k != keys.end(); ++k)
        cout << "  " << *k << " : " << type_counts.count(*k) << endl;
}

void GameStudio2::ShowAllGames() {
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

void GameStudio2::AddGame() {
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

    Game *g = NULL;   
    if (type_choice == 1) {
        cout << "Издатель: "; getline(cin, publisher);
        g = new IndieGame(id, name, genre, price, rating, date, publisher);
    } else {
        g = new Game(id, name, genre, price, rating, date);
    }

    games.push_back(g);
    indexGame(g);
    next_game_id++;
}

void GameStudio2::DeleteGame() {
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

    unordered_map<int, Game*>::iterator found = games_by_id.find(id);
    if (found == games_by_id.end()) {
        cout << "Игра не найдена" << endl;
        return;
    }
    Game *g = found->second;

    unindexGame(g);                 // <-- ЛР №4
    for (unsigned int i = 0; i < games.size(); i++) {
        if (games[i] == g) {
            delete games[i];
            games.erase(games.begin() + i);
            break;
        }
    }
    cout << "Игра удалена" << endl;
}

void GameStudio2::RedactGame() {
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
    unindexGame(g);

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

    indexGame(g);
    cout << "Игра изменена" << endl;
}

void GameStudio2::FindGame() {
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

    unordered_map<int, Game*>::iterator it = games_by_id.find(id);
    if (it == games_by_id.end()) {
        cout << "Игра не найдена" << endl;
        return;
    }
    it->second->ShowEntity();
}

void GameStudio2::ShowAllDevelopers() {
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

void GameStudio2::AddDeveloper() {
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

void GameStudio2::DeleteDeveloper() {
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

void GameStudio2::RedactDeveloper() {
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

void GameStudio2::FindDeveloper() {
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

void GameStudio2::ShowAllPlatforms() {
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

void GameStudio2::AddPlatform() {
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

    cout << "Название: ";
    getline(cin, name);
    if (platform_names.count(name) > 0) {
        cout << "Платформа с таким именем уже существует" << endl;
        return;
    }
    cout << "Тип: ";
    getline(cin, type);
    cout << "Вендор: ";
    getline(cin, vendor);

    platforms[free_index] = new Platform(id, name, type, vendor);
    platform_names.insert(name);
    next_platform_id++;
    cout << "Платформа добавлена" << endl;
}

void GameStudio2::DeletePlatform() {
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

    platform_names.erase(platforms[index]->get_name());
    delete platforms[index];
    platforms[index] = NULL;
    cout << "Платформа удалена" << endl;
}

void GameStudio2::ShowStatistics() {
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

static void write_string2(ofstream &ofs, const string &s) {
    size_t len = s.size();
    ofs.write((char*)&len, sizeof(len));
    if (len > 0) ofs.write(s.c_str(), len);
}

static bool read_string2(ifstream &ifs, string &out) {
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

bool GameStudio2::SaveToFile(string filename) {
    ofstream ofs(filename.c_str(), ios::binary);
    if (!ofs) return false;

    write_string2(ofs, studio_name);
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
        write_string2(ofs, g->get_name());
        write_string2(ofs, g->get_genre());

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
            write_string2(ofs, ig->get_publisher());
        }
    }

    size_t dcount = developers.size();
    ofs.write((char*)&dcount, sizeof(dcount));
    list<Developer*>::iterator dit;
    for (dit = developers.begin(); dit != developers.end(); ++dit) {
        Developer *d = *dit;
        int did = d->get_id();
        ofs.write((char*)&did, sizeof(did));
        write_string2(ofs, d->get_name());
        write_string2(ofs, d->get_country());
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
            write_string2(ofs, p->get_name());
            write_string2(ofs, p->get_type());
            write_string2(ofs, p->get_vendor());
        }
    }

    ofs.close();
    return true;
}

bool GameStudio2::LoadFromFile(string filename) {
    ifstream ifs(filename.c_str(), ios::binary);
    if (!ifs) return false;

    for (unsigned int i = 0; i < games.size(); i++) delete games[i];
    games.clear();
    list<Developer*>::iterator dit;
    for (dit = developers.begin(); dit != developers.end(); ++dit) delete *dit;
    developers.clear();
    for (int i = 0; i < 6; i++) {
        if (platforms[i] != NULL) { delete platforms[i]; platforms[i] = NULL; }
    }

    by_genre.clear();
    unique_genres.clear();
    by_year.clear();
    ratings.clear();
    games_by_id.clear();
    platform_names.clear();
    by_publisher.clear();
    type_counts.clear();

    next_game_id     = 1;
    next_dev_id      = 1;
    next_platform_id = 1;

    if (!read_string2(ifs, studio_name)) return false;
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
        if (!read_string2(ifs, name))  return false;
        if (!read_string2(ifs, genre)) return false;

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

        Game *g = NULL;
        if (is_indie == 1) {
            string publisher;
            if (!read_string2(ifs, publisher)) return false;
            g = new IndieGame(id, name, genre, price, rating, d, publisher);
        } else {
            g = new Game(id, name, genre, price, rating, d);
        }
        games.push_back(g);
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
        if (!read_string2(ifs, name))    return false;
        if (!read_string2(ifs, country)) return false;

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
        if (!read_string2(ifs, name))   return false;
        if (!read_string2(ifs, type))   return false;
        if (!read_string2(ifs, vendor)) return false;

        platforms[i] = new Platform(id, name, type, vendor);
        if (id >= next_platform_id) next_platform_id = id + 1;
    }

    for (unsigned int i = 0; i < games.size(); i++) {
        indexGame(games[i]);
    }
    for (int i = 0; i < 6; i++) {
        if (platforms[i] != NULL) {
            platform_names.insert(platforms[i]->get_name());
        }
    }

    ifs.close();
    return true;
}

int readInt2(string prompt) {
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

void menuGames2(GameStudio2 &studio) {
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

        choice = readInt2("Ваш выбор: ");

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

void menuDevelopers2(GameStudio2 &studio) {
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

        choice = readInt2("Ваш выбор: ");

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

void menuPlatforms2(GameStudio2 &studio) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n" << string(50, '=') << endl;
        cout << "1. Показать платформы (с выбором поля сортировки)" << endl;
        cout << "2. Добавить платформу" << endl;
        cout << "3. Удалить платформу" << endl;
        cout << "0. Назад" << endl;
        cout << string(50, '=') << endl;

        choice = readInt2("Ваш выбор: ");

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

void menuAssociative2(GameStudio2 &studio) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n" << string(50, '=') << endl;
        cout << "1. Показать все жанры (set)" << endl;
        cout << "2. Игры по жанру (map)" << endl;
        cout << "3. Игры по году (multimap)" << endl;
        cout << "4. Статистика рейтингов (multiset)" << endl;
        cout << "5. Быстрый поиск по ID (unordered_map)" << endl;
        cout << "6. Имена платформ (unordered_set)" << endl;
        cout << "7. Игры по издателю (unordered_multimap)" << endl;
        cout << "8. Количество по типам (unordered_multiset)" << endl;
        cout << "0. Назад" << endl;
        cout << string(50, '=') << endl;

        choice = readInt2("Ваш выбор: ");

        switch (choice) {
            case 1:
                studio.ShowAllGenres();
                break;
            case 2:
                studio.ShowByGenre();
                break;
            case 3:
                studio.ShowByYear();
                break;
            case 4:
                studio.ShowRatingStats();
                break;
            case 5:
                studio.FindGameFast();
                break;
            case 6:
                studio.ShowPlatformNames();
                break;
            case 7:
                studio.ShowByPublisher();
                break;
            case 8:
                studio.ShowTypeCounts();
                break;
            case 0:
                break;
            default:
                cout << "Ошибка. Повторите попытку" << endl;
                break;
        }
    }
}