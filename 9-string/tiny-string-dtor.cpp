#include <cstddef>
#include <cstring>
#include <iostream>

class TinyString {
public:
  explicit TinyString(const char* text)
    : size_{std::strlen(text)},
      data_{new char[size_ + 1]} {
    // Precondition: text != nullptr.
    std::memcpy(data_, text, size_ + 1);
  }

  ~TinyString() {
    delete[] data_;
  }

  const char* c_str() const noexcept {
    return data_;
  }

  std::size_t size() const noexcept {
    return size_;
  }

private:
  std::size_t size_{};
  char* data_{};
};

int main() {
  TinyString message{"Hello, C++"};
  std::cout << message.c_str() << '\n';
}
