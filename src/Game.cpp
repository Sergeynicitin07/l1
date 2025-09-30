#include "Game.h"
#include "Player.h"
#include "Enemy.h"
#include "EnemyBuilding.h"  // Added

#include <iostream>
#include <string>
#include <random>

Game::Game(int width, int height)
    : map_(width, height)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dx(0, width-1);
    std::uniform_int_distribution<> dy(0, height-1);

    // Place player in a random free cell
    bool placedPlayer = false;
    while (!placedPlayer) {
        int px = dx(gen);
        int py = dy(gen);
        placedPlayer = map_.placePlayer(std::make_unique<Player>(100, 25, 10), px, py);
    }

    // Place enemies
    int enemiesToPlace = 5;
    int placed = 0;
    while (placed < enemiesToPlace) {
        int ex = dx(gen);
        int ey = dy(gen);
        if (map_.getCell(ex,ey).getType() != CellType::Empty) continue;
        if (map_.getCell(ex,ey).hasPlayer()) continue;
        if (map_.getCell(ex,ey).getEnemyId().has_value()) continue;
        if (map_.getCell(ex,ey).getBuildingId().has_value()) continue;
        map_.placeEnemy(std::make_unique<Enemy>(30, 10), ex, ey);
        ++placed;
    }

    // Place buildings
    int buildingsToPlace = 1;
    int placedB = 0;
    while (placedB < buildingsToPlace) {
        int bx = dx(gen);
        int by = dy(gen);
        if (map_.getCell(bx,by).getType() != CellType::Empty) continue;
        if (map_.getCell(bx,by).hasPlayer()) continue;
        if (map_.getCell(bx,by).getEnemyId().has_value()) continue;
        if (map_.getCell(bx,by).getBuildingId().has_value()) continue;
        map_.placeBuilding(std::make_unique<EnemyBuilding>(3), bx, by);  // Every 3 turns
        ++placedB;
    }
}

void Game::run() {
    std::cout << "=== Turn-based demo game ===\n";
    printHelp();

    while (true) {
        render();
        printStatus();

        std::cout << "Enter command: ";
        std::string cmd;
        std::getline(std::cin, cmd);
        if (cmd.empty()) continue;
        if (cmd == "q") break;

        processPlayerCommand(cmd);

        std::string elog;
        map_.enemiesTakeTurn(elog);
        if (!elog.empty()) std::cout << elog;

        if (!map_.getPlayer() || !map_.getPlayer()->isAlive()) {
            std::cout << "You have died. Game over.\n";
            break;
        }

        if (map_.getEnemies().empty()) {
            std::cout << "All enemies defeated! You win!\n";
            break;
        }
    }
}

void Game::render() const {
    int w = map_.getWidth();
    int h = map_.getHeight();
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const Cell &c = map_.getCell(x,y);
            if (c.hasPlayer()) std::cout << 'P';
            else if (c.getEnemyId().has_value()) std::cout << 'E';
            else if (c.getBuildingId().has_value()) std::cout << 'B';  // Added
            else if (c.getType() == CellType::Impassable) std::cout << '#';
            else if (c.getType() == CellType::Slowing) std::cout << 'S';  // Added
            else std::cout << '.';
        }
        std::cout << '\n';
    }
}

void Game::printHelp() const {
    std::cout << "Commands:\n";
    std::cout << "  w/a/s/d - move\n";
    std::cout << "  m - switch attack mode (costs a turn)\n";
    std::cout << "  f+dir (fw/fa/fs/fd) - attack in direction\n";
    std::cout << "  p - pass turn\n";
    std::cout << "  q - quit\n";
}

void Game::printStatus() const {
    const Player* pl = map_.getPlayer();
    if (!pl) return;
    std::cout << "Player HP: " << pl->getHealth()
              << "  Mode: " << (pl->getAttackMode() == Player::AttackMode::Melee ? "Melee" : "Ranged")
              << "  Points: " << pl->getPoints() << "\n";
}

void Game::processPlayerCommand(const std::string &cmd) {
    Player* pl = map_.getPlayer();
    if (!pl) return;

    // Added: Check if slowed
    if (pl->isSlowed()) {
        std::cout << "You are slowed and skip this turn.\n";
        pl->setSlowed(false);
        return;
    }

    if (cmd == "p") return;


    if (cmd == "m") {
        pl->switchAttackMode();
        std::cout << "Switched attack mode. (consumes turn)\n";
        return;
    }

    int dx = 0, dy = 0;
    if (cmd == "w") { dx = 0; dy = -1; }
    else if (cmd == "s") { dx = 0; dy = 1; }
    else if (cmd == "a") { dx = -1; dy = 0; }
    else if (cmd == "d") { dx = 1; dy = 0; }
    if (dx != 0 || dy != 0) {
        std::string res;
        map_.movePlayer(dx, dy, res);
        if (!res.empty()) std::cout << res << "\n";
        return;
    }

    if (cmd.size() == 2 && cmd[0] == 'f') {
        char dir = cmd[1];
        int adx = 0, ady = 0;
        if (dir == 'w') { adx = 0; ady = -1; }
        else if (dir == 's') { adx = 0; ady = 1; }
        else if (dir == 'a') { adx = -1; ady = 0; }
        else if (dir == 'd') { adx = 1; ady = 0; }
        else { std::cout << "Unknown attack direction\n"; return; }

        int damage = (pl->getAttackMode() == Player::AttackMode::Melee) ? pl->getMeleeDamage() : pl->getRangedDamage();
        int range = (pl->getAttackMode() == Player::AttackMode::Melee) ? 1 : 3;  // Restored range

        auto [px, py] = map_.getPlayerPosition();
        if (px < 0) return;

        bool hit = false;
        for (int step = 1; step <= range; ++step) {
            int tx = px + adx * step;
            int ty = py + ady * step;
            if (!map_.isInside(tx, ty)) break;
            Cell &c = map_.getCell(tx, ty);
            if (c.getType() == CellType::Impassable) break;  // Added: can't attack through impassable
            if (c.getBuildingId().has_value()) break;  // Added: can't attack through building (optional, but logical)
            if (c.getEnemyId().has_value()) {
                int eid = c.getEnemyId().value();
                Enemy* e = map_.getEnemy(eid);
                if (!e) break;
                e->takeDamage(damage);
                std::cout << "You hit enemy " << eid << " for " << damage << " dmg\n";
                if (!e->isAlive()) {
                    std::cout << "Enemy " << eid << " defeated!\n";
                    pl->addPoints(10);
                    map_.removeEnemy(eid);
                }
                hit = true;
                break;
            }
        }
        if (!hit) std::cout << "No enemy in that direction within range\n";
        return;
    }

    std::cout << "Unknown command. Type again.\n";
}
