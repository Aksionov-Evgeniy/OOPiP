#pragma once
#include "Game.h"

class IndieGame : public Game {
    protected:
        string publisher;
    public:
        IndieGame() : Game() {
            publisher = "Publisher";
        }
        IndieGame(int i, string n, string g, double p, double r, Date d, string pub) : Game(i, n, g, p, r, d) {
            publisher = pub;
        }
        IndieGame(const IndieGame &obj) : Game(obj) {
            publisher = obj.publisher;
        }
        virtual ~IndieGame() {}

        string get_publisher()       { return publisher; }
        void   set_publisher(string p) { publisher = p; }

        virtual void ShowEntity() {
            cout << string(98, '-') << endl;
            fmt::print("|{:^5}|{:^20}|{:^20}|{:^10}|{:^5}|{:^10}|{:^20}|\n", id, name, genre, price, rating, release_date.to_string_date(), publisher);
            cout << string(98, '-') << endl;
        }
        string GetType() { return "IndieGame"; }
};