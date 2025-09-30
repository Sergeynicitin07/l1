#ifndef MAP_H
#define MAP_H

#include <vector>
#include <memory>
#include <unordered_map>
#include <string>
#include <utility>

#include "Cell.h"
#include "Player.h"
#include "Enemy.h"
#include "EnemyBuilding.h"  // Added

class Map {
public:
    Map(int width, int height);
    Map(const Map& other);
    Map(Map&& other) noexcept;
    Map& operator=(const Map& other);
    Map& operator=(Map&& other) noexcept;
    ~Map() = default;

    int getWidth() const;
    int getHeight() const;
    bool isInside(int x, int y) const;
    const Cell& getCell(int x, int y) const;
    Cell& getCell(int x, int y);

    bool placePlayer(std::unique_ptr<Player> player, int x, int y);
    bool movePlayer(int dx, int dy, std::string &outResult);
    void removePlayer();

    int placeEnemy(std::unique_ptr<Enemy> enemy, int x, int y); // returns enemyId or -1
    void removeEnemy(int enemyId);

    int placeBuilding(std::unique_ptr<EnemyBuilding> building, int x, int y); // Added, returns buildingId or -1
    void removeBuilding(int buildingId);  // Added

    void enemiesTakeTurn(std::string &outLog);

    Player* getPlayer();
    const Player* getPlayer() const;

    const std::unordered_map<int, std::unique_ptr<Enemy>>& getEnemies() const;
    Enemy* getEnemy(int id);

    const std::unordered_map<int, std::unique_ptr<EnemyBuilding>>& getBuildings() const;  // Added
    EnemyBuilding* getBuilding(int id);  // Added

    std::pair<int,int> getPlayerPosition() const;

private:
    int width_;
    int height_;
    std::vector<std::vector<Cell>> cells_;

    std::unique_ptr<Player> player_;
    int playerX_;
    int playerY_;

    std::unordered_map<int, std::unique_ptr<Enemy>> enemies_;
    int nextEnemyId_;

    std::unordered_map<int, std::unique_ptr<EnemyBuilding>> buildings_;  // Added
    int nextBuildingId_;  // Added

    std::pair<int,int> findEnemyPosition(int enemyId) const;
    std::pair<int,int> findBuildingPosition(int buildingId) const;  // Added
    void cleanupDeadEnemies();
};

#endif // MAP_H
