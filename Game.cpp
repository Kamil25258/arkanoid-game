#include "Game.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>

Game::Game(float width, float height)
    : WIDTH(width),
      HEIGHT(height),
      pal(WIDTH / 2.f, HEIGHT - 40.f, 100.f, 20.f, 8.f)
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    pilki.emplace_back(WIDTH / 2.f, HEIGHT * (2.f / 3.f), 4.f, 3.f, PROMIEN_PILKI);

    sf::Vector2f rozmiarBloku = obliczRozmiarBloku(WIDTH);

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (rozmiarBloku.x + ODSTEP_BLOKU);
            float posY = 50.f + y * (rozmiarBloku.y + ODSTEP_BLOKU);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            bloki.emplace_back(sf::Vector2f(posX, posY), rozmiarBloku, L);
        }
    }
}

void Game::update(sf::Time dt) {
    float dtScale = std::min(dt.asSeconds(), 0.05f) * 60.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        pal.moveLeft(dtScale);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        pal.moveRight(dtScale);
    }
    pal.clampToBounds(WIDTH);

    int nowePilki = 0;

    for (Pilka& pilka : pilki) {
        pilka.move(dtScale);
        pilka.collideWalls(WIDTH);

        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }

        for (Stone& blok : bloki) {
            if (!blok.isDestroyed()) {
                if (pilka.getShape().getGlobalBounds().findIntersection(blok.getGlobalBounds()).has_value()) {
                    blok.trafienie();
                    pilka.bounceY();
                    punkty += 10;
                    if (blok.isDestroyed() && (std::rand() % 5 == 0)) {
                        nowePilki++;
                    }
                    break;
                }
            }
        }
    }

    for (int i = 0; i < nowePilki; ++i) {
        pilki.emplace_back(pal.getX(), pal.getY() - 20.f, -4.f, -3.f, PROMIEN_PILKI);
    }

    bloki.erase(
        std::remove_if(bloki.begin(), bloki.end(), [](const Stone& b) { return b.isDestroyed(); }),
        bloki.end()
    );

     pilki.erase(
        std::remove_if(pilki.begin(), pilki.end(), [this](const Pilka& p) {
            return p.getY() - p.getRadius() > HEIGHT;
        }),
        pilki.end()
    );

    liczenieklatek++;
    if (liczenieklatek % 15 == 0 && !pilki.empty()) {
        std::cout << "x=" << pilki[0].getX()
                  << " y=" << pilki[0].getY()
                  << " vx=" << pilki[0].getVx()
                  << " vy=" << pilki[0].getVy() << std::endl;
    }
}

void Game::render(sf::RenderTarget& target) {
    for (const Stone& blok : bloki) {
        blok.draw(target);
    }
    pal.draw(target);
    for (const Pilka& pilka : pilki) {
        pilka.draw(target);
    }
}