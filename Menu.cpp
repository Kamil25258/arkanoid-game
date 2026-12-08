#include "Menu.h"

Menu::Menu(float width, float height) {
    if (!font.openFromFile("arial.ttf")) {
        return;
    }
    sf::Text t(font);
    t.setFont(font);
    t.setFillColor(sf::Color::Cyan);
    t.setString("Nowa gra");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 1.f));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setString("Ostatnie wyniki");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 2.f));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setString("Wyjscie");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 3.f));
    menu.push_back(t);
}

void Menu::draw(sf::RenderTarget& target) {
    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
        target.draw(menu[i]);
    }
}

void Menu::przesunG() {
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW) {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem--;
        if (selectedItem < 0)
            selectedItem = MAX_LICZBA_POZIOMOW - 1;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

void Menu::przesunD() {
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW) {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem++;
        if (selectedItem >= MAX_LICZBA_POZIOMOW)
            selectedItem = 0;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}