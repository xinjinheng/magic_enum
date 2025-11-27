#pragma once

#include <stdexcept>
#include <string>
#include <typeinfo>
#include <source_location>
#include <utility>

namespace magic_enum {

// Forward declarations
namespace detail {
std::string demangle(const char* name);
}

// Base class for all magic_enum exceptions
class magic_enum_error : public std::runtime_error {
public:
  explicit magic_enum_error(std::string message, const std::source_location& location = std::source_location::current())
      : std::runtime_error(std::move(message)), location_(location) {}

  const std::source_location& location() const noexcept { return location_; }

private:
  std::source_location location_;
};

// Null enum pointer error
class NullEnumPointerError : public magic_enum_error {
public:
  explicit NullEnumPointerError(const std::source_location& location = std::source_location::current())
      : magic_enum_error("Null enum pointer provided", location) {}
};

// Enum type mismatch error
class EnumTypeMismatchError : public magic_enum_error {
public:
  explicit EnumTypeMismatchError(std::string expected_type, std::string actual_type,
                                 const std::source_location& location = std::source_location::current())
      : magic_enum_error("Enum type mismatch: expected " + std::move(expected_type) + ", got " + std::move(actual_type), location) {}

  template <typename Expected, typename Actual>
  static EnumTypeMismatchError make(const std::source_location& location = std::source_location::current()) {
    return EnumTypeMismatchError(detail::demangle(typeid(Expected).name()), detail::demangle(typeid(Actual).name()), location);
  }
};

// Enum value out of range error
class EnumValueOutOfRangeError : public magic_enum_error {
public:
  explicit EnumValueOutOfRangeError(std::string enum_type, std::string value, std::string range,
                                    const std::source_location& location = std::source_location::current())
      : magic_enum_error("Enum value out of range: enum " + std::move(enum_type) + ", value " + std::move(value) + ", valid range " + std::move(range), location) {}

  template <typename Enum>
  static EnumValueOutOfRangeError make(typename std::underlying_type_t<Enum> value,
                                       typename std::underlying_type_t<Enum> min,
                                       typename std::underlying_type_t<Enum> max,
                                       const std::source_location& location = std::source_location::current()) {
    return EnumValueOutOfRangeError(detail::demangle(typeid(Enum).name()), std::to_string(value),
                                    "[" + std::to_string(min) + ", " + std::to_string(max) + "]", location);
  }
};

// ASCII conversion error
class AsciiConversionError : public magic_enum_error {
public:
  explicit AsciiConversionError(std::string message, const std::source_location& location = std::source_location::current())
      : magic_enum_error(std::move(message), location) {}
};

// Enum reflection not supported error
class EnumReflectionNotSupportedError : public magic_enum_error {
public:
  explicit EnumReflectionNotSupportedError(std::string enum_type,
                                           const std::source_location& location = std::source_location::current())
      : magic_enum_error("Enum reflection not supported for type " + std::move(enum_type), location) {}

  template <typename Enum>
  static EnumReflectionNotSupportedError make(const std::source_location& location = std::source_location::current()) {
    return EnumReflectionNotSupportedError(detail::demangle(typeid(Enum).name()), location);
  }
};

// Error formatter utility class
class EnumErrorFormatter {
public:
  static std::string format(const magic_enum_error& error) {
    std::string result;
    result += "magic_enum error: ";
    result += error.what();
    result += "\nLocation: ";
    result += error.location().file_name();
    result += ":";
    result += std::to_string(error.location().line());
    result += " (function: ";
    result += error.location().function_name();
    result += ")";
    return result;
  }
};

} // namespace magic_enum
