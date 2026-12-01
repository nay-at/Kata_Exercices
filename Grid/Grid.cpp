#include "Grid.hpp"
#include "../LightBrightness/LightBrightness.hpp"
#include "../_Logger/disk_logger.hpp"
#include <iostream>
#include <utility>
#include <vector>

Grid::Grid(int height, int width, LightKind lightKind)
    : logger(DiskLogger::getInstance()), dimension(height, width) {

  this->container = std::vector<Case>(0);
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      Light *light = lightKind == LightKind::Brightness
                         ? static_cast<Light *>(new LightBrightness())
                         : new Light();
      this->container.push_back(Case(new Coordinate(i, j), light));
    }
  }
}

Grid::Grid(int square, LightKind lightKind) : Grid(square, square, lightKind) {}
std::pair<int, int> Grid::sizeDimension() { return dimension; }

int Grid::countOn() {
  int cpt = 0;
  for (auto element : container) {

    cpt += element.getLight().getOn();
  }
  return cpt;
}

void Grid::action(Coordinate begin, Coordinate end, int state) {
  for (int x = begin.getX(); x <= end.getX(); x++) {
    for (int y = begin.getY(); y <= end.getY(); y++) {
      container.at(x * this->dimension.first + y).getLight().action(state);
      // std::cout
      //     << "Coordinate : ( "
      //     << container.at(x * this->dimension.first +
      //     y).getCoordinate().getX()
      //     << " ; "
      //     << container.at(x * this->dimension.first +
      //     y).getCoordinate().getY()
      //     << " )" << std::endl;
      // std::cout << "( " << x << " ; " << y << " )" << std::endl;
    }
  }
}

Grid::Grid(Logger &logger_) : logger(logger_) {}
