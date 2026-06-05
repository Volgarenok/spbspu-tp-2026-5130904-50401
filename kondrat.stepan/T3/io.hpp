#ifndef IO_HPP
#define IO_HPP

#include <ios>
#include <istream>
#include <vector>

#include "geometry.hpp"

namespace kondrat
{
  struct DelimiterIO
  {
    char exp;
  };

  class IOguard
  {
  public:
    explicit IOguard(std::basic_ios< char > & s);
    ~IOguard();

  private:
    std::basic_ios< char > & s_;
    std::streamsize width_;
    std::streamsize precision_;
    std::basic_ios< char >::fmtflags fmt_;
    char fill_;
  };

  std::istream & operator>>(std::istream & in, DelimiterIO && dest);
  std::istream & operator>>(std::istream & in, Point & dest);
  std::istream & operator>>(std::istream & in, Polygon & dest);

  void readData(std::istream & in, std::vector< Polygon > & polygons);
}

#endif
