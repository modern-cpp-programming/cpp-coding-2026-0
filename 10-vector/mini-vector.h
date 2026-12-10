#ifndef MINI_VECTOR_H
#define MINI_VECTOR_H

#include <cstddef>
#include <iterator>
#include <memory>
#include <utility>

template <class T>
class MiniVector {
public:
  using value_type = T;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  using reference = T&;
  using const_reference = const T&;
  using pointer = T*;
  using const_pointer = const T*;
  using iterator = T*;
  using const_iterator = const T*;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  MiniVector() = default;

  MiniVector(const MiniVector& other)
    : size_{other.size_},
      capacity_{other.size_},
      data_{capacity_ == 0 ? nullptr : std::allocator<T>{}.allocate(capacity_)} {
    for (std::size_t i{0}; i < size_; ++i) {
      std::construct_at(data_ + i, other.data_[i]);
    }
  }

  MiniVector& operator=(const MiniVector& other) {
    if (this != &other) {
      MiniVector replacement{other};
      swap(replacement);
    }
    return *this;
  }

  MiniVector(MiniVector&& other) noexcept
    : size_{std::exchange(other.size_, 0)},
      capacity_{std::exchange(other.capacity_, 0)},
      data_{std::exchange(other.data_, nullptr)} {}

  MiniVector& operator=(MiniVector&& other) noexcept {
    if (this != &other) {
      release_storage();
      size_ = std::exchange(other.size_, 0);
      capacity_ = std::exchange(other.capacity_, 0);
      data_ = std::exchange(other.data_, nullptr);
    }
    return *this;
  }

  ~MiniVector() {
    release_storage();
  }

  void reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity_) {
      return;
    }

    T* replacement{std::allocator<T>{}.allocate(new_capacity)};
    for (std::size_t i{0}; i < size_; ++i) {
      std::construct_at(replacement + i, std::move_if_noexcept(data_[i]));
    }

    release_storage();

    data_ = replacement;
    capacity_ = new_capacity;
  }

  void push_back(const T& value) {
    if (size_ == capacity_) {
      reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }

    std::construct_at(data_ + size_, value);
    ++size_;
  }

  void push_back(T&& value) {
    if (size_ == capacity_) {
      reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }

    std::construct_at(data_ + size_, std::move(value));
    ++size_;
  }

  template <class... Args>
  T& emplace_back(Args&&... args) {
    if (size_ == capacity_) {
      reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }

    T* slot{data_ + size_};
    std::construct_at(slot, std::forward<Args>(args)...);
    ++size_;
    return *slot;
  }

  void swap(MiniVector& other) noexcept {
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
    std::swap(data_, other.data_);
  }

  T& operator[](std::size_t index) noexcept {
    return data_[index];
  }

  const T& operator[](std::size_t index) const noexcept {
    return data_[index];
  }

  iterator begin() noexcept {
    return data_;
  }

  iterator end() noexcept {
    return data_ + size_;
  }

  const_iterator begin() const noexcept {
    return data_;
  }

  const_iterator end() const noexcept {
    return data_ + size_;
  }

  const_iterator cbegin() const noexcept {
    return begin();
  }

  const_iterator cend() const noexcept {
    return end();
  }

  reverse_iterator rbegin() noexcept {
    return reverse_iterator{end()};
  }

  reverse_iterator rend() noexcept {
    return reverse_iterator{begin()};
  }

  const_reverse_iterator rbegin() const noexcept {
    return const_reverse_iterator{end()};
  }

  const_reverse_iterator rend() const noexcept {
    return const_reverse_iterator{begin()};
  }

  const_reverse_iterator crbegin() const noexcept {
    return const_reverse_iterator{cend()};
  }

  const_reverse_iterator crend() const noexcept {
    return const_reverse_iterator{cbegin()};
  }

  std::size_t size() const noexcept {
    return size_;
  }

  std::size_t capacity() const noexcept {
    return capacity_;
  }

  bool empty() const noexcept {
    return size_ == 0;
  }

private:
  void release_storage() noexcept {
    for (std::size_t i{0}; i < size_; ++i) {
      std::destroy_at(data_ + i);
    }

    if (data_ != nullptr) {
      std::allocator<T>{}.deallocate(data_, capacity_);
    }

    data_ = nullptr;
    capacity_ = 0;
  }

  std::size_t size_{};
  std::size_t capacity_{};
  T* data_{};
};

#endif  // MINI_VECTOR_H
