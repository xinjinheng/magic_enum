#include <magic_enum/magic_enum.hpp>
#include <iostream>
#include <stdexcept>

enum class Color { RED = -10, BLUE = 0, GREEN = 10 };

int main() {
  try {
    // 测试整数转换为枚举 - 有效情况
    Color c1 = magic_enum::enum_cast_or_throw<Color>(0);
    std::cout << "Successfully cast 0 to Color: " << magic_enum::enum_name(c1) << std::endl;

    // 测试整数转换为枚举 - 无效情况
    Color c2 = magic_enum::enum_cast_or_throw<Color>(5);
    std::cout << "Successfully cast 5 to Color: " << magic_enum::enum_name(c2) << std::endl;
  } catch (const magic_enum::enum_out_of_range& e) {
    std::cerr << "Error: " << e.what() << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "General error: " << e.what() << std::endl;
  }

  try {
    // 测试字符串转换为枚举 - 有效情况
    Color c3 = magic_enum::enum_cast_or_throw<Color>("GREEN");
    std::cout << "Successfully cast \"GREEN\" to Color: " << magic_enum::enum_name(c3) << std::endl;

    // 测试字符串转换为枚举 - 无效情况
    Color c4 = magic_enum::enum_cast_or_throw<Color>("YELLOW");
    std::cout << "Successfully cast \"YELLOW\" to Color: " << magic_enum::enum_name(c4) << std::endl;
  } catch (const magic_enum::enum_invalid_name& e) {
    std::cerr << "Error: " << e.what() << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "General error: " << e.what() << std::endl;
  }

  return 0;
}
