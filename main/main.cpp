/* \cond I do not need this part in the doc*/

#include <iostream>

#include "vli/integer.hpp"

int main(int argc, char* argv[]) {
  // Test basic VLI addition
  vli::integer<256> a(100);
  vli::integer<256> b(42);

  vli::integer<256> c = a + b;

  std::cout << "a = " << a << std::endl;
  std::cout << "b = " << b << std::endl;
  std::cout << "a + b = " << c << std::endl;

  return 0;
}

/* \endcond I do not need this part in the doc*/
