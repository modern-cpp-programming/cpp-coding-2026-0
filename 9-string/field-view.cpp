#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>

std::string_view field(std::string_view line) {
  const std::size_t colon = line.find(':');
  if (colon == std::string_view::npos) {
    return {};
  }
  std::string_view value = line.substr(colon + 1);
  while (!value.empty() && value.front() == ' ') {
    value.remove_prefix(1);
  }
  while (!value.empty() && value.back() == ' ') {
    value.remove_suffix(1);
  }
  return value;
}

int main() {
  std::string line{"sender: alice"};
  std::string_view name = field(line);
  std::cout << "field: [" << name << "]\n";
  std::cout << "length: " << name.size() << '\n';
  std::cout << "literal: [" << field("mode: strict") << "]\n";
}
