#include "Cell.h"

Cell::Cell(CellType t)
    : type_(t), playerPresent_(false), enemyId_(std::nullopt), buildingId_(std::nullopt) {}

CellType Cell::getType() const { return type_; }
void Cell::setType(CellType t) { type_ = t; }

bool Cell::hasPlayer() const { return playerPresent_; }
void Cell::setHasPlayer(bool v) { playerPresent_ = v; }

std::optional<int> Cell::getEnemyId() const { return enemyId_; }
void Cell::setEnemyId(std::optional<int> id) { enemyId_ = id; }

std::optional<int> Cell::getBuildingId() const { return buildingId_; }
void Cell::setBuildingId(std::optional<int> id) { buildingId_ = id; }
