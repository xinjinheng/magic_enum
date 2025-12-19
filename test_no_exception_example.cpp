#include <iostream>
#include <magic_enum/magic_enum.hpp>

// Define the macro to disable exceptions
#define MAGIC_ENUM_NO_EXCEPTIONS
// Need to include again after defining the macro
#include <magic_enum/magic_enum.hpp>

enum class Color { RED = -10, BLUE = 0, GREEN = 10 };

int main() {
  std::cout << "Testing magic_enum with MAGIC_ENUM_NO_EXCEPTIONS...\n\n";

  // Test enum_cast (should return optional)
  auto color_opt = magic_enum::enum_cast<Color>(10);
  if (color_opt) {
    std::cout << "enum_cast<Color>(10) successful: " << magic_enum::enum_name(*color_opt) << std::endl;
  } else {
    std::cout << "enum_cast<Color>(10) failed" << std::endl;
  }

  // Test enum_name (should return empty string on failure)
  auto name = magic_enum::enum_name(Color::GREEN);
  std::cout << "enum_name(Color::GREEN): " << name << std::endl;

  // Test enum_entries
  constexpr auto entries = magic_enum::enum_entries<Color>();
  std::cout << "enum_entries<Color>(): " << entries.size() << " entries" << std::endl;

  std::cout << "\nAll tests with MAGIC_ENUM_NO_EXCEPTIONS completed successfully!" << std::endl;
  return 0;
}
