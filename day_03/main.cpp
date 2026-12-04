#include <algorithm>
#include <cstddef>
#include <iterator>
#include <print>
#include <ranges>
#include <string_view>
#include <vector>

namespace {

constexpr char text[]{
#embed "input_small_2.txt" suffix(, '\0') if_empty('\0')
};
constexpr std::string_view input{text};

std::vector<std::size_t> find_all(char target, std::string_view line) {
  std::vector<std::size_t> result;
  std::size_t position = line.find('#', 0);
  while (position != std::string::npos) {
    result.push_back(position);
    position = line.find('#', position + 1);
  }
  return result;
}

std::size_t factorial(std::size_t n) {
  std::size_t result = 1;
  for (std::size_t i = 2; i <= n; ++i) {
    result *= i;
  }
  return result;
}

std::size_t pair_count(std::size_t value_count) {
  if (value_count < 2) {
    return 0;
  }
  if (value_count == 2) {
    return 1;
  }
  return factorial(value_count) / (2 * factorial(value_count - 2));
}

} // namespace

int main(int argc, char *argv[]) {
  std::vector<std::vector<std::size_t>> points;
  for (std::string_view line : std::views::split(input, '\n') |
                                   std::views::transform([](auto subrange) {
                                     return std::string_view{subrange.begin(),
                                                             subrange.end()};
                                   })) {
    std::vector<std::size_t> trees = find_all('#', line);
    if (!trees.empty()) {
      points.push_back(std::move(trees));
    }
  }

  std::size_t count = 0;
  for (std::size_t i = 0; i < points.size(); ++i) {
    for (std::size_t j = i + 1; j < points.size(); ++j) {
      std::vector<std::size_t> common_trees;
      std::ranges::set_intersection(points[i], points[j],
                                    std::back_inserter(common_trees));
      count += pair_count(common_trees.size());
    }
  }

  std::println("Part 1: {}", count);

  return 0;
}
