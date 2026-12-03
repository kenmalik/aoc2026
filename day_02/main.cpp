#include <algorithm>
#include <cstddef>
#include <flat_map>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

constexpr char text[] = {
#embed "input.txt" suffix(, '\0') if_empty('\0')
};
constexpr std::string_view input{text};

constexpr std::string_view pattern = "roygbv";

consteval std::flat_map<char, std::size_t> make_position_map() {
  std::flat_map<char, std::size_t> positions;
  for (const auto [pos, ch] : std::views::enumerate(pattern)) {
    positions[ch] = pos + 1;
  }
  return positions;
}

consteval std::size_t run_program(std::string_view program) {
  const std::flat_map<char, std::size_t> positions = make_position_map();

  auto get_distance = [](std::size_t next, std::size_t current) {
    if (next < current) {
      return pattern.size() - current + next;
    } else if (next > current) {
      return next - current;
    } else {
      return pattern.size();
    }
  };

  std::size_t current_position = 1;
  std::size_t distance_traveled = 0;
  for (const char ch : program) {
    const std::size_t next_position = positions.at(ch);
    distance_traveled += get_distance(next_position, current_position);
    current_position = next_position;
  }

  return distance_traveled;
}

consteval std::string rearrange_program(std::string_view program) {
  const std::flat_map<char, std::size_t> positions = make_position_map();

  std::flat_map<char, std::size_t> counts;
  for (const char ch : program) {
    counts.try_emplace(ch, 0);
    ++counts[ch];
  }

  // Pattern to maximize distance is [lowest] [descending]
  std::vector<std::pair<char, std::size_t>> count_pairs(counts.begin(),
                                                        counts.end());
  std::ranges::sort(count_pairs, [&positions](const auto &a, const auto &b) {
    return positions.at(a.first) < positions.at(b.first);
  });
  std::sort(count_pairs.begin() + 1, count_pairs.end(),
            [&positions](const auto &a, const auto &b) {
              return positions.at(a.first) > positions.at(b.first);
            });

  std::string result = "";
  for (auto [ch, count] : count_pairs) {
    result += std::string(count, ch);
  }
  return result;
}

} // namespace

int main() {
  constexpr std::size_t distance = run_program(input);
  std::println("Part 1: {}", distance);

  constexpr std::size_t rearranged_distance =
      run_program(rearrange_program(input));
  std::println("Part 2: {}", rearranged_distance);

  return 0;
}
