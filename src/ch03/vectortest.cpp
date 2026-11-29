#include <cstdlib>
#include <iostream>

#include "vector.h"

int main() {
  vector<double> v{1.0, 2.0, 4.0, 16.0};

  std::cout << "v = " << v << '\n';

  vector<double> v2{16.0, 4.0, 2.0, 1.0};

  std::cout << "v2 = " << v2 << '\n';

  std::cout << "dot(v, v2) = " << dot(v, v2) << '\n';

  for (auto iter = v.begin(); iter != v.end(); iter++) {
    std::cout << iter << '\n';
  }

  return EXIT_SUCCESS;
}
