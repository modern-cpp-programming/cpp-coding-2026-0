#include <cstddef>
#include <cstring>
#include <iostream>
#include <utility>

void trace(const char* call, const char* arg, const char* value) {
  std::cout << "Call " << call << " (" << arg << " = \"" << value << "\")\n";
}

class TinyString {
public:
  explicit TinyString(const char* text)
    : size_{std::strlen(text)},
      data_{new char[size_ + 1]} {
    std::memcpy(data_, text, size_ + 1);
    trace("Constructor", "text", text);
  }

  TinyString(const TinyString& other)
    : size_{other.size_},
      data_{new char[other.size_ + 1]} {
    std::memcpy(data_, other.data_, other.size_ + 1);
    trace("Copy Constructor", "other", other.data_);
  }

  TinyString& operator=(const TinyString& other) {
    if (this == &other) {
      return *this;
    }

    char* replacement = new char[other.size_ + 1];
    std::memcpy(replacement, other.data_, other.size_ + 1);

    delete[] data_;
    data_ = replacement;
    size_ = other.size_;
    trace("Copy Assignment", "other", other.data_);
    return *this;
  }

  // The two move operations from 8.3.
  TinyString(TinyString&& other) noexcept
    : size_{std::exchange(other.size_, 0)},
      data_{std::exchange(other.data_, nullptr)} {
    trace("Move Constructor", "other", data_ ? data_ : "(empty)");
  }

  TinyString& operator=(TinyString&& other) noexcept {
    if (this != &other) {
      delete[] data_;
      size_ = std::exchange(other.size_, 0);
      data_ = std::exchange(other.data_, nullptr);
      trace("Move Assignment", "other", data_ ? data_ : "(empty)");
    }
    return *this;
  }

  ~TinyString() {
    trace("Destructor", "data", data_ ? data_ : "(empty)");
    delete[] data_;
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

void swap_step_by_step(TinyString& left, TinyString& right) {
  TinyString tmp = left;
  left = right;
  right = tmp;
}

// What std::swap does since C++11: the same three steps over std::move.
void swap_by_move(TinyString& left, TinyString& right) {
  TinyString tmp = std::move(left);
  left = std::move(right);
  right = std::move(tmp);
}

int main() {
  TinyString first_1{"first"};
  TinyString second_1{"second"};

  swap_step_by_step(first_1, second_1);
  std::cout << "first_1: " << first_1.c_str() << ", second_1: " << second_1.c_str() << '\n';

  TinyString first_2{"first"};
  TinyString second_2{"second"};

  swap_by_move(first_2, second_2);
  std::cout << "first_2: " << first_2.c_str() << ", second_2: " << second_2.c_str() << '\n';

  TinyString first_3{"first"};
  TinyString second_3{"second"};

  std::swap(first_3, second_3);
  std::cout << "first_3: " << first_3.c_str() << ", second_3: " << second_3.c_str() << '\n';
}
