#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

template <typename T> std::string to_tuple_string_aux(T value) {
  std::stringstream sstream;
  sstream << value << '\n';
  return sstream.str();
}

template <typename T, typename... Args>
std::string to_tuple_string_aux(T value, Args &...args) {
  std::stringstream sstream;
  sstream << value << ' ';
  return sstream.str() + to_tuple_string_aux(args...);
}

template <typename... Args> std::string to_tuple_string(Args &...args) {
  return to_tuple_string_aux(args...);
}

int main() {
  int x = 1;
  float y = 2.0;
  double z = 3.14159;

  std::cout << to_tuple_string(x, y, z) << '\n';

  return EXIT_SUCCESS;
}
