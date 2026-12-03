//
// Created by mhk on 01.12.2025.
//

import std;
import utility;

namespace
{
  std::size_t part_one(const aoc::utility::input_t& forest)
  {
    auto squares = 0uz;

    const auto max_y = forest.size();
    for (auto y = 0uz; y < max_y; ++y)
    {
      const auto& line = forest[y];
      const auto max_x = line.size();
      for (auto x = 0uz; x < max_x; ++x)
      {
        if (line[x] == '.')
        {
          continue;
        }

        if (x + 1uz < max_x)
        {
          for (auto step = 1uz, i = x + 1uz; i < max_x; ++i, ++step)
          {
            if (line[i] == '.')
            {
              continue;
            }
            if (y + step < max_y)
            {
              if (forest[y + step][x] == '#' and forest[y + step][i] == '#')
              {
                ++squares;
              }
            }
          }
        }
      }
    }

    return squares;
  }

  std::size_t part_two(const aoc::utility::input_t& forest)
  {
    auto squares = 0uz;

    const auto max_y = forest.size();
    for (auto y = 0uz; y < max_y; ++y)
    {
      const auto& line = forest[y];
      const auto max_x = line.size();
      for (auto x = 0uz; x < max_x; ++x)
      {
        if (line[x] == '.')
        {
          continue;
        }

        if (x + 1uz < max_x)
        {
          for (auto step = 1uz, i = x + 1uz; i < max_x; ++i, ++step)
          {
            if (line[i] == '.')
            {
              continue;
            }
            if (y + step < max_y)
            {
              if (forest[y + step][x] == '#' and forest[y + step][i] == '#')
              {
                ++squares;
              }
            }
          }
        }
      }
    }

    return squares;
  }
}

int main(int, char *[])
{
  try
  {
    auto input = aoc::utility::read_file("day03.txt");
    input = { "#######", "#######", "#######", "#######", "#######", "#######", "#######" };
    aoc::utility::run_part(1, part_one, input);
    aoc::utility::run_part(2, part_two, input);
  }
  catch (const std::exception &e)
  {
    std::println("{}", e.what());
    return -1;
  }
  return 0;
}
