#pragma once

#include <system_error>
#include <string>

namespace magic_enum {

// Error codes for magic_enum library
enum class error_code {
  success = 0,
  null_enum_pointer,
  enum_type_mismatch,
  enum_value_out_of_range,
  ascii_conversion_error,
  enum_reflection_not_supported,
  unknown_error
};

// Error category for magic_enum
bool operator==(const std::error_code& lhs, error_code rhs) noexcept;
bool operator!=(const std::error_code& lhs, error_code rhs) noexcept;
bool operator==(error_code lhs, const std::error_code& rhs) noexcept;
bool operator!=(error_code lhs, const std::error_code& rhs) noexcept;

namespace detail {

class magic_enum_error_category : public std::error_category {
public:
  const char* name() const noexcept override;
  std::string message(int ev) const override;
};

const std::error_category& magic_enum_category() noexcept;

} // namespace detail

std::error_code make_error_code(error_code e) noexcept;

} // namespace magic_enum

namespace std {

template<>
struct is_error_code_enum<magic_enum::error_code> : public true_type {};

} // namespace std
