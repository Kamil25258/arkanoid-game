#include "Game.h"
#include <iostream>
#include <algorithm>

Game::Game(float width, float height)
    : WIDTH(width),
      HEIGHT(height),
      pal(WIDTH / 2.f, HEIGHT - 40.f, 100.f, 20.f, 8.f),
      pilka(WIDTH / 2.f, HEIGHT / 2.f, 4.f, 3.f, 8.f)
{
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
}

void Game::update(sf::Time dt) {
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

    bloki.erase(
        std::remove_if(bloki.begin(), bloki.end(), [](const Stone& b) { return b.isDestroyed(); }),
        bloki.end()
    );

    if (pilka.getY() - pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        return;
    }

    liczenieklatek++;
    if (liczenieklatek % 15 == 0) {
        std::cout << "x=" << pilka.getX()
                  << " y=" << pilka.getY()
                  << " vx=" << pilka.getVx()
                  << " vy=" << pilka.getVy() << std::endl;
    }
}

void Game::render(sf::RenderTarget& target) {
    for (const Stone& blok : bloki) {
        blok.draw(target);
    }
    pal.draw(target);
    pilka.draw(target);
}