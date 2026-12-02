#include <SFML/Graphics.hpp>
#include <iostream>   

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc)
        : x(x), y(y), szerokosc(szerokosc), wysokosc(wysokosc), predkosc(predkosc)
    {
        shape.setSize({szerokosc, wysokosc});
        shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color(100, 200, 200));
    }

    void moveLeft() {
        x = x - predkosc;
        shape.setPosition({x, y});
    }

    void moveRight() {
        x = x + predkosc;
        shape.setPosition({x, y});
    }

    void clampToBounds(float width) {
        if (x - szerokosc / 2.f < 0.f) {
            x = szerokosc / 2.f;
        }
        if (x + szerokosc / 2.f > width) {
            x = width - szerokosc / 2.f;
        }
        shape.setPosition({x, y});
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};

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
};

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "Arkanoid test");
    window.setFramerateLimit(60);

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f);

    int liczenieklatek = 0;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            pal.moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            pal.moveRight();
        }
        pal.clampToBounds(WIDTH);

        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);

        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }

        if (pilka.getY() - pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
            break;
        }

        liczenieklatek++;
        if (liczenieklatek % 15 == 0) {
            std::cout << "x=" << pilka.getX()
                      << " y=" << pilka.getY()
                      << " vx=" << pilka.getVx()
                      << " vy=" << pilka.getVy() << std::endl;
        }

        window.clear(sf::Color(20, 20, 30));
        pal.draw(window);
        pilka.draw(window);
        window.display();
    }

    return 0;
}