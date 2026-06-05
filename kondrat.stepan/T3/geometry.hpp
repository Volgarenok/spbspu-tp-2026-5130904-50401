#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <vector>

namespace kondrat
{
  struct Point
  {
    int x;
    int y;
  };

  struct Polygon
  {
    std::vector< Point > points;
  };

  bool operator==(const Point & lhs, const Point & rhs);
  bool operator==(const Polygon & lhs, const Polygon & rhs);

  double getArea(const Polygon & polygon);
  bool isRectangle(const Polygon & polygon);
  bool areIntersected(const Polygon & lhs, const Polygon & rhs);
}

#endif
