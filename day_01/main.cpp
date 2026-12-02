#include <algorithm>
#include <array>
#include <charconv>
#include <concepts>
#include <flat_map>
#include <functional>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

namespace {

constexpr char text[] = {
#embed "input.txt" suffix(, '\0') if_empty('\0')
};
constexpr std::string_view input{text};

template <std::integral T> constexpr T to(std::string_view str) {
  T result;
  auto [pointer, error] = std::from_chars(str.begin(), str.end(), result);
  if (error != std::errc{} || pointer != str.end()) {
    throw std::invalid_argument{"bad input"};
  }
  return result;
}

template <std::size_t N, typename Compare = std::greater<>, typename T>
  requires std::ranges::input_range<T> &&
           std::same_as<int, std::ranges::range_value_t<T>>
constexpr std::array<int, N> top(T &&values) {
  std::flat_map<int, std::size_t> counts;
  for (int value : values) {
    counts.try_emplace(value, 0);
    ++counts[value];
  }

  std::vector<std::pair<int, std::size_t>> pairs(counts.begin(), counts.end());
  std::ranges::sort(pairs, [](const auto &a, const auto &b) {
    return Compare{}(a.second, b.second);
  });

  std::array<int, N> top;
  std::ranges::copy(
      pairs | std::views::take(N) |
          std::views::transform([](const auto &pair) { return pair.first; }),
      top.begin());

  return top;
}

} // namespace

int main() {
  constexpr std::size_t N = 3;

  auto get_int_view = [] consteval {
    return std::views::split(input, '\n') |
           std::views::transform([](const auto line) {
             return std::string_view{line.begin(), line.end()};
           }) |
           std::views::transform(to<int>);
  };

  static constexpr std::array<int, N> top_N = top<N>(get_int_view());
  static constexpr std::array<int, N> bottom_N =
      top<N, std::less<>>(get_int_view());

  constexpr int top_N_product =
      std::ranges::fold_left(top_N, 1, std::multiplies<>{});
  std::println("Top {}: {} -> {}", N, top_N, top_N_product);

  constexpr int bottom_N_product =
      std::ranges::fold_left(bottom_N, 1, std::multiplies<>{});
  std::println("Bottom {}: {} -> {}", N, bottom_N, bottom_N_product);

  return 0;
}
