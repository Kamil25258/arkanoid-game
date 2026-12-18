#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    float WIDTH;
    float HEIGHT;

    Paletka pal;
    std::vector<Pilka> pilki;
    std::vector<Stone> bloki;
    int liczenieklatek = 0;
    int punkty = 0;

public:
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float ODSTEP_BLOKU = 2.f;
    static constexpr float PROMIEN_PILKI = 8.f;

    static sf::Vector2f obliczRozmiarBloku(float width) {
        float x = (width - (ILOSC_KOLUMN - 1) * ODSTEP_BLOKU) / ILOSC_KOLUMN;
        return sf::Vector2f(x, ROZMIAR_BLOKU_Y);
    }

    Game(float width, float height);
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isVictory() const { return bloki.empty(); }

    Paletka& getPaletka() { return pal; }
    std::vector<Pilka>& getPilki() { return pilki; }
    std::vector<Stone>& getBloki() { return bloki; }
    int getPunkty() const { return punkty; }
    void setPunkty(int p) { punkty = p; }
};