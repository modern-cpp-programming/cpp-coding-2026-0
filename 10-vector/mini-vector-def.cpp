#include <memory>
#include <utility>

#include "mini-vector-decl.h"

template <class T>
MiniVector<T>::~MiniVector() {
  for (std::size_t i{0}; i < size_; ++i) {
    std::destroy_at(data_ + i);
  }
  if (data_ != nullptr) {
    std::allocator<T>{}.deallocate(data_, capacity_);
  }
}

template <class T>
void MiniVector<T>::push_back(const T& value) {
  if (size_ == capacity_) {
    std::size_t new_capacity{capacity_ == 0 ? 1 : capacity_ * 2};
    T* replacement{std::allocator<T>{}.allocate(new_capacity)};
    for (std::size_t i{0}; i < size_; ++i) {
      std::construct_at(replacement + i, std::move_if_noexcept(data_[i]));
    }
    for (std::size_t i{0}; i < size_; ++i) {
      std::destroy_at(data_ + i);
    }
    if (data_ != nullptr) {
      std::allocator<T>{}.deallocate(data_, capacity_);
    }
    data_ = replacement;
    capacity_ = new_capacity;
  }

  std::construct_at(data_ + size_, value);
  ++size_;
}

template <class T>
std::size_t MiniVector<T>::size() const noexcept {
  return size_;
}

template <class T>
std::size_t MiniVector<T>::capacity() const noexcept {
  return capacity_;
}
