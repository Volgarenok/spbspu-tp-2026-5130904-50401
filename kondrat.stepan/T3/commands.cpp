#include <algorithm>
#include <cstddef>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <map>
#include <numeric>
#include <stdexcept>
#include <string>

#include "commands.hpp"
#include "io.hpp"

namespace kondrat
{
  using namespace std::placeholders;

  std::vector< Polygon > * Command::polygons = nullptr;

  bool hasEvenVertexes(const Polygon & polygon)
  {
    return polygon.points.size() % 2 == 0;
  }

  bool hasOddVertexes(const Polygon & polygon)
  {
    return polygon.points.size() % 2 != 0;
  }

  bool hasAmountOfVertexes(const Polygon & polygon, size_t amount)
  {
    return polygon.points.size() == amount;
  }

  bool areaLess(const Polygon & lhs, const Polygon & rhs)
  {
    return getArea(lhs) < getArea(rhs);
  }

  bool vertexesLess(const Polygon & lhs, const Polygon & rhs)
  {
    return lhs.points.size() < rhs.points.size();
  }

  double getAreaSum(const std::vector< Polygon > & polygons)
  {
    std::vector< double > areas(polygons.size());
    std::transform(polygons.begin(), polygons.end(), areas.begin(), getArea);
    return std::accumulate(areas.begin(), areas.end(), 0.0);
  }

  size_t parseVertexesAmount(const std::string & param)
  {
    size_t position = 0;
    const size_t amount = std::stoull(param, &position);
    if (position != param.size() || amount < 3)
    {
      throw std::invalid_argument("invalid vertexes amount");
    }
    return amount;
  }

  void printArea(std::ostream & out, double value)
  {
    out << std::fixed << std::setprecision(1) << value << '\n';
  }

  void area(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons)
  {
    std::string param;
    if (!(in >> param))
    {
      throw std::invalid_argument("missing area parameter");
    }

    if (param == "MEAN")
    {
      if (polygons.empty())
      {
        throw std::invalid_argument("empty polygons");
      }
      printArea(out, getAreaSum(polygons) / polygons.size());
      return;
    }

    std::vector< Polygon > filtered;
    if (param == "EVEN")
    {
      std::copy_if(polygons.begin(), polygons.end(), std::back_inserter(filtered), hasEvenVertexes);
    }
    else if (param == "ODD")
    {
      std::copy_if(polygons.begin(), polygons.end(), std::back_inserter(filtered), hasOddVertexes);
    }
    else
    {
      std::copy_if(polygons.begin(), polygons.end(), std::back_inserter(filtered),
                  std::bind(hasAmountOfVertexes, _1, parseVertexesAmount(param)));
    }

    printArea(out, getAreaSum(filtered));
  }

  void max(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons)
  {
    if (polygons.empty())
    {
      throw std::invalid_argument("empty polygons");
    }

    std::string param;
    if (!(in >> param))
    {
      throw std::invalid_argument("missing max parameter");
    }

    if (param == "AREA")
    {
      const std::vector< Polygon >::const_iterator it = std::max_element(polygons.begin(), polygons.end(), areaLess);
      printArea(out, getArea(*it));
    }
    else if (param == "VERTEXES")
    {
      const std::vector< Polygon >::const_iterator it = std::max_element(polygons.begin(), polygons.end(), vertexesLess);
      out << it->points.size() << '\n';
    }
    else
    {
      throw std::invalid_argument("invalid max parameter");
    }
  }

  void min(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons)
  {
    if (polygons.empty())
    {
      throw std::invalid_argument("empty polygons");
    }

    std::string param;
    if (!(in >> param))
    {
      throw std::invalid_argument("missing min parameter");
    }

    if (param == "AREA")
    {
      const std::vector< Polygon >::const_iterator it = std::min_element(polygons.begin(), polygons.end(), areaLess);
      printArea(out, getArea(*it));
    }
    else if (param == "VERTEXES")
    {
      const std::vector< Polygon >::const_iterator it = std::min_element(polygons.begin(), polygons.end(), vertexesLess);
      out << it->points.size() << '\n';
    }
    else
    {
      throw std::invalid_argument("invalid min parameter");
    }
  }

  void count(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons)
  {
    std::string param;
    if (!(in >> param))
    {
      throw std::invalid_argument("missing count parameter");
    }

    size_t result = 0;
    if (param == "EVEN")
    {
      result = std::count_if(polygons.begin(), polygons.end(), hasEvenVertexes);
    }
    else if (param == "ODD")
    {
      result = std::count_if(polygons.begin(), polygons.end(), hasOddVertexes);
    }
    else
    {
      result = std::count_if(polygons.begin(), polygons.end(),
                            std::bind(hasAmountOfVertexes, _1, parseVertexesAmount(param)));
    }
    out << result << '\n';
  }

  void rects(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons)
  {
    (void) in;
    out << std::count_if(polygons.begin(), polygons.end(), isRectangle) << '\n';
  }

  void intersections(std::istream & in, std::ostream & out, const std::vector< Polygon > & polygons)
  {
    Polygon polygon{};
    if (!(in >> polygon))
    {
      throw std::invalid_argument("invalid polygon");
    }

    out << std::count_if(polygons.begin(), polygons.end(),
                        std::bind(areIntersected, _1, std::cref(polygon)))
                        << '\n';
  }

  std::istream & operator>>(std::istream & in, Command &)
  {
    std::istream::sentry sentry(in);
    if (!sentry)
    {
      return in;
    }

    std::string command;
    if (!(in >> command))
    {
      return in;
    }

    using command_t = void (*)(std::istream &, std::ostream &, const std::vector< Polygon > &);
    static const std::map< std::string, command_t > commands
    {
      { "AREA", area },
      { "MAX", max },
      { "MIN", min },
      { "COUNT", count },
      { "RECTS", rects },
      { "INTERSECTIONS", intersections }
    };

    try
    {
      commands.at(command)(in, std::cout, *Command::polygons);
    }
    catch (...)
    {
      std::cout << "<INVALID COMMAND>" << '\n';
      in.clear();
      in.ignore(std::numeric_limits< std::streamsize >::max(), '\n');
    }
    return in;
  }
}
