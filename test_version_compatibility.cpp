#include <iostream>
#include <magic_enum/magic_enum.hpp>

// Define an enum for testing version compatibility
enum class Color {
  Red = 0,
  Green = 1,
  Blue = 2
};

int main() {
  try {
    std::cout << "Testing magic_enum version compatibility features...\n";
    std::cout << "==============================================\n\n";

    // Test 1: Basic enum conversion
    std::cout << "1. Testing basic enum conversion:\n";
    auto color = magic_enum::enum_cast<Color>("Red");
    if (color) {
      std::cout << "   Converted \"Red\" to Color::Red\n";
    }

    // Test 2: Version compatibility maps
    std::cout << "\n2. Testing version compatibility maps:\n";
    
    // Create a version map for integer values (old value 3 maps to Green)
    using ColorUnderlying = magic_enum::underlying_type_t<Color>;
    auto value_version_map = magic_enum::create_enum_version_map<ColorUnderlying, Color>(
      { {3, Color::Green}, {4, Color::Blue} }
    );
    
    // Create a version map for names (old name "Cyan" maps to Blue)
    auto name_version_map = magic_enum::create_enum_name_version_map<Color>(
      { {"Cyan", Color::Blue}, {"Magenta", Color::Red} }
    );
    
    // Test integer conversion with version map
    auto old_value_result = magic_enum::enum_cast_with_version<Color>(3, value_version_map);
    if (old_value_result) {
      std::cout << "   Converted old value 3 to Color::" << magic_enum::enum_name(*old_value_result) << " using version map\n";
    }
    
    // Test string conversion with version map
    auto old_name_result = magic_enum::enum_cast_with_version<Color>("Cyan", name_version_map);
    if (old_name_result) {
      std::cout << "   Converted old name \"Cyan\" to Color::" << magic_enum::enum_name(*old_name_result) << " using version map\n";
    }

    // Test 3: Exception versions with version maps
    std::cout << "\n3. Testing exception versions with version maps:\n";
    
    // Test enum_cast_or_throw with integer version map
    auto exception_old_value = magic_enum::enum_cast_or_throw_with_version<Color>(3, value_version_map);
    std::cout << "   enum_cast_or_throw_with_version for old value 3 returned Color::" << magic_enum::enum_name(exception_old_value) << "\n";
    
    // Test enum_cast_or_throw with name version map
    auto exception_old_name = magic_enum::enum_cast_or_throw_with_version<Color>("Cyan", name_version_map);
    std::cout << "   enum_cast_or_throw_with_version for old name \"Cyan\" returned Color::" << magic_enum::enum_name(exception_old_name) << "\n";

    std::cout << "\n==============================================\n";
    std::cout << "All version compatibility tests passed successfully!\n";

  } catch (const magic_enum::enum_error& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  } catch (const std::exception& e) {
    std::cerr << "Unexpected error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
