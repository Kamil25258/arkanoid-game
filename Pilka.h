#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>
#include "Paletka.h"

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float x, float y, float vx, float vy, float radius)
        : x(x), y(y), vx(vx), vy(vy), radius(radius)
    {
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() {
        vx = -vx;
    }

    void bounceY() {
        vy = -vy;
    }

    void collideWalls(float width, float height) {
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

    bool collidePaddle(const Paletka& p) {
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

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
    const sf::CircleShape& getShape() const { return shape; }
};