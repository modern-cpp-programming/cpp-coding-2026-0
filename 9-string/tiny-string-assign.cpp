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

  TinyString(const TinyString& other)
    : size_{other.size_},
      data_{new char[other.size_ + 1]} {
    std::memcpy(data_, other.data_, size_ + 1);
  }

  TinyString& operator=(const TinyString& other) {
    if (this == &other) {
      return *this;
    }

    char* replacement = new char[other.size_ + 1];
    std::memcpy(replacement, other.data_, other.size_ + 1);

    delete[] data_;
    data_ = replacement;
    size_ = other.size_;

    return *this;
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
  TinyString first{"C++"};
  TinyString second{"Rust"};
  second = first;

  first = first;  // Self-assignment: the guard returns early.

  std::cout << first.c_str() << '\n';
  std::cout << second.c_str() << '\n';
}
