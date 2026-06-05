#include <cstddef>
#include <limits>

#include "io.hpp"

namespace kondrat
{
  IOguard::IOguard(std::basic_ios< char > & s):
    s_(s),
    width_(s.width()),
    precision_(s.precision()),
    fmt_(s.flags()),
    fill_(s.fill())
  {}

  IOguard::~IOguard()
  {
    s_.width(width_);
    s_.precision(precision_);
    s_.flags(fmt_);
    s_.fill(fill_);
  }

  std::istream & operator>>(std::istream & in, DelimiterIO && dest)
  {
    std::istream::sentry sentry(in);
    if (!sentry)
    {
      return in;
    }

    char c = '\0';
    in >> c;
    if (in && c != dest.exp)
    {
      in.setstate(std::ios::failbit);
    }
    return in;
  }

  std::istream & operator>>(std::istream & in, Point & dest)
  {
    std::istream::sentry sentry(in);
    if (!sentry)
    {
      return in;
    }

    IOguard guard(in);
    Point input{ 0, 0 };
    in >> DelimiterIO{ '(' } >> input.x >> DelimiterIO{ ';' } >> input.y >> DelimiterIO{ ')' };
    if (in)
    {
      dest = input;
    }
    return in;
  }

  void readPoints(std::istream & in, std::vector< Point > & points, size_t count)
  {
    if (count == 0)
    {
      return;
    }

    Point point{ 0, 0 };
    if (!(in >> point))
    {
      in.setstate(std::ios::failbit);
      return;
    }

    points.push_back(point);
    readPoints(in, points, count - 1);
  }

  std::istream & operator>>(std::istream & in, Polygon & dest)
  {
    std::istream::sentry sentry(in);
    if (!sentry)
    {
      return in;
    }

    IOguard guard(in);
    size_t count = 0;
    in >> count;
    if (!in || count < 3)
    {
      in.setstate(std::ios::failbit);
      return in;
    }

    Polygon input{};
    input.points.reserve(count);
    readPoints(in, input.points, count);

    if (in && input.points.size() == count)
    {
      dest = input;
    }
    else
    {
      in.setstate(std::ios::failbit);
    }
    return in;
  }

  void readData(std::istream & in, std::vector< Polygon > & polygons)
  {
    if (in.eof())
    {
      return;
    }

    Polygon polygon{};
    if (in >> polygon)
    {
      polygons.push_back(polygon);
      readData(in, polygons);
      return;
    }

    if (in.eof())
    {
      return;
    }

    in.clear();
    in.ignore(std::numeric_limits< std::streamsize >::max(), '\n');
    readData(in, polygons);
  }
}
