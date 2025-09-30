#ifndef CELL_H
#define CELL_H

#include <optional>

enum class CellType {
    Empty,
    Impassable,
    Slowing  // Added for slowing cells
};

class Cell {
public:
    Cell(CellType t = CellType::Empty);

    CellType getType() const;
    void setType(CellType t);

    bool hasPlayer() const;
    void setHasPlayer(bool v);

    std::optional<int> getEnemyId() const;
    void setEnemyId(std::optional<int> id);

    std::optional<int> getBuildingId() const;  // Added for buildings
    void setBuildingId(std::optional<int> id);  // Added

private:
    CellType type_;
    bool playerPresent_;
    std::optional<int> enemyId_;
    std::optional<int> buildingId_;  // Added
};

#endif // CELL_H
