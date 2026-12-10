// Build note: compile with -fno-elide-constructors. Without it, NRVO (or the
// implicit move) removes the very copy on return that this example shows.

#include <cstddef>
#include <cstring>
#include <iostream>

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

  friend TinyString operator+(const TinyString& lhs, const TinyString& rhs);

private:
  struct UninitializedTag { };

  // Size the buffer once; the characters are left uninitialized.
  TinyString(UninitializedTag, std::size_t size)
    : size_{size},
      data_{new char[size_ + 1]} {
    std::cout << "Call Constructor (buffer of " << size << " chars)\n";
  }

  std::size_t size_{};
  char* data_{};
};

// Same shape as libc++'s __concatenate_strings: one allocation for both
// operands, two copies into it, return by value.
TinyString operator+(const TinyString& lhs, const TinyString& rhs) {
  TinyString result{TinyString::UninitializedTag{}, lhs.size() + rhs.size()};
  std::memcpy(result.data_, lhs.data_, lhs.size_);
  std::memcpy(result.data_ + lhs.size_, rhs.data_, rhs.size_);
  result.data_[result.size_] = '\0';
  return result;
}

int main() {
  TinyString greeting{"hello, "};
  TinyString name{"world"};

  TinyString message = greeting + name;

  std::cout << "message: " << message.c_str() << '\n';
}
