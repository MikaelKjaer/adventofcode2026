//
// Created by mhk on 01.12.2025.
//

import std;
import utility;

namespace
{
  enum class waypoint : std::size_t
  {
    red,
    orange,
    yellow,
    green,
    blue,
    violet
  };

  using pattern_t = std::map<std::size_t, std::array<std::size_t, 6uz>>;
  using program_t = std::vector<waypoint>;

  const pattern_t waypoints{
    { std::to_underlying(waypoint::red),    { 6uz, 1uz, 2uz, 3uz, 4uz, 5uz }},
    { std::to_underlying(waypoint::orange), { 5uz, 6uz, 1uz, 2uz, 3uz, 4uz }},
    { std::to_underlying(waypoint::yellow), { 4uz, 5uz, 6uz, 1uz, 2uz, 3uz }},
    { std::to_underlying(waypoint::green),  { 3uz, 4uz, 5uz, 6uz, 1uz, 2uz }},
    { std::to_underlying(waypoint::blue),   { 2uz, 3uz, 4uz, 5uz, 6uz, 1uz }},
    { std::to_underlying(waypoint::violet), { 1uz, 2uz, 3uz, 4uz, 5uz, 6uz }},
  };

  program_t parse(const aoc::utility::input_t& input)
  {
    program_t program;
    for (const auto& line : input)
    {
      program.reserve(line.size());
      for (const auto& c : line)
      {
        if (c == 'r')
        {
          program.emplace_back(waypoint::red);
        }
        else if (c == 'o')
        {
          program.emplace_back(waypoint::orange);
        }
        else if (c == 'y')
        {
          program.emplace_back(waypoint::yellow);
        }
        else if (c == 'g')
        {
          program.emplace_back(waypoint::green);
        }
        else if (c == 'b')
        {
          program.emplace_back(waypoint::blue);
        }
        else if (c == 'v')
        {
          program.emplace_back(waypoint::violet);
        }
      }
    }
    program.shrink_to_fit();
    return program;
  }

  std::size_t part_one(const program_t& program)
  {
    auto distance = 0uz;
    auto last_point = std::to_underlying(waypoint::red);
    for (const auto pt : program)
    {
      const auto point = std::to_underlying(pt);
      auto& distances = waypoints.at(last_point);
      distance += distances[point];
      last_point = point;
    }
    return distance;
  }

  std::size_t part_two(const program_t& program)
  {
    auto distance = 0uz;

    program_t reds;
    program_t oranges;
    program_t yellows;
    program_t greens;
    program_t blues;
    program_t violets;

    for (auto& pt : program)
    {
      if (pt == waypoint::red)
      {
        reds.emplace_back(waypoint::red);
      }
      else if (pt == waypoint::orange)
      {
        oranges.emplace_back(waypoint::orange);
      }
      else if (pt == waypoint::yellow)
      {
        yellows.emplace_back(waypoint::yellow);
      }
      else if (pt == waypoint::green)
      {
        greens.emplace_back(waypoint::green);
      }
      else if (pt == waypoint::blue)
      {
        blues.emplace_back(waypoint::blue);
      }
      else if (pt == waypoint::violet)
      {
        violets.emplace_back(waypoint::violet);
      }
    }

    std::list waypoint_list{ waypoint::red, waypoint::orange, waypoint::yellow, waypoint::green, waypoint::blue, waypoint::violet };
    auto last_point = waypoint::red;
    while (not waypoint_list.empty())
    {
      if (last_point == waypoint::red)
      {
        distance += (reds.size() * 6uz);
      }
      else if (last_point == waypoint::orange)
      {
        distance += (oranges.size() - 1uz) * 6uz;
      }
      else if (last_point == waypoint::yellow)
      {
        distance += (yellows.size() - 1uz) * 6uz;
      }
      else if (last_point == waypoint::green)
      {
        distance += (greens.size() - 1uz) * 6uz;
      }
      else if (last_point == waypoint::blue)
      {
        distance += (blues.size() - 1uz) * 6uz;
      }
      else if (last_point == waypoint::violet)
      {
        distance += (violets.size() - 1uz) * 6uz;
      }
      std::erase_if(waypoint_list, [last_point](const waypoint& p){ return p == last_point; });

      if (not waypoint_list.empty())
      {
        auto next = last_point;
        auto longest_distance = 0uz;
        auto& last_point_distances = waypoints.at(std::to_underlying(last_point));
        for (std::size_t i = 0; i < last_point_distances.size(); ++i)
        {
          if (last_point_distances[i] > longest_distance and std::ranges::contains(waypoint_list, static_cast<waypoint>(i)))
          {
            longest_distance = last_point_distances[i];
            next = static_cast<waypoint>(i);
          }
        }

        last_point = next;
        distance += longest_distance;
      }
    }

    return distance;
  }
}

int main(int, char *[])
{
  try
  {
    auto input = aoc::utility::read_file("day02.txt");
    auto program = parse(input);

    aoc::utility::run_part(1, part_one, program);
    aoc::utility::run_part(2, part_two, program);
  }
  catch (const std::exception &e)
  {
    std::println("{}", e.what());
    return -1;
  }
  return 0;
}
