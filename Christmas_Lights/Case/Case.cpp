#include "Case.hpp"
#include "../_Logger/disk_logger.hpp"

Case::Case()
    : logger(DiskLogger::getInstance()), coord(new Coordinate()),
      light(new Light) {}

Case::Case(Coordinate *coord)
    : logger(DiskLogger::getInstance()), coord(coord), light(new Light) {}

Case::Case(Coordinate *coord, Light *light)
    : logger(DiskLogger::getInstance()), coord(coord), light(light) {}

Coordinate &Case::getCoordinate() const { return *this->coord; }
Light &Case::getLight() const { return *this->light; }