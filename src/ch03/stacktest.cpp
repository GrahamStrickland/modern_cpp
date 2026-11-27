#include <cstdlib>
#include <iostream>

#include "stack.h"

int main() {
  stack<double> s;
  for (double d = 10.0; d > 0.0; d -= 0.3) {
    s.push(d);
  }

  while (!s.empty()) {
    std::cout << s.top() << ' ';
    s.pop();
  }

  std::cout << '\n';
  s.clear();

  for (double d = 0.0; d <= 10.0; d += 0.3) {
    s.push(d);
  }

  while (!s.empty()) {
    std::cout << s.top() << ' ';
    s.pop();
  }
  std::cout << '\n';

  return EXIT_SUCCESS;
}
