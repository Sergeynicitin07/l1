#ifndef PLAYER_H
#define PLAYER_H

#include <memory>

class Player {
public:
    enum class AttackMode { Melee, Ranged };

    Player(int maxHealth = 100, int meleeDamage = 25, int rangedDamage = 10, int points = 0);
    Player(const Player& other);
    Player(Player&&) noexcept;
    Player& operator=(const Player& other);
    Player& operator=(Player&&) noexcept;
    ~Player() = default;

    void takeDamage(int amount);
    bool isAlive() const;
    int getHealth() const;

    int getMeleeDamage() const;
    int getRangedDamage() const;

    AttackMode getAttackMode() const;
    void switchAttackMode();

    std::unique_ptr<Player> clone() const;

    int getPoints() const;
    void addPoints(int p);

    bool isSlowed() const;  // Added for slowing
    void setSlowed(bool v);  // Added

private:
    int maxHealth_;
    int currentHealth_;
    int meleeDamage_;
    int rangedDamage_;
    AttackMode mode_;
    int points_;
    bool slowed_;  // Added
};

#endif // PLAYER_H
