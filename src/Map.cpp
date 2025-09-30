#include "Map.h"
#include <stdexcept>
#include <random>
#include <sstream>
#include <algorithm>

Map::Map(int width, int height)
    : width_(width)
    , height_(height)
    , cells_(height, std::vector<Cell>(width, Cell(CellType::Empty)))
    , player_(nullptr)
    , playerX_(-1)
    , playerY_(-1)
    , nextEnemyId_(1)
    , nextBuildingId_(1)  // Added
{
    if (width < 10 || width > 25 || height < 10 || height > 25)
        throw std::invalid_argument("Map size must be between 10 and 25 for both dimensions");

    // random impassable cells (~10%)
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dx(0, width-1);
    std::uniform_int_distribution<> dy(0, height-1);

    int obstacles = std::max(1, (width * height) / 10);
    for (int i = 0; i < obstacles; ++i) {
        int x = dx(gen);
        int y = dy(gen);
        cells_[y][x].setType(CellType::Impassable);
    }

    // Added: random slowing cells (~5%)
    int slowings = std::max(1, (width * height) / 20);
    for (int i = 0; i < slowings; ++i) {
        int x = dx(gen);
        int y = dy(gen);
        if (cells_[y][x].getType() == CellType::Empty)  // No overlap with Impassable
            cells_[y][x].setType(CellType::Slowing);
    }
}

// copy ctor (deep copy)
Map::Map(const Map& other)
    : width_(other.width_)
    , height_(other.height_)
    , cells_(other.cells_)
    , player_(other.player_ ? other.player_->clone() : nullptr)
    , playerX_(other.playerX_)
    , playerY_(other.playerY_)
    , nextEnemyId_(other.nextEnemyId_)
    , nextBuildingId_(other.nextBuildingId_)  // Added
{
    for (const auto &p : other.enemies_) {
        enemies_.emplace(p.first, p.second->clone());
    }
    for (const auto &p : other.buildings_) {  // Added
        buildings_.emplace(p.first, p.second->clone());
    }
}

Map::Map(Map&& other) noexcept = default;
Map& Map::operator=(const Map& other) {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        cells_ = other.cells_;
        player_ = other.player_ ? other.player_->clone() : nullptr;
        playerX_ = other.playerX_;
        playerY_ = other.playerY_;
        nextEnemyId_ = other.nextEnemyId_;
        nextBuildingId_ = other.nextBuildingId_;  // Added
        enemies_.clear();
        for (const auto &p : other.enemies_) enemies_.emplace(p.first, p.second->clone());
        buildings_.clear();  // Added
        for (const auto &p : other.buildings_) buildings_.emplace(p.first, p.second->clone());
    }
    return *this;
}
Map& Map::operator=(Map&& other) noexcept = default;

int Map::getWidth() const { return width_; }
int Map::getHeight() const { return height_; }
bool Map::isInside(int x, int y) const { return x >= 0 && x < width_ && y >= 0 && y < height_; }

const Cell& Map::getCell(int x, int y) const { return cells_[y][x]; }
Cell& Map::getCell(int x, int y) { return cells_[y][x]; }

bool Map::placePlayer(std::unique_ptr<Player> player, int x, int y) {
    if (!isInside(x,y)) return false;
    if (cells_[y][x].getType() == CellType::Impassable) return false;
    if (cells_[y][x].getEnemyId().has_value()) return false;
    if (cells_[y][x].getBuildingId().has_value()) return false;  // Added: no overlap with building

    // remove previous player mark if any
    if (isInside(playerX_, playerY_)) cells_[playerY_][playerX_].setHasPlayer(false);

    player_ = std::move(player);
    playerX_ = x;
    playerY_ = y;
    cells_[y][x].setHasPlayer(true);
    return true;
}


bool Map::movePlayer(int dx, int dy, std::string &outResult) {
    if (!player_) { outResult = "No player present"; return false; }
    int nx = playerX_ + dx;
    int ny = playerY_ + dy;
    if (!isInside(nx, ny)) { outResult = "Cannot move: outside map"; return false; }
    Cell &target = cells_[ny][nx];
    if (target.getType() == CellType::Impassable) { outResult = "Cannot move: impassable cell"; return false; }
    if (target.getEnemyId().has_value()) { outResult = "Cannot move: enemy occupies the cell. Use attack."; return false; }
    if (target.getBuildingId().has_value()) { outResult = "Cannot move: building occupies the cell."; return false; }  // Added

    cells_[playerY_][playerX_].setHasPlayer(false);
    playerX_ = nx; playerY_ = ny;
    cells_[playerY_][playerX_].setHasPlayer(true);
    outResult = "Moved";

    // Added: if slowing cell
    if (target.getType() == CellType::Slowing) {
        player_->setSlowed(true);
        outResult += " (entered slowing cell, next turn skipped)";
    }

    return true;
}

