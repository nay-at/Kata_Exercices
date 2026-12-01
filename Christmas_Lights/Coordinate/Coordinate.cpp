#include "Coordinate.hpp"

Coordinate::Coordinate() = default;

Coordinate::Coordinate(int x, int y) : x(x), y(y) {}

int Coordinate::getX() const { return this->x; }

int Coordinate::getY() const { return this->y; }
