#ifndef ENEMY_H
#define ENEMY_H

#include <memory>

class Enemy {
public:
    Enemy(int health = 30, int damage = 10);
    Enemy(const Enemy& other);
    Enemy(Enemy&&) noexcept;
    Enemy& operator=(const Enemy& other);
    Enemy& operator=(Enemy&&) noexcept;
    ~Enemy() = default;

    void takeDamage(int amount);
    bool isAlive() const;
    int getDamage() const;
    int getHealth() const;

    std::unique_ptr<Enemy> clone() const;

private:
    int health_;
    int damage_;
};

#endif // ENEMY_H