void Map::removePlayer() {
    if (player_) {
        if (isInside(playerX_, playerY_)) cells_[playerY_][playerX_].setHasPlayer(false);
        player_.reset();
        playerX_ = playerY_ = -1;
    }
}

int Map::placeEnemy(std::unique_ptr<Enemy> enemy, int x, int y) {
    if (!isInside(x,y)) return -1;
    if (cells_[y][x].getType() == CellType::Impassable) return -1;
    if (cells_[y][x].getEnemyId().has_value()) return -1;
    if (cells_[y][x].hasPlayer()) return -1;
    if (cells_[y][x].getBuildingId().has_value()) return -1;  // Added: no overlap

    int id = nextEnemyId_++;
    enemies_.emplace(id, std::move(enemy));
    cells_[y][x].setEnemyId(id);
    return id;
}

void Map::removeEnemy(int enemyId) {
    // clear cells
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            auto eid = cells_[y][x].getEnemyId();
            if (eid.has_value() && eid.value() == enemyId) cells_[y][x].setEnemyId(std::nullopt);
        }
    }
    enemies_.erase(enemyId);
}

int Map::placeBuilding(std::unique_ptr<EnemyBuilding> building, int x, int y) {
    if (!isInside(x,y)) return -1;
    if (cells_[y][x].getType() == CellType::Impassable) return -1;
    if (cells_[y][x].getEnemyId().has_value()) return -1;
    if (cells_[y][x].hasPlayer()) return -1;
    if (cells_[y][x].getBuildingId().has_value()) return -1;

    int id = nextBuildingId_++;
    buildings_.emplace(id, std::move(building));
    cells_[y][x].setBuildingId(id);
    return id;
}

void Map::removeBuilding(int buildingId) {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            auto bid = cells_[y][x].getBuildingId();
            if (bid.has_value() && bid.value() == buildingId) cells_[y][x].setBuildingId(std::nullopt);
        }
    }
    buildings_.erase(buildingId);
}

std::pair<int,int> Map::findEnemyPosition(int enemyId) const {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            auto eid = cells_[y][x].getEnemyId();
            if (eid.has_value() && eid.value() == enemyId) return {x,y};
        }
    }
    return {-1,-1};
}

std::pair<int,int> Map::findBuildingPosition(int buildingId) const {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            auto bid = cells_[y][x].getBuildingId();
            if (bid.has_value() && bid.value() == buildingId) return {x,y};
        }
    }
    return {-1,-1};
}

void Map::cleanupDeadEnemies() {
    std::vector<int> dead;
    for (const auto &p : enemies_) {
        if (!p.second->isAlive()) dead.push_back(p.first);
    }
    for (int id : dead) removeEnemy(id);
}

