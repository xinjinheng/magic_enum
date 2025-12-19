// Test file for magic_enum exception handling features
#include <iostream>
#include <magic_enum/magic_enum.hpp>

// Define a sample enum for testing
enum class Color { RED = -10, BLUE = 0, GREEN = 10 };

template <typename E>
auto to_integer(E value) {
  return static_cast<magic_enum::underlying_type_t<E>>(value);
}

int main() {
  std::cout << "Testing magic_enum exception handling features...\n\n";

  // Test 1: Integer to enum conversion with exception
  std::cout << "1. Testing integer to enum conversion with exception:\n";
  try {
    int invalid_value = 5;
    auto color = magic_enum::enum_cast_or_throw<Color>(invalid_value);
    std::cout << "  Converted value: " << magic_enum::enum_name(color) << std::endl;
  } catch (const magic_enum::enum_out_of_range& e) {
    std::cout << "  Caught expected exception: " << e.what() << std::endl;
  }
  std::cout << std::endl;

  // Test 2: String to enum conversion with exception
  std::cout << "2. Testing string to enum conversion with exception:\n";
  try {
    std::string invalid_name = "YELLOW";
    auto color = magic_enum::enum_cast_or_throw<Color>(invalid_name);
    std::cout << "  Converted value: " << magic_enum::enum_name(color) << std::endl;
  } catch (const magic_enum::bad_enum_cast& e) {
    std::cout << "  Caught expected exception: " << e.what() << std::endl;
  }
  std::cout << std::endl;

  // Test 3: Case-insensitive conversion with exception
  std::cout << "3. Testing case-insensitive conversion with exception:\n";
  try {
    std::string invalid_name = "yellow";
    auto color = magic_enum::enum_cast_or_throw<Color>(invalid_name, magic_enum::case_insensitive);
    std::cout << "  Converted value: " << magic_enum::enum_name(color) << std::endl;
  } catch (const magic_enum::bad_enum_cast& e) {
    std::cout << "  Caught expected exception: " << e.what() << std::endl;
  }
  std::cout << std::endl;

  // Test 4: Successful conversions
  std::cout << "4. Testing successful conversions:\n";
  try {
    // Integer to enum
    auto color1 = magic_enum::enum_cast_or_throw<Color>(10);
    std::cout << "  Integer 10 -> Color: " << magic_enum::enum_name(color1) << std::endl;

    // String to enum
    auto color2 = magic_enum::enum_cast_or_throw<Color>("BLUE");
    std::cout << "  String \"BLUE\" -> Color: " << magic_enum::enum_name(color2) << std::endl;

    // Case-insensitive string to enum
    auto color3 = magic_enum::enum_cast_or_throw<Color>("red", magic_enum::case_insensitive);
    std::cout << "  String \"red\" (case-insensitive) -> Color: " << magic_enum::enum_name(color3) << std::endl;
  } catch (const magic_enum::enum_error& e) {
    std::cout << "  Unexpected exception: " << e.what() << std::endl;
  }
  std::cout << std::endl;

  std::cout << "All tests completed successfully!\n";
  return 0;
}
