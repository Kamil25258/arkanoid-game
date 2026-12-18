#include "Paletka.h"

Paletka::Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc)
    : x(x), y(y), szerokosc(szerokosc), wysokosc(wysokosc), predkosc(predkosc)
{
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color(100, 200, 200));
}

void Paletka::moveLeft(float dtScale) {
    x = x - predkosc * dtScale;
    shape.setPosition({x, y});
}

void Paletka::moveRight(float dtScale) {
    x = x + predkosc * dtScale;
    shape.setPosition({x, y});
}

void Paletka::setPosition(sf::Vector2f pos) {
    x = pos.x;
    y = pos.y;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {
    if (x - szerokosc / 2.f < 0.f) {
        x = szerokosc / 2.f;
    }
    if (x + szerokosc / 2.f > width) {
        x = width - szerokosc / 2.f;
    }
    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}