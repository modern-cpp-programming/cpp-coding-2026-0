#include <cstddef>
#include <cstring>
#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>

void show(const char* label, const std::string& text) {
  std::cout << label << "size = " << text.size() << ", content = [";
  for (std::size_t i{0}; i < text.size(); ++i) {
    std::cout << (text[i] == '\0' ? '_' : text[i]);
  }
  std::cout << "]\n";
}

int main() {
  using namespace std::string_literals;
  using namespace std::string_view_literals;

  const char* raw{"abc\0\0def"};
  std::cout << "strlen(raw) = " << std::strlen(raw) << '\n';

  const std::string from_raw{raw};
  const std::string from_literal{"abc\0\0def"s};
  show("from_raw:     ", from_raw);
  show("from_literal: ", from_literal);

  const std::string_view view{"abc\0\0def"sv};
  std::cout << "view size = " << view.size() << '\n';

  auto name = "alice"s;
  std::cout << std::boolalpha
            << "type of \"alice\"s is std::string: "
            << std::is_same_v<decltype(name), std::string> << '\n';
}
