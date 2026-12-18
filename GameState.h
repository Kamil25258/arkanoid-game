#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};

struct BallData {
    float x, y;
    float vx, vy;
};

class GameState {
private:
    sf::Vector2f paddlePosition;
    std::vector<BallData> balls;
    std::vector<BlockData> blocks;
    int score = 0;

public:
    GameState();

    void capture(const Paletka& pal, const std::vector<Pilka>& pilki, const std::vector<Stone>& bloki, int punkty);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, std::vector<Pilka>& pilki, std::vector<Stone>& stones, float width);
    int getScore() const { return score; }
};