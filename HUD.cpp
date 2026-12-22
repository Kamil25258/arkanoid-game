#include "HUD.h"
#include <string>

HUD::HUD() {
    if (!font.openFromFile("arial.ttf")) {
        return;
    }
    fontLoaded = true;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(sf::Vector2f(12.f, 10.f));
    scoreText.setString("Wynik: 0");
}

void HUD::setScore(int score) {
    if (!fontLoaded) {
        return;
    }
    scoreText.setString("Wynik: " + std::to_string(score));
}

void HUD::draw(sf::RenderTarget& target) const {
    if (!fontLoaded) {
        return;
    }
    target.draw(scoreText);
}
