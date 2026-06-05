#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>

#include "commands.hpp"
#include "io.hpp"

int main(int argc, char ** argv)
{
  if (argc != 2)
  {
    std::cerr << "Invalid arguments\n";
    return 1;
  }

  std::ifstream input(argv[1]);
  if (!input)
  {
    std::cerr << "Cannot open file\n";
    return 1;
  }

  std::vector< kondrat::Polygon > polygons;
  kondrat::readData(input, polygons);

  kondrat::Command::polygons = &polygons;

  std::vector< kondrat::Command > commands;
  using iit_t = std::istream_iterator< kondrat::Command >;
  std::copy(iit_t{ std::cin }, iit_t{}, std::back_inserter(commands));

  return 0;
}
