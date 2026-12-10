#ifndef MINI_VECTOR_DECL_H
#define MINI_VECTOR_DECL_H

#include <cstddef>

template <class T>
class MiniVector {
public:
  MiniVector() = default;

  ~MiniVector();

  void push_back(const T& value);

  std::size_t size() const noexcept;
  std::size_t capacity() const noexcept;

private:
  std::size_t size_{};
  std::size_t capacity_{};
  T* data_{};
};

#endif  // MINI_VECTOR_DECL_H
