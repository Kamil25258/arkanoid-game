#pragma once

#include <SFML/Graphics.hpp>

class HUD {
private:
    sf::Font font;
    sf::Text scoreText{font};
    bool fontLoaded = false;

public:
    HUD();
    void setScore(int score);
    void draw(sf::RenderTarget& target) const;
};
