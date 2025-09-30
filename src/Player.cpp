#include "Player.h"
#include <algorithm>

Player::Player(int maxHealth, int meleeDamage, int rangedDamage, int points)
    : maxHealth_(maxHealth)
    , currentHealth_(maxHealth)
    , meleeDamage_(meleeDamage)
    , rangedDamage_(rangedDamage)
    , mode_(AttackMode::Melee)
    , points_(points)
    , slowed_(false) {}  // Added

Player::Player(const Player& other)
    : maxHealth_(other.maxHealth_)
    , currentHealth_(other.currentHealth_)
    , meleeDamage_(other.meleeDamage_)
    , rangedDamage_(other.rangedDamage_)
    , mode_(other.mode_)
    , points_(other.points_)
    , slowed_(other.slowed_) {}  // Added

Player::Player(Player&&) noexcept = default;
Player& Player::operator=(const Player& other) {
    if (this != &other) {
        maxHealth_ = other.maxHealth_;
        currentHealth_ = other.currentHealth_;
        meleeDamage_ = other.meleeDamage_;
        rangedDamage_ = other.rangedDamage_;
        mode_ = other.mode_;
        points_ = other.points_;
        slowed_ = other.slowed_;  // Added
    }
    return *this;
}
Player& Player::operator=(Player&&) noexcept = default;

void Player::takeDamage(int amount) {
    currentHealth_ = std::max(0, currentHealth_ - amount);
}

bool Player::isAlive() const { return currentHealth_ > 0; }
int Player::getHealth() const { return currentHealth_; }

int Player::getMeleeDamage() const { return meleeDamage_; }
int Player::getRangedDamage() const { return rangedDamage_; }

Player::AttackMode Player::getAttackMode() const { return mode_; }
void Player::switchAttackMode() {
    mode_ = (mode_ == AttackMode::Melee) ? AttackMode::Ranged : AttackMode::Melee;
}

std::unique_ptr<Player> Player::clone() const {
    return std::make_unique<Player>(*this);
}

int Player::getPoints() const { return points_; }
void Player::addPoints(int p) { points_ += p; }

bool Player::isSlowed() const { return slowed_; }
void Player::setSlowed(bool v) { slowed_ = v; }
