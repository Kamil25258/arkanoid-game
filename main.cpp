#include <SFML/Graphics.hpp>
#include <iostream>
#include <array>
#include <vector>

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
    const sf::CircleShape& getShape() const { return shape; }
};

class Stone : public sf::RectangleShape
{
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
        : m_punktyZycia(L), m_jestZniszczony(false)
    {
        this->setPosition(startPos);
        this->setSize(rozmiar);
        this->setOutlineThickness(-2.f);
        this->setOutlineColor(sf::Color(200, 100, 100));
        aktualizujKolor();
    }

    void trafienie() {
        if (m_jestZniszczony) {
            return;
        }

        m_punktyZycia--;
        aktualizujKolor();

        if (m_punktyZycia <= 0) {
            m_jestZniszczony = true;
        }
    }

    void aktualizujKolor() {
        if (m_punktyZycia >= 0 && m_punktyZycia < static_cast<int>(m_colorLUT.size())) {
            this->setFillColor(m_colorLUT[m_punktyZycia]);
        }
    }

    bool isDestroyed() const {
        return m_jestZniszczony;
    }

    void draw(sf::RenderTarget &target) const {
        if (!m_jestZniszczony) {
            target.draw(*this);
        }
    }
};

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "Arkanoid test");
    window.setFramerateLimit(60);

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f);
    int liczenieklatek = 0;

    std::vector<Stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }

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

        for (Stone& blok : bloki) {
            if (!blok.isDestroyed()) {
                if (pilka.getShape().getGlobalBounds().findIntersection(blok.getGlobalBounds()).has_value()) {
                    blok.trafienie();
                    pilka.bounceY();
                    break;
                }
            }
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
        for (const Stone& blok : bloki) {
            blok.draw(window);
        }
        pal.draw(window);
        pilka.draw(window);
        window.display();
    }

    return 0;
}
