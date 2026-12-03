#include <iostream>
#include <string>
#include <utility>

class Field {
public:
  explicit Field(std::string text) : text_{std::move(text)} {}

  const std::string& text() const noexcept { return text_; }

private:
  std::string text_;
};

std::string make_text() {
  return "a string long enough to live on the heap";
}

int main() {
  Field field{make_text()};
  std::cout << "field: [" << field.text() << "]\n";
}
