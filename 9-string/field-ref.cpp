#include <iostream>
#include <string>

class Field {
public:
  explicit Field(const std::string& text)
    : text_{text} {}

  const std::string& text() const noexcept { return text_; }

private:
  const std::string& text_;
};

std::string make_text() {
  return "a string long enough to live on the heap";
}

int main() {
  Field field{make_text()};
  std::cout << "field: [" << field.text() << "]\n";
}
