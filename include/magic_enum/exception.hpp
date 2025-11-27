#pragma once

#include <stdexcept>
#include <string>
#include <typeinfo>
#include <source_location>
#include <utility>

#include "magic_enum/magic_enum.hpp"

namespace magic_enum {

// Forward declaration
class EnumErrorFormatter;

// Base exception class for all magic_enum exceptions
class MagicEnumError : public std::runtime_error {
public:
  explicit MagicEnumError(const std::string& message,
                         const std::source_location& location = std::source_location::current())
      : std::runtime_error(format_message(message, location)), location_(location) {}

  explicit MagicEnumError(const char* message,
                         const std::source_location& location = std::source_location::current())
      : std::runtime_error(format_message(std::string(message), location)), location_(location) {}

  [[nodiscard]] const std::source_location& location() const noexcept { return location_; }

private:
  static std::string format_message(const std::string& message, const std::source_location& location) {
    return message + " at " + location.file_name() + ":" + std::to_string(location.line());
  }

  std::source_location location_;
};

// Exception thrown when a null pointer is passed to an enum function
class NullEnumPointerError : public MagicEnumError {
public:
  explicit NullEnumPointerError(const std::string& operation,
                               const std::source_location& location = std::source_location::current())
      : MagicEnumError("Null enum pointer error in operation: " + operation, location) {}
};

// Exception thrown when enum types do not match
class EnumTypeMismatchError : public MagicEnumError {
public:
  template <typename E1, typename E2>
  explicit EnumTypeMismatchError(const std::string& operation,
                                 const std::source_location& location = std::source_location::current())
      : MagicEnumError(format_message<E1, E2>(operation), location) {}

private:
  template <typename E1, typename E2>
  static std::string format_message(const std::string& operation) {
    return "Enum type mismatch in operation: " + operation + 
           ". Expected: " + std::string(typeid(E1).name()) + 
           ", Actual: " + std::string(typeid(E2).name());
  }
};

// Exception thrown when enum value is out of range
class EnumValueOutOfRangeError : public MagicEnumError {
public:
  template <typename E>
  explicit EnumValueOutOfRangeError(typename std::underlying_type_t<E> value,
                                   const std::source_location& location = std::source_location::current())
      : MagicEnumError(format_message<E>(value), location) {}

private:
  template <typename E>
  static std::string format_message(typename std::underlying_type_t<E> value) {
    return "Enum value out of range. Enum type: " + std::string(typeid(E).name()) + 
           ", Value: " + std::to_string(value) + 
           ", Valid range: [" + std::to_string(magic_enum::enum_min<E>()) + 
           ", " + std::to_string(magic_enum::enum_max<E>()) + "]";
  }
};

// Exception thrown when ASCII conversion fails
class AsciiConversionError : public MagicEnumError {
public:
  explicit AsciiConversionError(const std::string& message,
                               const std::source_location& location = std::source_location::current())
      : MagicEnumError("ASCII conversion error: " + message, location) {}
};

// Exception thrown when enum reflection is not supported
class EnumReflectionNotSupportedError : public MagicEnumError {
public:
  template <typename E>
  explicit EnumReflectionNotSupportedError(const std::source_location& location = std::source_location::current())
      : MagicEnumError(format_message<E>(), location) {}

private:
  template <typename E>
  static std::string format_message() {
    return "Enum reflection not supported for type: " + std::string(typeid(E).name()) + 
           ". The enum may be too large, have non-contiguous values, or be defined in an unsupported scope.";
  }
};

// Error formatter class for enhancing exception messages
class EnumErrorFormatter {
public:
  template <typename E>
  static std::string format_enum_info(const E& value) {
    return "Enum type: " + std::string(typeid(E).name()) + 
           ", Value: " + std::to_string(static_cast<typename std::underlying_type_t<E>>(value)) + 
           ", Name: " + (magic_enum::enum_name(value) ? std::string(magic_enum::enum_name(value)) : "<unknown>");
  }

  template <typename E>
  static std::string format_enum_range() {
    return "Enum type: " + std::string(typeid(E).name()) + 
           ", Range: [" + std::to_string(magic_enum::enum_min<E>()) + 
           ", " + std::to_string(magic_enum::enum_max<E>()) + "]";
  }

  static std::string format_operation(const std::string& operation_name,
                                     const std::string& input_info = "") {
    return "Operation: " + operation_name + (input_info.empty() ? "" : ", Input: " + input_info);
  }
};

// Debug information function
#if defined(MAGIC_ENUM_OPT_ENABLE_EXCEPTIONS) && MAGIC_ENUM_OPT_ENABLE_EXCEPTIONS

namespace detail {

template <typename E>
struct enum_debug_info_impl {
  static std::string get() {
    if (!magic_enum::enum_entries<E>().empty()) {
      std::string info = "Enum type: " + std::string(typeid(E).name()) + "\n";
      info += "Underlying type: " + std::string(typeid(typename std::underlying_type_t<E>).name()) + "\n";
      info += "Range: [" + std::to_string(magic_enum::enum_min<E>()) + ", " + std::to_string(magic_enum::enum_max<E>()) + "]\n";
      info += "Size: " + std::to_string(magic_enum::enum_count<E>()) + " entries\n";
      info += "Entries:\n";
      for (const auto& entry : magic_enum::enum_entries<E>()) {
        info += "  " + std::string(entry.name) + " = " + std::to_string(static_cast<typename std::underlying_type_t<E>>(entry.value)) + "\n";
      }
      return info;
    } else {
      return "Enum type: " + std::string(typeid(E).name()) + "\nReflection not supported.\n";
    }
  }
};

} // namespace detail

// Returns debug information about the enum type
// Throws: None
// Note: This function is safe to call even if reflection is not supported for the enum
// It will simply indicate that reflection is not supported in the output

template <typename E>
std::string enum_debug_info() {
  static_assert(magic_enum::is_enum_v<E>, "E must be an enum type");
  return detail::enum_debug_info_impl<E>::get();
}

#endif // MAGIC_ENUM_OPT_ENABLE_EXCEPTIONS

} // namespace magic_enum
