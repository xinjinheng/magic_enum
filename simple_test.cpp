#include <iostream>
#include <string_view>
#include <optional>
#include "magic_enum/magic_enum.hpp"
#include "magic_enum/magic_enum_flags.hpp"
#include "magic_enum/magic_enum_format.hpp"
#include "magic_enum/magic_enum_iostream.hpp"

enum class Color { Red, Green, Blue };
enum class Status { Active = 1, Inactive = 2, Suspended = 4 };

int main() {
    // Test enum_name and enum_name_safe
    Color c1 = Color::Red;
    Color c2 = static_cast<Color>(100); // Invalid value
    
    std::cout << "enum_name(Color::Red): " << magic_enum::enum_name(c1) << std::endl;
    std::cout << "enum_name(static_cast<Color>(100)): " << magic_enum::enum_name(c2) << std::endl;
    
    auto safe1 = magic_enum::enum_name_safe(c1);
    auto safe2 = magic_enum::enum_name_safe(c2);
    
    std::cout << "enum_name_safe(Color::Red): " << (safe1 ? *safe1 : "nullopt") << std::endl;
    std::cout << "enum_name_safe(static_cast<Color>(100)): " << (safe2 ? *safe2 : "nullopt") << std::endl;
    
    // Test enum_flags_name and enum_flags_name_safe
    Status s1 = static_cast<Status>(3); // Active | Inactive
    Status s2 = static_cast<Status>(8); // Invalid value
    
    std::cout << "enum_flags_name(Active | Inactive): " << magic_enum::enum_flags_name(s1) << std::endl;
    std::cout << "enum_flags_name(static_cast<Status>(8)): " << magic_enum::enum_flags_name(s2) << std::endl;
    
    auto safe_flags1 = magic_enum::enum_flags_name_safe(s1);
    auto safe_flags2 = magic_enum::enum_flags_name_safe(s2);
    
    std::cout << "enum_flags_name_safe(Active | Inactive): " << (safe_flags1 ? *safe_flags1 : "nullopt") << std::endl;
    std::cout << "enum_flags_name_safe(static_cast<Status>(8)): " << (safe_flags2 ? *safe_flags2 : "nullopt") << std::endl;
    
    // Test formatting
    std::cout << "format_as(Color::Red): " << magic_enum::format_as(c1) << std::endl;
    std::cout << "format_as(static_cast<Color>(100)): " << magic_enum::format_as(c2) << std::endl;
    
    // Test iostream
    std::cout << "iostream output Color::Red: " << c1 << std::endl;
    std::cout << "iostream output static_cast<Color>(100): " << c2 << std::endl;
    
    return 0;
}