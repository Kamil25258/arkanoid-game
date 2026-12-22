#include "Menu.h"

Menu::Menu(float width, float height) {
    if (!font.openFromFile("arial.ttf")) {
        return;
    }

    sf::Text t(font);
    t.setFont(font);
    t.setFillColor(sf::Color::Cyan);
    t.setStyle(sf::Text::Bold);
    t.setString("Nowa gra");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 1.f));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Wczytaj gre");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 2.f));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Sterowanie");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 3.f));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Ostatnie wyniki");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 4.f));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Wyjscie");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 5.f));
    menu.push_back(t);

    sf::Text c(font);
    c.setFont(font);
    c.setFillColor(sf::Color::Cyan);
    c.setStyle(sf::Text::Bold);
    c.setString("STEROWANIE");
    c.setPosition(sf::Vector2f(width / 3.f, height / 7.f * 1.f));
    controls.push_back(c);

    c.setFillColor(sf::Color::White);
    c.setStyle(sf::Text::Regular);
    c.setString("Poruszanie w menu - strzalki");
    c.setPosition(sf::Vector2f(width / 5.f, height / 7.f * 2.f));
    controls.push_back(c);

    c.setString("A / D lub Strzalki - ruch paletki");
    c.setPosition(sf::Vector2f(width / 5.f, height / 7.f * 3.f));
    controls.push_back(c);

    c.setString("P - pauza");
    c.setPosition(sf::Vector2f(width / 5.f, height / 7.f * 4.f));
    controls.push_back(c);

    c.setString("F5 - zapis gry");
    c.setPosition(sf::Vector2f(width / 5.f, height / 7.f * 5.f));
    controls.push_back(c);

    c.setString("ESC / ENTER - powrot");
    c.setPosition(sf::Vector2f(width / 5.f, height / 7.f * 6.f));
    controls.push_back(c);

    setScores({}, width, height);
}

void Menu::setScores(const std::vector<int>& wyniki, float width, float height) {
    scoreList.clear();

    sf::Text title(font);
    title.setFont(font);
    title.setFillColor(sf::Color::Cyan);
    title.setStyle(sf::Text::Bold);
    title.setString("OSTATNIE WYNIKI");
    title.setPosition(sf::Vector2f(width / 3.5f, height / 7.f * 1.f));
    scoreList.push_back(title);

    for (int i = 0; i < static_cast<int>(wyniki.size()) && i < 5; ++i) {
        sf::Text s(font);
        s.setFont(font);
        s.setFillColor(sf::Color::White);
        s.setStyle(sf::Text::Regular);
        s.setString("Gra " + std::to_string(i + 1) + ". Liczba punktow - " + std::to_string(wyniki[i]));
        s.setPosition(sf::Vector2f(width / 4.2f, height / 7.f * (i + 2)));
        scoreList.push_back(s);
    }
}

void Menu::draw(sf::RenderTarget& target) const {
    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
        target.draw(menu[i]);
    }
}

void Menu::drawControls(sf::RenderTarget& target) const {
    for (int i = 0; i < static_cast<int>(controls.size()); i++) {
        target.draw(controls[i]);
    }
}

void Menu::drawScores(sf::RenderTarget& target) const {
    for (int i = 0; i < static_cast<int>(scoreList.size()); i++) {
        target.draw(scoreList[i]);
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