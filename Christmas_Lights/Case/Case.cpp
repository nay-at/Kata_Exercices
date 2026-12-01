#include "Case.hpp"
#include <memory>

Case::Case() : Case(Coordinate()) {}

Case::Case(Coordinate coordinate)
    : coordinate(std::move(coordinate)), light(std::make_unique<Light>()) {}

Case::Case(Coordinate coordinate, std::unique_ptr<Light> light)
    : coordinate(std::move(coordinate)), light(std::move(light)) {}

Coordinate &Case::getCoordinate() { return coordinate; }
const Coordinate &Case::getCoordinate() const { return coordinate; }
Light &Case::getLight() { return *light; }
const Light &Case::getLight() const { return *light; }