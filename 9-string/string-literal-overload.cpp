#include <iostream>
#include <string>
#include <string_view>

void take(std::string text) {
  std::cout << "std::string overload: " << text << '\n';
}

void take(std::string_view text) {
  std::cout << "std::string_view overload: " << text << '\n';
}

int main() {
  using namespace std::string_literals;
  using namespace std::string_view_literals;

  take("abc"s);
  take("abc"sv);
}
