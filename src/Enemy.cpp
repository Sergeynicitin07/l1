#include "Enemy.h"
#include <algorithm>
#include <memory>

Enemy::Enemy(int health, int damage)
    : health_(health), damage_(damage) {}

Enemy::Enemy(const Enemy& other)
    : health_(other.health_), damage_(other.damage_) {}

Enemy::Enemy(Enemy&&) noexcept = default;
Enemy& Enemy::operator=(const Enemy& other) {
    if (this != &other) {
        health_ = other.health_;
        damage_ = other.damage_;
    }
    return *this;
}
Enemy& Enemy::operator=(Enemy&&) noexcept = default;

void Enemy::takeDamage(int amount) {
    health_ = std::max(0, health_ - amount);
}

bool Enemy::isAlive() const { return health_ > 0; }
int Enemy::getDamage() const { return damage_; }
int Enemy::getHealth() const { return health_; }

std::unique_ptr<Enemy> Enemy::clone() const {
    return std::make_unique<Enemy>(*this);
}
