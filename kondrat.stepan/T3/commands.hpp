#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include <iosfwd>
#include <vector>

#include "geometry.hpp"

namespace kondrat
{
  struct Command
  {
    static std::vector< Polygon > * polygons;
  };

  void area(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons);
  void max(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons);
  void min(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons);
  void count(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons);
  void rects(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons);
  void intersections(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons);

  std::istream & operator>>(std::istream & in, Command & command);
}

#endif
