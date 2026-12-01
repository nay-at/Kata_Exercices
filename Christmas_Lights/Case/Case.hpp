#ifndef CASE_INCLUDED
#define CASE_INCLUDED

#include "../Coordinate/Coordinate.hpp"
#include "../Light/Light.hpp"
#include <memory>

class Case {
public:
  Case();
  explicit Case(Coordinate coordinate);
  Case(Coordinate coordinate, std::unique_ptr<Light> light);
  ~Case() = default;
  Case(const Case &) = delete;
  Case &operator=(const Case &) = delete;
  Case(Case &&) noexcept = default;
  Case &operator=(Case &&) noexcept = default;

  Coordinate &getCoordinate();
  const Coordinate &getCoordinate() const;
  Light &getLight();
  const Light &getLight() const;

private:
  Coordinate coordinate;
  std::unique_ptr<Light> light;
};

#endif