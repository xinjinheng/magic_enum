#include <magic_enum/error_code.hpp>
#include <string>

namespace magic_enum {

bool operator==(const std::error_code& lhs, error_code rhs) noexcept {
  return lhs.category() == detail::magic_enum_category() &&
         lhs.value() == static_cast<int>(rhs);
}

bool operator!=(const std::error_code& lhs, error_code rhs) noexcept {
  return !(lhs == rhs);
}

bool operator==(error_code lhs, const std::error_code& rhs) noexcept {
  return rhs == lhs;
}

bool operator!=(error_code lhs, const std::error_code& rhs) noexcept {
  return !(lhs == rhs);
}

namespace detail {

const char* magic_enum_error_category::name() const noexcept {
  return "magic_enum";
}

std::string magic_enum_error_category::message(int ev) const override {
  switch (static_cast<error_code>(ev)) {
    case error_code::success:
      return "Success";
    case error_code::null_enum_pointer:
      return "Null enum pointer provided";
    case error_code::enum_type_mismatch:
      return "Enum type mismatch";
    case error_code::enum_value_out_of_range:
      return "Enum value out of range";
    case error_code::ascii_conversion_error:
      return "ASCII conversion error";
    case error_code::enum_reflection_not_supported:
      return "Enum reflection not supported";
    default:
      return "Unknown error";
  }
}

const std::error_category& magic_enum_category() noexcept {
  static magic_enum_error_category instance;
  return instance;
}

} // namespace detail

std::error_code make_error_code(error_code e) noexcept {
  return std::error_code(static_cast<int>(e), detail::magic_enum_category());
}

} // namespace magic_enum
