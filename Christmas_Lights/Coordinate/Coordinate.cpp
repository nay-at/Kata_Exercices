#include "Coordinate.hpp"
#include "../_Logger/disk_logger.hpp"

Coordinate::Coordinate() : logger(DiskLogger::getInstance()), x(), y() {}

Coordinate::Coordinate(int x, int y)
    : logger(DiskLogger::getInstance()), x(x), y(y) {}

int Coordinate::getX() const { return this->x; }

int Coordinate::getY() const { return this->y; }

// bool operator==( Coordinate const &left,  Coordinate const &right) {
//   return (left.getX() == right.getX() && left.getY() == right.getY());
// }
