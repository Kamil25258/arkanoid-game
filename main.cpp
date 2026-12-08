#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Menu.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main() {
    const float WIDTH = 840.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game(WIDTH, HEIGHT);
    sf::Clock m_deltaClock;
    GameState currentState = GameState::Menu;

    while (window.isOpen()) {
        sf::Time dt = m_deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                currentState = GameState::Exiting;
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == GameState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.przesunG();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.przesunD();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0) {
                        game = Game(WIDTH, HEIGHT);
                        currentState = GameState::Playing;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1) {
                        currentState = GameState::Scores;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2) {
                        currentState = GameState::Exiting;
                        window.close();
                    }
                } else if (currentState == GameState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = GameState::Menu;
                    }
                } else if (currentState == GameState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        currentState = GameState::Menu;
                    }
                }
            }
        }

        if (currentState == GameState::Playing) {
            game.update(dt);
        }

        window.clear(sf::Color(20, 20, 30));
        if (currentState == GameState::Menu)
            menu.draw(window);
        else if (currentState == GameState::Playing)
            game.render(window);
        window.display();
    }

    return 0;
}