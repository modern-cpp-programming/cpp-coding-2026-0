#include <cstddef>
#include <cstring>

class TinyString {
public:
  explicit TinyString(const char* text)
    : size_{std::strlen(text)},
      data_{new char[size_ + 1]} {
    std::memcpy(data_, text, size_ + 1);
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

private:
  std::size_t size_{};
  char* data_{};
};

void rewrite(const TinyString& text) {
  text[0] = 'X';
}

int main() {
  TinyString text{"C++"};
  rewrite(text);
}
