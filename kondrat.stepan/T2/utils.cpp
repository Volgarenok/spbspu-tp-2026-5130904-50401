#include <iostream>
#include <iomanip>
#include <sstream>

#include "utils.hpp"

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

    char c = '0';
    in >> c;

    if (in && c != dest.exp)
    {
      in.setstate(std::ios::failbit);
    }

    return in;
  }

  std::istream & operator>>(std::istream & in, LabelIO && dest)
  {
    std::istream::sentry sentry(in);
    if (!sentry)
    {
      return in;
    }

    std::string label;
    in >> label;

    if (in && label != dest.exp)
    {
      in.setstate(std::ios::failbit);
    }

    return in;
  }

  std::istream & operator>>(std::istream & in, DoubleLitIO && dest)
  {
    std::istream::sentry sentry(in);
    if (!sentry)
    {
      return in;
    }

    double value = 0.0;
    char suffix = '0';

    in >> value >> suffix;

    if (!in || (suffix != 'd' && suffix != 'D'))
    {
      in.setstate(std::ios::failbit);
      return in;
    }

    dest.ref = value;
    return in;
  }

  std::istream & operator>>(std::istream & in, UllHexIO && dest)
  {
    std::istream::sentry sentry(in);
    if (!sentry)
    {
      return in;
    }

    std::string token;
    in >> token;

    if (!in)
    {
      return in;
    }

    if (token.size() < 3)
    {
      in.setstate(std::ios::failbit);
      return in;
    }

    if (token[0] != '0' || (token[1] != 'x' && token[1] != 'X'))
    {
      in.setstate(std::ios::failbit);
      return in;
    }

    if (token[token.size() - 1] != ':')
    {
      in.setstate(std::ios::failbit);
      return in;
    }

    token.pop_back();

    unsigned long long value = 0;

    for (size_t i = 2; i < token.size(); ++i)
    {
      char c = token[i];
      unsigned digit = 0;

      if (c >= '0' && c <= '9')
      {
        digit = c - '0';
      }
      else if (c >= 'a' && c <= 'f')
      {
        digit = c - 'a' + 10;
      }
      else if (c >= 'A' && c <= 'F')
      {
        digit = c - 'A' + 10;
      }
      else
      {
        in.setstate(std::ios::failbit);
        return in;
      }

      value = value * 16 + digit;
    }

    dest.ref = value;
    return in;
  }

  std::istream & operator>>(std::istream & in, StringIO && dest)
  {
    std::istream::sentry sentry(in);
    if (!sentry)
    {
      return in;
    }

    return std::getline(in >> DelimiterIO{ '"' }, dest.ref, '"');
  }

  std::istream & operator>>(std::istream & in, DataStruct & dest)
  {
    std::istream::sentry sentry(in);
    if (!sentry)
    {
      return in;
    }

    DataStruct input{};
    bool gotKey1 = false;
    bool gotKey2 = false;
    bool gotKey3 = false;

    in >> DelimiterIO{ '(' } >> DelimiterIO{ ':' };

    while (in)
    {
      in >> std::ws;

      if (in.peek() == ')')
      {
        break;
      }
      std::string key;
      in >> key;

      if (!in)
      {
        return in;
      }

      if (key == "key1")
      {
        in >> DoubleLitIO{ input.key1 } >> DelimiterIO{ ':' };
        gotKey1 = true;
      }
      else if (key == "key2")
      {
        in >> UllHexIO{ input.key2 };
        gotKey2 = true;
      }
      else if (key == "key3")
      {
        in >> StringIO{ input.key3 } >> DelimiterIO{ ':' };
        gotKey3 = true;
      }
      else
      {
        in.setstate(std::ios::failbit);
        return in;
      }
    }

    in >> DelimiterIO{ ')' };

    if (in && gotKey1 && gotKey2 && gotKey3)
    {
      dest = input;
    }
    else
    {
      in.setstate(std::ios::failbit);
    }

    return in;
  }

  std::ostream & operator<<(std::ostream & out, const DataStruct & dest)
  {
    std::ostream::sentry sentry(out);
    if (!sentry)
    {
      return out;
    }

    IOguard guard(out);

    out << "(:";
    out << "key1 " << std::fixed << std::setprecision(1) << dest.key1 << "d:";
    out << "key2 0x" << std::hex << std::uppercase << dest.key2 << ":";
    out << "key3 \"" << dest.key3 << "\":)";

    return out;
  }

  bool compareData(const DataStruct & lhs, const DataStruct & rhs)
  {
    if (lhs.key1 != rhs.key1)
    {
      return lhs.key1 < rhs.key1;
    }

    if (lhs.key2 != rhs.key2)
    {
      return lhs.key2 < rhs.key2;
    }

    return lhs.key3.size() < rhs.key3.size();
  }
}
