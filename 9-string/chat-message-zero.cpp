#include <iostream>
#include <string>
#include <utility>

class ChatMessage {
public:
  ChatMessage(std::string sender, std::string text)
    : sender_{std::move(sender)},
      text_{std::move(text)} {}

  const std::string& sender() const noexcept {
    return sender_;
  }

  const std::string& text() const noexcept {
    return text_;
  }

  void edit(std::string text) {
    text_ = std::move(text);
  }

private:
  std::string sender_;
  std::string text_;
};

int main() {
  ChatMessage original{"alice", "Meet me at the library at ten."};
  ChatMessage copy{original};

  copy.edit("Meet me at the library at noon.");
  original = ChatMessage{"bob", "Lunch at noon."};

  std::cout << original.sender() << ": " << original.text() << '\n';
  std::cout << copy.sender() << ": " << copy.text() << '\n';
}
