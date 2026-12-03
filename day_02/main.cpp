#include <cstddef>
#include <flat_map>
#include <print>
#include <ranges>
#include <string_view>

namespace {

constexpr char text[] = {
#embed "input.txt" suffix(, '\0') if_empty('\0')
};
constexpr std::string_view input{text};

constexpr std::size_t run_program(std::string_view program) {
  static constexpr std::string_view pattern = "roygbv";

  std::flat_map<char, std::size_t> positions;
  for (const auto [pos, ch] : std::views::enumerate(pattern)) {
    positions[ch] = pos + 1;
  }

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
    const std::size_t next_position = positions[ch];
    distance_traveled += get_distance(next_position, current_position);
    current_position = next_position;
  }

  return distance_traveled;
}

} // namespace

int main() {
  constexpr std::size_t distance = run_program(input);

  std::println("Part 1: {}", distance);

  return 0;
}
