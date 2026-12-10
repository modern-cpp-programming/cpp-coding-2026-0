#include <cstddef>
#include <cstring>
#include <iostream>
#include <stdexcept>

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

  char& at(std::size_t index) {
    if (index >= size_) {
      throw std::out_of_range{"TinyString::at: index out of range"};
    }
    return data_[index];
  }

  const char& at(std::size_t index) const {
    if (index >= size_) {
      throw std::out_of_range{"TinyString::at: index out of range"};
    }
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
  std::cout << "copy: " << text.c_str()
            << ", text[0] = " << text[0]
            << ", text.at(1) = " << text.at(1) << '\n';
}

int main() {
  TinyString first{"C++"};
  TinyString second{first};

  second[0] = 'c';

  std::cout << "first:  " << first.c_str() << '\n';
  std::cout << "second: " << second.c_str() << '\n';
  show(second);

  std::cout << "second.at(1): " << second.at(1) << '\n';

  try {
    const char& tail = second.at(3);
    std::cout << "second.at(3) = [" << tail << ']' << '\n';
  } catch (const std::out_of_range& error) {
    std::cout << "second.at(3) throws: " << error.what() << '\n';
  }

  try {
    const char& back = second.at(-1);
    std::cout << "second.at(-1) = [" << back << ']' << '\n';
  } catch (const std::out_of_range& error) {
    std::cout << "second.at(-1) throws: " << error.what() << '\n';
  }

  std::cout << "static_cast<std::size_t>(-1) = "
            << static_cast<std::size_t>(-1) << '\n';
}
