#include <cstddef>
#include <cstring>
#include <iostream>

class TinyString {
public:
  explicit TinyString(const char* text)
    : TinyString{text, std::strlen(text)} {}

  TinyString(const char* text, std::size_t size)
    : size_{size},
      data_{new char[size + 1]} {
    std::memcpy(data_, text, size);
    data_[size] = '\0';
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

TinyString operator""_ts(const char* text, std::size_t size) {
  return TinyString{text, size};
}

void show(const char* label, const TinyString& text) {
  std::cout << label << "size = " << text.size() << ", content = [";
  for (std::size_t i{0}; i < text.size(); ++i) {
    std::cout << (text[i] == '\0' ? '_' : text[i]);
  }
  std::cout << "]\n";
}

int main() {
  const TinyString from_raw{"abc\0\0def"};
  const TinyString from_literal{"abc\0\0def"_ts};
  show("from_raw:     ", from_raw);
  show("from_literal: ", from_literal);
}
