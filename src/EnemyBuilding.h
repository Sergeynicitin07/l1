#ifndef ENEMY_BUILDING_H
#define ENEMY_BUILDING_H

#include <memory>

class EnemyBuilding {
public:
    EnemyBuilding(int spawnInterval = 3);
    EnemyBuilding(const EnemyBuilding& other);
    EnemyBuilding(EnemyBuilding&&) noexcept;
    EnemyBuilding& operator=(const EnemyBuilding& other);
    EnemyBuilding& operator=(EnemyBuilding&&) noexcept;
    ~EnemyBuilding() = default;

    bool tick();  // Returns true if should spawn new enemy

    std::unique_ptr<EnemyBuilding> clone() const;

private:
    int spawnInterval_;
    int currentTimer_;
};

#endif // ENEMY_BUILDING_H
