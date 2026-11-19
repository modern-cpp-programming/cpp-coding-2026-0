#include <iostream>
struct Node { int m = 42; };
struct Handle {
  Node  node{};
  Node* operator->() { return &node; }   // 只重载 ->，未重载 *
};
int main() {
  Handle h;
  std::cout << h->m << '\n';    // OK：展开为 (h.operator->())->m
  // std::cout << (*h).m << '\n'; // 编译错误：no match for operator*
}
