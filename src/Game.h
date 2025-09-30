#ifndef GAME_H
#define GAME_H

#include "Map.h"
#include <string>

class Game {
public:
    Game(int width = 15, int height = 15);
    void run();

private:
    Map map_;
    void render() const;
    void printHelp() const;
    void printStatus() const;
    void processPlayerCommand(const std::string &cmd);
};

#endif // GAME_H
