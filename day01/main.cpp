//
// Created by mhk on 01.12.2025.
//

import std;
import utility;

namespace
{
  struct occurences_t
  {
    constexpr occurences_t() :
      id{}, count{}
    {}

    constexpr occurences_t(std::size_t id_, std::size_t count_) :
      id{id_}, count{count_}
    {}

    std::size_t id;
    std::size_t count;
  };

  std::vector<std::size_t> parse(const aoc::utility::input_t& input)
  {
    std::vector<std::size_t> entries;
    for (const auto& line : input)
    {
      auto number = 0uz;
      std::from_chars(line.data(), line.data() + line.size(), number);
      entries.emplace_back(number);
    }
    return entries;
  }

  std::size_t part_one(const std::vector<occurences_t>& occurences)
  {
    return occurences[0].id * occurences[1].id * occurences[2].id;
  }

  std::size_t part_two(const std::vector<occurences_t>& occurences)
  {
    auto end = occurences.end();
    const auto last = end - 1uz;
    const auto second_last = end - 2uz;
    const auto third_last = end - 3uz;
    return (last->id) * (second_last->id) * (third_last->id);
  }
}

int main(int, char *[])
{
  try
  {
    auto input = aoc::utility::read_file("day01.txt");
    auto entries = parse(input);

    std::unordered_map<std::size_t, std::size_t> map;
    for (const auto& entry : entries)
    {
      map[entry]++;
    }
    std::vector<occurences_t> occurences;
    for (const auto& [id, count] : map)
    {
      occurences.emplace_back(id, count);
    }
    std::ranges::sort(occurences, [](const auto& lhs, const auto& rhs){ return lhs.count > rhs.count; });

    aoc::utility::run_part(1, part_one, occurences);
    aoc::utility::run_part(2, part_two, occurences);
  }
  catch (const std::exception &e)
  {
    std::println("{}", e.what());
    return -1;
  }
  return 0;
}