void Map::enemiesTakeTurn(std::string &outLog) {
    std::ostringstream log;
    if (!player_) { outLog = "No player"; return; }

    // snapshot enemy ids to avoid iterator invalidation
    std::vector<int> enemyIds;
    for (const auto &p : enemies_) enemyIds.push_back(p.first);


    for (int id : enemyIds) {
        if (enemies_.find(id) == enemies_.end()) continue;
        Enemy* enemy = enemies_[id].get();
        if (!enemy->isAlive()) continue;

        auto [ex, ey] = findEnemyPosition(id);
        if (ex < 0) continue;

        int diffX = playerX_ - ex;
        int diffY = playerY_ - ey;
        int stepX = (diffX == 0) ? 0 : (diffX > 0 ? 1 : -1);
        int stepY = (diffY == 0) ? 0 : (diffY > 0 ? 1 : -1);

        bool moved = false;

        // prefer axis with larger distance
        if (std::abs(diffX) >= std::abs(diffY)) {
            // try x
            int nx = ex + stepX;
            int ny = ey;
            if (isInside(nx, ny) && cells_[ny][nx].getType() != CellType::Impassable && !cells_[ny][nx].getEnemyId().has_value() && !cells_[ny][nx].getBuildingId().has_value()) {  // Added building check
                if (cells_[ny][nx].hasPlayer()) {
                    player_->takeDamage(enemy->getDamage());
                    log << "Enemy " << id << " attacks player for " << enemy->getDamage() << " dmg\n";
                } else {
                    cells_[ey][ex].setEnemyId(std::nullopt);
                    cells_[ny][nx].setEnemyId(id);
                    log << "Enemy " << id << " moves to (" << nx << "," << ny << ")\n";
                }
                moved = true;
            }
            if (!moved && diffY != 0) {
                int nx2 = ex;
                int ny2 = ey + stepY;
                if (isInside(nx2, ny2) && cells_[ny2][nx2].getType() != CellType::Impassable && !cells_[ny2][nx2].getEnemyId().has_value() && !cells_[ny2][nx2].getBuildingId().has_value()) {  // Added
                    if (cells_[ny2][nx2].hasPlayer()) {
                        player_->takeDamage(enemy->getDamage());
                        log << "Enemy " << id << " attacks player for " << enemy->getDamage() << " dmg\n";
                    } else {
                        cells_[ey][ex].setEnemyId(std::nullopt);
                        cells_[ny2][nx2].setEnemyId(id);
                        log << "Enemy " << id << " moves to (" << nx2 << "," << ny2 << ")\n";
                    }
                    moved = true;
                }
            }
        } else {
            // prefer y first
            int nx = ex;
            int ny = ey + stepY;
            if (isInside(nx, ny) && cells_[ny][nx].getType() != CellType::Impassable && !cells_[ny][nx].getEnemyId().has_value() && !cells_[ny][nx].getBuildingId().has_value()) {  // Added
                if (cells_[ny][nx].hasPlayer()) {
                    player_->takeDamage(enemy->getDamage());
                    log << "Enemy " << id << " attacks player for " << enemy->getDamage() << " dmg\n";
                } else {
                    cells_[ey][ex].setEnemyId(std::nullopt);
                    cells_[ny][nx].setEnemyId(id);
                    log << "Enemy " << id << " moves to (" << nx << "," << ny << ")\n";
                }
                moved = true;
            }
            if (!moved && diffX != 0) {
                int nx2 = ex + stepX;
                int ny2 = ey;
                if (isInside(nx2, ny2) && cells_[ny2][nx2].getType() != CellType::Impassable && !cells_[ny2][nx2].getEnemyId().has_value() && !cells_[ny2][nx2].getBuildingId().has_value()) {  // Added
                    if (cells_[ny2][nx2].hasPlayer()) {
                        player_->takeDamage(enemy->getDamage());
                        log << "Enemy " << id << " attacks player for " << enemy->getDamage() << " dmg\n";
                    } else {
                        cells_[ey][ex].setEnemyId(std::nullopt);
                        cells_[ny2][nx2].setEnemyId(id);
                        log << "Enemy " << id << " moves to (" << nx2 << "," << ny2 << ")\n";
                    }
                }
            }
        }
    }

    cleanupDeadEnemies();

    // Added: Buildings tick and spawn
    std::vector<int> buildingIds;
    for (const auto &p : buildings_) buildingIds.push_back(p.first);


    std::random_device rd;  // For shuffle
    std::mt19937 gen(rd());

    for (int id : buildingIds) {
        if (buildings_.find(id) == buildings_.end()) continue;
        EnemyBuilding* b = buildings_[id].get();
        if (b->tick()) {
            auto [bx, by] = findBuildingPosition(id);
            if (bx < 0) continue;

            // Find adjacent free cell (up, down, left, right)
            std::vector<std::pair<int,int>> dirs = {{0,-1}, {0,1}, {-1,0}, {1,0}};
            std::shuffle(dirs.begin(), dirs.end(), gen);  // Random order

            for (auto [dx, dy] : dirs) {
                int nx = bx + dx;
                int ny = by + dy;
                if (isInside(nx, ny) && cells_[ny][nx].getType() != CellType::Impassable &&
                    !cells_[ny][nx].getEnemyId().has_value() && !cells_[ny][nx].getBuildingId().has_value() &&
                    !cells_[ny][nx].hasPlayer()) {
                    placeEnemy(std::make_unique<Enemy>(30, 10), nx, ny);
                    log << "Building " << id << " spawned a new enemy at (" << nx << "," << ny << ")\n";
                    break;
                }
            }
        }
    }

    outLog = log.str();
}

Player* Map::getPlayer() { return player_.get(); }
const Player* Map::getPlayer() const { return player_.get(); }

const std::unordered_map<int, std::unique_ptr<Enemy>>& Map::getEnemies() const { return enemies_; }
Enemy* Map::getEnemy(int id) {
    auto it = enemies_.find(id);
    return it == enemies_.end() ? nullptr : it->second.get();
}

const std::unordered_map<int, std::unique_ptr<EnemyBuilding>>& Map::getBuildings() const { return buildings_; }
EnemyBuilding* Map::getBuilding(int id) {
    auto it = buildings_.find(id);
    return it == buildings_.end() ? nullptr : it->second.get();
}

std::pair<int,int> Map::getPlayerPosition() const { return {playerX_, playerY_}; }
