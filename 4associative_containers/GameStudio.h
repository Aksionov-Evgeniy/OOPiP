#pragma once
#include <vector>
#include <list>
#include <array>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include "../3sequence_containers/Game.h"
#include "../3sequence_containers/IndieGame.h"
#include "../3sequence_containers/Developer.h"
#include "../3sequence_containers/Platform.h"

class GameStudio2 {
    private:
        vector<Game*> games;
        list<Developer*> developers;
        array<Platform*, 6> platforms;
        string studio_name;
        double budget;
        int next_game_id;
        int next_dev_id;
        int next_platform_id;

        map<string, vector<Game*> > by_genre;
        set<string> unique_genres;
        multimap<int, Game*> by_year;
        multiset<double> ratings;
        unordered_map<int, Game*> games_by_id;
        unordered_set<string> platform_names;
        unordered_multimap<string, Game*> by_publisher;
        unordered_multiset<string> type_counts;

        void indexGame(Game* g);
        void unindexGame(Game* g);
    public:
        GameStudio2();
        GameStudio2(string name, double b);
        ~GameStudio2();

        void ShowAllGames();
        void AddGame();
        void DeleteGame();
        void RedactGame();
        void FindGame();

        void ShowAllDevelopers();
        void AddDeveloper();
        void DeleteDeveloper();
        void RedactDeveloper();
        void FindDeveloper();

        void ShowAllPlatforms();
        void AddPlatform();
        void DeletePlatform();

        void ShowStatistics();
        bool SaveToFile(string filename);
        bool LoadFromFile(string filename);

        int FindGameIndexById(int id);
        int FindDeveloperIndexById(int id);
        int FindPlatformIndexById(int id);

        void ShowByGenre();
        void ShowAllGenres();
        void ShowByYear();
        void ShowRatingStats();
        void FindGameFast();
        void ShowPlatformNames();
        void ShowByPublisher();
        void ShowTypeCounts();
};

static void write_string2(ofstream &ofs, const string &s);

static bool read_string2(ifstream &ifs, string &out);

int readInt2(string prompt);

void menuGames2(GameStudio2 &studio);

void menuDevelopers2(GameStudio2 &studio);

void menuPlatforms2(GameStudio2 &studio);

void menuAssociative2(GameStudio2 &studio);