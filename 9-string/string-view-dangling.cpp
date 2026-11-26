#include <string>
#include <string_view>

// Error 1: returning a view into a local object
std::string_view view_of_local() {
  std::string local{"temporary"};
  return local;                     // local dies at return; the view dangles
}

// Error 2: binding a view to a temporary
std::string_view view_of_temporary() {
  return std::string{"temporary"};  // the temporary dies at the end of the return statement
}

// Error 3: storing a view as a member
class Label {
public:
  explicit Label(std::string_view text) : text_{text} {}
  std::string_view text() const { return text_; }

private:
  std::string_view text_;
};

Label make_label() {
  std::string local{"bad"};
  return Label{local};              // the Label keeps a view into a destroyed local
}
