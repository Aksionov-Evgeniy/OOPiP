#pragma once
#include "Entity.h"
#include "Date.h"

class Game : public Entity {
    protected:
        string genre;
        double price;
        double rating;
        Date release_date;
    public:
        Game() : Entity() {
            genre = "Genre";
            price = 0.0;
            rating = 0.0;
        }
        Game(int i, string n, string g, double p, double r, Date d) : Entity(i, n) {
            genre = g; price = p; rating = r; release_date = d;
        }
        Game(const Game &obj) : Entity(obj) {
            genre = obj.genre; price = obj.price;
            rating = obj.rating; release_date = obj.release_date;
        }
        virtual ~Game() {}

        string get_genre()   { return genre; }
        double get_price()   { return price; }
        double get_rating()  { return rating; }
        Date   get_date()    { return release_date; }
        void set_genre(string g)   { genre = g; }
        void set_price(double p)   { price = p; }
        void set_rating(double r)  { rating = r; }
        void set_date(Date d)      { release_date = d; }

        virtual void ShowEntity() {
            cout << string(77, '-') << endl;
            fmt::print("|{:^5}|{:^20}|{:^20}|{:^10}|{:^5}|{:^10}|\n", id, name, genre, price, rating, release_date.to_string_date());
            cout << string(77, '-') << endl;
        }
        virtual string GetType() { return "Game"; }
};