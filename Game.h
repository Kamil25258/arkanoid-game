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
    Pilka pilka;
    std::vector<Stone> bloki;
    int liczenieklatek = 0;

public:
    Game(float width, float height);
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
};