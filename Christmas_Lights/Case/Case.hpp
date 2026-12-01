#ifndef CASE_INCLUDED
#define CASE_INCLUDED

#include "../Coordinate/Coordinate.hpp"
#include "../Light/Light.hpp"
#include "../LightBrightness/LightBrightness.hpp"
class Logger;

class Case {
public:
  Case();
  Case(Coordinate *);
  Case(Coordinate *, Light *);
  virtual ~Case() {};

  Coordinate &getCoordinate() const;
  Light &getLight() const;

private:
  Logger &logger;
  Coordinate *coord;
  Light *light;
};

#endif