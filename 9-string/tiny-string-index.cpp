#include <cstddef>
#include <cstring>
#include <iostream>

class TinyString {
public:
  explicit TinyString(const char* text)
    : size_{std::strlen(text)},
      data_{new char[size_ + 1]} {
    std::memcpy(data_, text, size_ + 1);
  }

  TinyString(const TinyString& other)
    : size_{other.size_},
      data_{new char[other.size_ + 1]} {
    std::memcpy(data_, other.data_, size_ + 1);
  }

  ~TinyString() {
    delete[] data_;
  }

  char& operator[](std::size_t index) {
    return data_[index];
  }

  const char& operator[](std::size_t index) const {
    return data_[index];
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

void show(const TinyString& text) {
  std::cout << "copy: " << text.c_str() << '\n';
}

int main() {
  TinyString first{"C++"};
  TinyString second{first};

  second[0] = 'c';

  std::cout << "first:  " << first.c_str() << '\n';
  std::cout << "second: " << second.c_str() << '\n';
  show(second);
}
