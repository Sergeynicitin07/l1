#include "EnemyBuilding.h"

EnemyBuilding::EnemyBuilding(int spawnInterval)
    : spawnInterval_(spawnInterval), currentTimer_(0) {}

EnemyBuilding::EnemyBuilding(const EnemyBuilding& other)
    : spawnInterval_(other.spawnInterval_), currentTimer_(other.currentTimer_) {}

EnemyBuilding::EnemyBuilding(EnemyBuilding&&) noexcept = default;
EnemyBuilding& EnemyBuilding::operator=(const EnemyBuilding& other) {
    if (this != &other) {
        spawnInterval_ = other.spawnInterval_;
        currentTimer_ = other.currentTimer_;
    }
    return *this;
}
EnemyBuilding& EnemyBuilding::operator=(EnemyBuilding&&) noexcept = default;

bool EnemyBuilding::tick() {
    ++currentTimer_;
    if (currentTimer_ >= spawnInterval_) {
        currentTimer_ = 0;
        return true;
    }
    return false;
}

std::unique_ptr<EnemyBuilding> EnemyBuilding::clone() const {
    return std::make_unique<EnemyBuilding>(*this);
}
