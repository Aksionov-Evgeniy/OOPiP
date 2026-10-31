#pragma once
#include <vector>
#include <list>
#include <array>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include "Game.h"
#include "IndieGame.h"
#include "Developer.h"
#include "Platform.h"

class GameStudio {
    private:
        vector<Game*> games;
        list<Developer*> developers;
        array<Platform*, 6> platforms;
        string studio_name;
        double budget;
        int next_game_id;
        int next_dev_id;
        int next_platform_id;
    public:
        GameStudio();
        GameStudio(string name, double b);
        ~GameStudio();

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
};

int readInt(string prompt);

void menuGames(GameStudio &studio);

void menuDevelopers(GameStudio &studio);

void menuPlatforms(GameStudio &studio);

void menuAssociative(GameStudio &studio);