#include "GameState.h"
#include "Game.h"
#include <fstream>

GameState::GameState() {}

void GameState::capture(const Paletka& pal, const std::vector<Pilka>& pilki, const std::vector<Stone>& bloki, int punkty) {
    paddlePosition = {pal.getX(), pal.getY()};
    score = punkty;

    balls.clear();
    for (const Pilka& p : pilki) {
        balls.push_back({p.getX(), p.getY(), p.getVx(), p.getVy()});
    }

    blocks.clear();
    for (const Stone& blok : bloki) {
        if (!blok.isDestroyed()) {
            blocks.push_back({blok.getPosition().x, blok.getPosition().y, blok.getHP()});
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    file << "SCORE " << score << "\n";
    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALLS_COUNT " << balls.size() << "\n";

    for (const auto& ball : balls) {
        file << ball.x << " " << ball.y << " " << ball.vx << " " << ball.vy << "\n";
    }

    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::string label;

    if (!(file >> label >> score)) {
        return false;
    }

    if (!(file >> label >> paddlePosition.x >> paddlePosition.y)) {
        return false;
    }

    int ballsCount = 0;
    if (!(file >> label >> ballsCount)) {
        return false;
    }

    balls.clear();
    for (int i = 0; i < ballsCount; ++i) {
        float x, y, vx, vy;
        if (!(file >> x >> y >> vx >> vy)) {
            return false;
        }
        balls.push_back({x, y, vx, vy});
    }

    int blocksCount = 0;
    if (!(file >> label >> blocksCount)) {
        return false;
    }

    blocks.clear();
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp)) {
            return false;
        }
        blocks.push_back({x, y, hp});
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, std::vector<Pilka>& pilki, std::vector<Stone>& stones, float width) {
    p.setPosition(paddlePosition);

    pilki.clear();
    for (const auto& data : balls) {
        pilki.emplace_back(data.x, data.y, data.vx, data.vy, Game::PROMIEN_PILKI);
    }

    stones.clear();
    sf::Vector2f size = Game::obliczRozmiarBloku(width);

    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}