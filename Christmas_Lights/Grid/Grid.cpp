#include "Grid.hpp"
#include <stdexcept>
#include <utility>

Grid::Grid(int height, int width, LightFactory lightFactory)
    : dimension(height, width) {
  if (height < 0 || width < 0) {
    throw std::invalid_argument("Grid dimensions cannot be negative");
  }

  container.reserve(static_cast<std::size_t>(height) *
                    static_cast<std::size_t>(width));
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      auto light = lightFactory();
      if (!light) {
        throw std::invalid_argument("Light factory must return a light");
      }
      container.emplace_back(Coordinate(i, j), std::move(light));
    }
  }
}

Grid::Grid(int square, LightFactory lightFactory)
    : Grid(square, square, std::move(lightFactory)) {}
std::pair<int, int> Grid::sizeDimension() const { return dimension; }

int Grid::countOn() const {
  int cpt = 0;
  for (const auto &element : container) {
    cpt += element.getLight().getOn();
  }
  return cpt;
}

int Grid::lightValueAt(const Coordinate &coordinate) const {
  return container.at(indexOf(coordinate)).getLight().getOn();
}

void Grid::action(const Coordinate &begin, const Coordinate &end,
                  LightAction action) {
  if (begin.getX() > end.getX() || begin.getY() > end.getY()) {
    throw std::invalid_argument(
        "The beginning coordinate must precede the end");
  }
  indexOf(begin);
  indexOf(end);
  for (int x = begin.getX(); x <= end.getX(); x++) {
    for (int y = begin.getY(); y <= end.getY(); y++) {
      const auto index = static_cast<std::size_t>(x) *
                             static_cast<std::size_t>(dimension.second) +
                         static_cast<std::size_t>(y);
      container.at(index).getLight().action(action);
    }
  }
}

std::size_t Grid::indexOf(const Coordinate &coordinate) const {
  const int x = coordinate.getX();
  const int y = coordinate.getY();
  if (x < 0 || x >= dimension.first || y < 0 || y >= dimension.second) {
    throw std::out_of_range("Coordinate is outside the grid");
  }

  return static_cast<std::size_t>(x) *
             static_cast<std::size_t>(dimension.second) +
         static_cast<std::size_t>(y);
}
