#pragma once

#include <SFML/Graphics.hpp>

class Paletka;

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float x, float y, float vx, float vy, float radius);

    void move(float dtScale = 1.f);
    void bounceX();
    void bounceY();
    void collideWalls(float width);
    bool collidePaddle(const Paletka& p);
    void draw(sf::RenderTarget& target) const;

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
    const sf::CircleShape& getShape() const { return shape; }
};