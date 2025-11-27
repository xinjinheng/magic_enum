#pragma once

#include <system_error>

namespace magic_enum {

// Error codes for magic_enum operations
enum class MagicEnumErrc {
  // Success
  Success = 0,

  // Null pointer errors
  NullEnumPointer = 1,

  // Type mismatch errors
  EnumTypeMismatch = 2,

  // Out of range errors
  EnumValueOutOfRange = 3,

  // Conversion errors
  AsciiConversionFailed = 4,

  // Reflection support errors
  EnumReflectionNotSupported = 5,

  // Duplicate enum values
  DuplicateEnumValue = 6,

  // Integer overflow errors
  IntegerOverflow = 7,

  // Invalid enum name
  InvalidEnumName = 8,

  // Bitwise operation errors
  InvalidBitwiseOperation = 9
};

// Error category for magic_enum errors
class MagicEnumErrorCategory : public std::error_category {
public:
  [[nodiscard]] const char* name() const noexcept override;
  [[nodiscard]] std::string message(int ev) const override;
  [[nodiscard]] std::error_condition default_error_condition(int ev) const noexcept override;

  // Singleton instance
  static const MagicEnumErrorCategory& instance() noexcept;
};

// Make MagicEnumErrc compatible with std::error_code
inline std::error_code make_error_code(MagicEnumErrc errc) noexcept {
  return std::error_code(static_cast<int>(errc), MagicEnumErrorCategory::instance());
}

// Make MagicEnumErrc compatible with std::error_condition
inline std::error_condition make_error_condition(MagicEnumErrc errc) noexcept {
  return std::error_condition(static_cast<int>(errc), MagicEnumErrorCategory::instance());
}

} // namespace magic_enum

// Register MagicEnumErrc as an error code enum
namespace std {
  template<>
  struct is_error_code_enum<magic_enum::MagicEnumErrc> : true_type {};

  template<>
  struct is_error_condition_enum<magic_enum::MagicEnumErrc> : true_type {};
}
