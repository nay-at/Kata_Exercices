#ifndef COORDINATE_INCLUDED
#define COORDINATE_INCLUDED

class Logger;

class Coordinate {
public:
  Coordinate();
  Coordinate(int, int);
  virtual ~Coordinate() {};

  int getX() const;
  int getY() const;
  // bool operator==(const Coordinate &) const;

  bool operator==(const Coordinate &rhs) const {
    return getX() == rhs.getX() && getY() == rhs.getY();
  }
  bool operator!=(const Coordinate &rhs) const { return !(*this == rhs); }

private:
  Logger &logger;
  int x, y;
};

#endif