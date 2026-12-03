//
// Created by mhk on 01.12.2025.
//

import std;
import utility;

namespace
{
  using point = aoc::utility::point2d<std::uint64_t>;

  struct square
  {
    constexpr square(const point::base_t x1, const point::base_t y1, const point::base_t x2, const point::base_t y2, const point::base_t x3, const point::base_t y3, const point::base_t x4, const point::base_t y4) :
      p1{ x1, y1}, p2{x2, y2}, p3{ x3, y3 }, p4{ x4, y4 }
    {}

    constexpr bool operator==(const square& other) const = default;
    constexpr std::strong_ordering operator<=>(const square& other) const = default;

    point p1;
    point p2;
    point p3;
    point p4;
  };

  struct square_hash
  {
    std::size_t operator()(const square& sq) const noexcept
    {
      std::size_t value = std::hash<point::base_t>{}(sq.p1.x);
      aoc::utility::hash_combine(value, std::hash<point::base_t>{}(sq.p1.y));
      aoc::utility::hash_combine(value, std::hash<point::base_t>{}(sq.p2.x));
      aoc::utility::hash_combine(value, std::hash<point::base_t>{}(sq.p2.y));
      aoc::utility::hash_combine(value, std::hash<point::base_t>{}(sq.p3.x));
      aoc::utility::hash_combine(value, std::hash<point::base_t>{}(sq.p3.y));
      aoc::utility::hash_combine(value, std::hash<point::base_t>{}(sq.p4.x));
      aoc::utility::hash_combine(value, std::hash<point::base_t>{}(sq.p4.y));
      return value;
    }
  };

  using found_squares_t = std::unordered_set<square, square_hash>;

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

  void handle_square(found_squares_t& found_squares, const square& sq)
  {
    if (not found_squares.contains(sq))
    {
      found_squares.insert(sq);
    }
  }

  std::size_t part_two(const aoc::utility::input_t& forest)
  {
    found_squares_t found_squares;

    const auto max_y = forest.size();
    for (auto y = 0uz; y < max_y; ++y)
    {
      const auto& line = forest[y];
      const auto max_x = line.size() - 1uz;
      for (auto x = 0uz; x < max_x; ++x)
      {
        if (line[x] == '.')
        {
          continue;
        }

        if (x + 1uz < max_x)
        {
          for (auto step_x = 1uz, x2 = x + 1uz; x2 < max_x; ++x2, ++step_x)
          {
            for (auto step_y = 0uz, y2 = y; y2 < max_y; ++y2, ++step_y)
            {
              if (forest[y2][x2] == '#')
              {
                const auto x3 = x2 - step_y;
                const auto y3 = y2 + step_x;
                const auto y4 = x - step_x;
                const auto x4 = y + step_y;
                if (x3 >= max_y or //x3
                    y3 >= max_y or  //y3
                    x4 >= max_y or //x4
                    y4 >= max_y ) //y4
                {
                  continue;
                }
                if (forest[y3][x3] == '#' and forest[y4][x4] == '#')
                {
                  handle_square(found_squares, square{x, y, x2, y2, x3, y3, x4, y4});
                }
              }
            }
          }
        }
      }
    }

    return found_squares.size();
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
