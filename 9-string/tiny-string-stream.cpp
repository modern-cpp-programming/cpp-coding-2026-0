#include <cstddef>
#include <cstring>
#include <iostream>
#include <istream>
#include <ostream>
#include <sstream>
#include <string>
#include <utility>

class TinyString {
public:
  TinyString() : data_{new char[1]{'\0'}} {}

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

  TinyString& operator=(TinyString other) noexcept {
    swap(other);
    return *this;
  }

  ~TinyString() {
    delete[] data_;
  }

  void swap(TinyString& other) noexcept {
    std::swap(size_, other.size_);
    std::swap(data_, other.data_);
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

std::ostream& operator<<(std::ostream& os, const TinyString& text) {
  return os << text.c_str();
}

std::istream& operator>>(std::istream& is, TinyString& text) {
  std::string buffer;
  if (is >> buffer) {
    text = TinyString{buffer.c_str()};
  }
  return is;
}

int main() {
  std::istringstream input{"alice 42 New York"};
  TinyString name;
  TinyString second;
  input >> name >> second;
  std::cout << "name:   " << name << '\n';
  std::cout << "second: [" << second << "]\n";

  std::istringstream empty{""};
  TinyString word;
  empty >> word;
  std::cout << std::boolalpha
            << "empty >> word failed: " << empty.fail() << '\n'
            << "word size is still 0: " << (word.size() == 0) << '\n';
}
