#include <magic_enum/magic_enum.hpp>
#include <magic_enum/exception.hpp>
#include <iostream>
#include <stdexcept>

enum class Color {
  Red,
  Green,
  Blue
};

enum class Status {
  Ok,
  Error,
  Unknown
};

int main() {
  try {
    // Example 1: Enum value out of range
    auto color = magic_enum::enum_cast<Color>(10);
    if (!color) {
      throw magic_enum::EnumValueOutOfRangeError::make<Color>(10, static_cast<int>(Color::Red), static_cast<int>(Color::Blue));
    }
    std::cout << "Color: " << magic_enum::enum_name(*color) << std::endl;
  } catch (const magic_enum::magic_enum_error& e) {
    std::cerr << "Magic enum error: " << e.what() << std::endl;
    std::cerr << "Location: " << e.location().file_name() << ":" << e.location().line() << std::endl;
  }

  try {
    // Example 2: Enum type mismatch
    Color color = Color::Red;
    Status status = static_cast<Status>(color); // This is unsafe!
    throw magic_enum::EnumTypeMismatchError::make<Color, Status>();
  } catch (const magic_enum::magic_enum_error& e) {
    std::cerr << "Magic enum error: " << e.what() << std::endl;
    std::cerr << "Location: " << e.location().file_name() << ":" << e.location().line() << std::endl;
  }

  try {
    // Example 3: Null enum pointer
    Color* color_ptr = nullptr;
    if (color_ptr == nullptr) {
      throw magic_enum::NullEnumPointerError();
    }
    std::cout << "Color: " << magic_enum::enum_name(*color_ptr) << std::endl;
  } catch (const magic_enum::magic_enum_error& e) {
    std::cerr << "Magic enum error: " << e.what() << std::endl;
    std::cerr << "Location: " << e.location().file_name() << ":" << e.location().line() << std::endl;
  }

  try {
    // Example 4: Enum reflection not supported
    // This will throw if the enum is not supported by magic_enum
    struct UnsupportedEnum {}; // Not an enum!
    // auto values = magic_enum::enum_values<UnsupportedEnum>();
  } catch (const std::exception& e) {
    std::cerr << "General error: " << e.what() << std::endl;
  }

  return 0;
}
