#ifndef GRID_INCLUDED
#define GRID_INCLUDED

#include "../Case/Case.hpp"
#include "../Coordinate/Coordinate.hpp"
#include "../Light/Light.hpp"
#include <utility>
#include <vector>
class Logger;

class Grid {
public:
  enum class LightKind { Normal, Brightness };

  Grid(int, int, LightKind lightKind = LightKind::Normal);
  Grid(int, LightKind lightKind = LightKind::Normal);
  virtual ~Grid() {};
  Grid(Logger &);

  std::vector<Case> container;
  std::pair<int, int> sizeDimension();
  int countOn();
  void action(Coordinate, Coordinate, int);
  int countBrightness();

private:
  Logger &logger;
  std::pair<int, int> dimension;
};

#endif