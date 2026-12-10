#ifndef MINI_VECTOR_BASIC_H
#define MINI_VECTOR_BASIC_H

#include <cstddef>
#include <utility>

class MiniVector {
public:
  MiniVector() = default;

  MiniVector(const MiniVector& other)
    : size_{other.size_},
      data_{size_ == 0 ? nullptr : new int[size_]} {
    for (std::size_t i{0}; i < size_; ++i) {
      data_[i] = other.data_[i];
    }
  }

  MiniVector& operator=(const MiniVector& other) {
    if (this == &other) {
      return *this;
    }

    int* replacement{other.size_ == 0 ? nullptr : new int[other.size_]};
    for (std::size_t i{0}; i < other.size_; ++i) {
      replacement[i] = other.data_[i];
    }

    delete[] data_;
    data_ = replacement;
    size_ = other.size_;
    return *this;
  }

  MiniVector(MiniVector&& other) noexcept
    : size_{std::exchange(other.size_, 0)},
      data_{std::exchange(other.data_, nullptr)} {}

  MiniVector& operator=(MiniVector&& other) noexcept {
    if (this != &other) {
      delete[] data_;
      size_ = std::exchange(other.size_, 0);
      data_ = std::exchange(other.data_, nullptr);
    }
    return *this;
  }

  ~MiniVector() {
    delete[] data_;
  }

  void push_back(int value) {
    int* replacement{new int[size_ + 1]};
    for (std::size_t i{0}; i < size_; ++i) {
      replacement[i] = data_[i];
    }
    replacement[size_] = value;

    delete[] data_;
    data_ = replacement;
    ++size_;
  }

  int& operator[](std::size_t index) noexcept {
    return data_[index];
  }

  const int& operator[](std::size_t index) const noexcept {
    return data_[index];
  }

  std::size_t size() const noexcept {
    return size_;
  }

  bool empty() const noexcept {
    return size_ == 0;
  }

private:
  std::size_t size_{};
  int* data_{};
};

#endif  // MINI_VECTOR_BASIC_H
