#pragma once

#include "magic_enum/error_code.hpp"

namespace magic_enum {

inline const char* MagicEnumErrorCategory::name() const noexcept {
  return "magic_enum";
}

inline std::string MagicEnumErrorCategory::message(int ev) const {
  switch (static_cast<MagicEnumErrc>(ev)) {
    case MagicEnumErrc::Success:
      return "Success";
    case MagicEnumErrc::NullEnumPointer:
      return "Null enum pointer";
    case MagicEnumErrc::EnumTypeMismatch:
      return "Enum type mismatch";
    case MagicEnumErrc::EnumValueOutOfRange:
      return "Enum value out of range";
    case MagicEnumErrc::AsciiConversionFailed:
      return "ASCII conversion failed";
    case MagicEnumErrc::EnumReflectionNotSupported:
      return "Enum reflection not supported";
    case MagicEnumErrc::DuplicateEnumValue:
      return "Duplicate enum value";
    case MagicEnumErrc::IntegerOverflow:
      return "Integer overflow";
    case MagicEnumErrc::InvalidEnumName:
      return "Invalid enum name";
    case MagicEnumErrc::InvalidBitwiseOperation:
      return "Invalid bitwise operation";
    default:
      return "Unknown magic_enum error";
  }
}

inline std::error_condition MagicEnumErrorCategory::default_error_condition(int ev) const noexcept {
  return std::error_condition(ev, *this);
}

inline const MagicEnumErrorCategory& MagicEnumErrorCategory::instance() noexcept {
  static MagicEnumErrorCategory instance;
  return instance;
}

} // namespace magic_enum
