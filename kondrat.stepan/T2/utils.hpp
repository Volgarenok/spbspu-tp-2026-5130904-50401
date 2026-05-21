#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <iostream>

namespace kondrat
{
  struct DataStruct
  {
    double key1;
    unsigned long long key2;
    std::string key3;
  };

  struct DelimiterIO
  {
    char exp;
  };

  struct LabelIO
  {
    std::string exp;
  };

  struct DoubleLitIO
  {
    double & ref;
  };

  struct UllHexIO
  {
    unsigned long long & ref;
  };

  struct StringIO
  {
    std::string & ref;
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
  std::istream & operator>>(std::istream & in, LabelIO && dest);
  std::istream & operator>>(std::istream & in, DoubleLitIO && dest);
  std::istream & operator>>(std::istream & in, UllHexIO && dest);
  std::istream & operator>>(std::istream & in, StringIO && dest);
  std::istream & operator>>(std::istream & in, DataStruct & dest);

  std::ostream & operator<<(std::ostream & out, const DataStruct & dest);

  bool compareData(const DataStruct & lhs, const DataStruct & rhs);
}

#endif
