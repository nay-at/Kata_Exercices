#ifndef GRID_INCLUDED
#define GRID_INCLUDED

#include "../Case/Case.hpp"
#include "../Coordinate/Coordinate.hpp"
#include "../Light/Light.hpp"
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

class Grid {
public:
  using LightFactory = std::function<std::unique_ptr<Light>()>;

  Grid(
      int height, int width,
      LightFactory lightFactory = [] { return std::make_unique<Light>(); });
  Grid(
      int square,
      LightFactory lightFactory = [] { return std::make_unique<Light>(); });
  ~Grid() = default;

  std::pair<int, int> sizeDimension() const;
  int countOn() const;
  int lightValueAt(const Coordinate &coordinate) const;
  void action(const Coordinate &begin, const Coordinate &end,
              LightAction action);

private:
  std::vector<Case> container;
  std::pair<int, int> dimension;

  std::size_t indexOf(const Coordinate &coordinate) const;
};

#endif