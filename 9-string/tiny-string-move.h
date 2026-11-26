#ifndef TINY_STRING_MOVE_H
#define TINY_STRING_MOVE_H

#include <cstddef>
#include <cstring>
#include <utility>

class TinyString {
public:
  TinyString()
    : TinyString("") {}

  explicit TinyString(const char* text)
    : size_{std::strlen(text)},
      data_{new char[size_ + 1]} {
    // Precondition: text != nullptr.
    std::memcpy(data_, text, size_ + 1);
  }

  TinyString(const TinyString& other)
    : TinyString(other.c_str()) {}

  TinyString& operator=(const TinyString& other) {
    if (this == &other) {
      return *this;
    }

    char* replacement = new char[other.size_ + 1];
    std::memcpy(replacement, other.c_str(), other.size_ + 1);

    delete[] data_;
    data_ = replacement;
    size_ = other.size_;

    return *this;
  }

  TinyString(TinyString&& other) noexcept
    : size_{std::exchange(other.size_, 0)},
      data_{std::exchange(other.data_, nullptr)} {}

  TinyString& operator=(TinyString&& other) noexcept {
    if (this != &other) {
      delete[] data_;

      size_ = std::exchange(other.size_, 0);
      data_ = std::exchange(other.data_, nullptr);
    }

    return *this;
  }

  ~TinyString() {
    delete[] data_;
  }

  const char* c_str() const noexcept {
    return data_ ? data_ : "";
  }

  std::size_t size() const noexcept {
    return size_;
  }

private:
  std::size_t size_{};
  char* data_{};
};

#endif  // TINY_STRING_MOVE_H
