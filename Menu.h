#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

#define MAX_LICZBA_POZIOMOW 5

class Menu {
private:
    sf::Font font;
    std::vector<sf::Text> menu;
    std::vector<sf::Text> controls;
    std::vector<sf::Text> scoreList;
    int selectedItem = 0;

public:
    Menu(float width, float height);
    void przesunG();
    void przesunD();
    int getSelectedItem() const { return selectedItem; }
    void setScores(const std::vector<int>& wyniki, float width, float height);
    void draw(sf::RenderTarget& target) const;
    void drawControls(sf::RenderTarget& target) const;
    void drawScores(sf::RenderTarget& target) const;
};