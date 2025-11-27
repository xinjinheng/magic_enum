#include <magic_enum.hpp>
#include <iostream>

enum class Color {
  Red,
  Green,
  Blue
};

enum Status {
  Success = 0,
  Error = 1,
  Warning = 2
};

int main() {
  std::cout << "Debug info for Color enum:" << std::endl;
  std::cout << magic_enum::enum_debug_info<Color>() << std::endl;

  std::cout << "Debug info for Status enum:" << std::endl;
  std::cout << magic_enum::enum_debug_info<Status>() << std::endl;

  return 0;
}
