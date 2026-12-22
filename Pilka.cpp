#include "Pilka.h"
#include "Paletka.h"
#include <cmath>

Pilka::Pilka(float x, float y, float vx, float vy, float radius)
    : x(x), y(y), vx(vx), vy(vy), radius(radius)
{
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::move(float dtScale) {
    x += vx * dtScale;
    y += vy * dtScale;
    shape.setPosition({x, y});
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}

void Pilka::collideWalls(float width) {
    if (x - radius <= 0.f) {
        x = radius;
        bounceX();
        shape.setPosition({x, y});
    } else if (x + radius >= width) {
        x = width - radius;
        bounceX();
        shape.setPosition({x, y});
    }

    if (y - radius <= 0.f) {
        y = radius;
        bounceY();
        shape.setPosition({x, y});
    }
}

bool Pilka::collidePaddle(const Paletka& p) {
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();

    bool poziomOK = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
    float goraPaletki = palY - palH / 2.f;
    bool pionOK = ((y + radius) >= goraPaletki) && ((y - radius) < goraPaletki);

    if (poziomOK && pionOK && vy > 0.f) {
        vy = -std::abs(vy);
        y = goraPaletki - radius;
        shape.setPosition({x, y});
        return true;
    }
    return false;
}

void Pilka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}