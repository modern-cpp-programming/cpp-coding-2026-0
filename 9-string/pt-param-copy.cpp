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

  const char* c_str() const {
    return data_;
  }

  std::size_t size() const {
    return size_;
  }

private:
  std::size_t size_{};
  char* data_{};
};

void show(TinyString copy) {
  std::cout << copy.c_str() << '\n';
}

int main() {
  TinyString text{"hello"};
  show(text);
  std::cout << "after call: " << text.c_str() << '\n';
}
