#ifndef COORDINATE_INCLUDED
#define COORDINATE_INCLUDED

class Coordinate {
public:
  Coordinate();
  Coordinate(int, int);

  int getX() const;
  int getY() const;
  // bool operator==(const Coordinate &) const;

  bool operator==(const Coordinate &rhs) const {
    return getX() == rhs.getX() && getY() == rhs.getY();
  }
  bool operator!=(const Coordinate &rhs) const { return !(*this == rhs); }

private:
  int x = 0;
  int y = 0;
};

#endif