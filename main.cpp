#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game.h"
#include "Menu.h"
#include "GameState.h"
#include "Liczeniepunktow.h"
#include "HUD.h"

enum class AppState { Menu, Playing, Controls, Scores };

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    HUD hud;
    Game game(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Liczeniepunktow liczeniePunktow("wyniki.txt");
    menu.setScores(liczeniePunktow.getWyniki(), static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));

    sf::Clock m_deltaClock;
    AppState currentState = AppState::Menu;
    bool isPaused = false;

    while (window.isOpen()) {
        sf::Time dt = m_deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                float w = static_cast<float>(resized->size.x);
                float h = static_cast<float>(resized->size.y);
                window.setView(sf::View(sf::FloatRect({0.f, 0.f}, {w, h})));
                menu = Menu(w, h);
                menu.setScores(liczeniePunktow.getWyniki(), w, h);
                hud.setScore(game.getPunkty());
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.przesunG();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.przesunD();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        float w = static_cast<float>(window.getSize().x);
                        float h = static_cast<float>(window.getSize().y);
                        if (menu.getSelectedItem() == 0) {
                            game = Game(w, h);
                            hud.setScore(0);
                            isPaused = false;
                            currentState = AppState::Playing;
                        } else if (menu.getSelectedItem() == 1) {
                            GameState loadedState;
                            if (loadedState.loadFromFile("zapis.txt")) {
                                loadedState.apply(game.getPaletka(), game.getPilki(), game.getBloki(), w);
                                game.setPunkty(loadedState.getScore());
                                hud.setScore(game.getPunkty());
                                isPaused = false;
                                currentState = AppState::Playing;
                            } else {
                                std::cout << "Blad wczytywania pliku zapis.txt!\n";
                            }
                        } else if (menu.getSelectedItem() == 2) {
                            currentState = AppState::Controls;
                        } else if (menu.getSelectedItem() == 3) {
                            currentState = AppState::Scores;
                        } else if (menu.getSelectedItem() == 4) {
                            window.close();
                        }
                    }
                } else if (currentState == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        liczeniePunktow.dodajWynik(game.getPunkty());
                        menu.setScores(liczeniePunktow.getWyniki(), static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
                        currentState = AppState::Menu;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::P) {
                        isPaused = !isPaused;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::F5) {
                        GameState saveState;
                        saveState.capture(game.getPaletka(), game.getPilki(), game.getBloki(), game.getPunkty());
                        saveState.saveToFile("zapis.txt");
                        std::cout << "Gra zapisana!\n";
                    }
                } else if (currentState == AppState::Controls || currentState == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        if (currentState == AppState::Playing && !isPaused) {
            game.update(dt);
            hud.setScore(game.getPunkty());
            if (game.isVictory()) {
                std::cout << "WYGRANA! KONIEC GRY\n";
                liczeniePunktow.dodajWynik(game.getPunkty());
                menu.setScores(liczeniePunktow.getWyniki(), static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
                currentState = AppState::Menu;
            } else if (game.getPilki().empty()) {
                std::cout << "MISS! KONIEC GRY\n";
                liczeniePunktow.dodajWynik(game.getPunkty());
                menu.setScores(liczeniePunktow.getWyniki(), static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
                currentState = AppState::Menu;
            }
        }

        window.clear(sf::Color(20, 20, 30));
        if (currentState == AppState::Menu)
            menu.draw(window);
        else if (currentState == AppState::Playing) {
            game.render(window);
            hud.draw(window);
        }
        else if (currentState == AppState::Controls)
            menu.drawControls(window);
        else if (currentState == AppState::Scores)
            menu.drawScores(window);
        window.display();
    }

    return 0;
}