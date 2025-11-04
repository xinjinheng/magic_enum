//  __  __             _        ______                          _____ 
// |  \/  |           (_)      |  ____|                        / ____|_
// | \  / | __ _  __ _ _  ___  | |__   _ __  _   _ _ __ ___   | |   _| |_ _| |_
// | |\/| |/ _` |/ _` | |/ __| |  __| | '_ \| | | | '_ ` _ \  | |  |_   _|_   _|
// | |  | | (_| | (_| | | (__  | |____| | | | |_| | | | | | | | |____|_|   |_|
// |_|  |_|\__,_|\__, |_|\___| |______|_| |_|\__,_|_| |_| |_|  \_____| 
//                __/ | https://github.com/Neargye/magic_enum
//               |___/  version 0.9.7
//
// Licensed under the MIT License <http://opensource.org/licenses/MIT>.
// SPDX-License-Identifier: MIT
// Copyright (c) 2019 - 2024 Daniil Goncharov <neargye@gmail.com>.
//
// Permission is hereby  granted, free of charge, to any  person obtaining a copy
// of this software and associated  documentation files (the "Software"), to deal
// in the Software  without restriction, including without  limitation the rights
// to  use, copy,  modify, merge,  publish, distribute,  sublicense, and/or  sell
// copies  of  the Software,  and  to  permit persons  to  whom  the Software  is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE  IS PROVIDED "AS  IS", WITHOUT WARRANTY  OF ANY KIND,  EXPRESS OR
// IMPLIED,  INCLUDING BUT  NOT  LIMITED TO  THE  WARRANTIES OF  MERCHANTABILITY,
// FITNESS FOR  A PARTICULAR PURPOSE AND  NONINFRINGEMENT. IN NO EVENT  SHALL THE
// AUTHORS  OR COPYRIGHT  HOLDERS  BE  LIABLE FOR  ANY  CLAIM,  DAMAGES OR  OTHER
// LIABILITY, WHETHER IN AN ACTION OF  CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE  OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#ifndef NEARGYE_MAGIC_ENUM_VALIDATION_HPP
#define NEARGYE_MAGIC_ENUM_VALIDATION_HPP

#include "magic_enum.hpp"

#include <type_traits>
#include <limits>
#include <string_view>

namespace magic_enum {

namespace detail {

// 检查一个值是否是2的幂
 template <typename T>
 constexpr bool is_power_of_two(T value) noexcept {
   return value != 0 && (value & (value - 1)) == 0;
 }

// 检查枚举值是否唯一
 template <typename E, enum_subtype S = subtype_v<E>, std::size_t... I>
 constexpr bool has_unique_values_impl(std::index_sequence<I...>) noexcept {
   constexpr auto values = values_v<E, S>;
   return ((I == 0 || values[I] != values[I-1]) && ...);
 }

 template <typename E, enum_subtype S = subtype_v<E>>
 constexpr bool has_unique_values() noexcept {
   return has_unique_values_impl<E, S>(std::make_index_sequence<count_v<E, S>>{});
 }

// 检查枚举名称是否唯一
 template <typename E, enum_subtype S = subtype_v<E>, std::size_t... I>
 constexpr bool has_unique_names_impl(std::index_sequence<I...>) noexcept {
   constexpr auto names = names_v<E, S>;
   return ((I == 0 || names[I] != names[I-1]) && ...);
 }

 template <typename E, enum_subtype S = subtype_v<E>>
 constexpr bool has_unique_names() noexcept {
   return has_unique_names_impl<E, S>(std::make_index_sequence<count_v<E, S>>{});
 }

// 检查枚举名称是否符合全大写命名规范
 template <typename E, enum_subtype S = subtype_v<E>, std::size_t... I>
 constexpr bool has_uppercase_names_impl(std::index_sequence<I...>) noexcept {
   constexpr auto names = names_v<E, S>;
   auto check_name = [](string_view name) constexpr -> bool {
     for (char c : name) {
       if (!std::isupper(static_cast<unsigned char>(c)) && c != '_') {
         return false;
       }
     }
     return true;
   };
   return (check_name(names[I]) && ...);
 }

 template <typename E, enum_subtype S = subtype_v<E>>
 constexpr bool has_uppercase_names() noexcept {
   return has_uppercase_names_impl<E, S>(std::make_index_sequence<count_v<E, S>>{});
 }

// 检查flags枚举的每个值都是2的幂
 template <typename E, enum_subtype S = subtype_v<E>, std::size_t... I>
 constexpr bool has_flags_power_of_two_impl(std::index_sequence<I...>) noexcept {
   constexpr auto values = values_v<E, S>;
   return (is_power_of_two(static_cast<underlying_type_t<E>>(values[I])) && ...);
 }

 template <typename E, enum_subtype S = subtype_v<E>>
 constexpr bool has_flags_power_of_two() noexcept {
   static_assert(S == enum_subtype::flags, "magic_enum::detail::has_flags_power_of_two requires flags subtype.");
   return has_flags_power_of_two_impl<E, S>(std::make_index_sequence<count_v<E, S>>{});
 }

} // namespace magic_enum::detail

// 编译期断言工具

// 确保flags枚举的每个值都是2的幂
template <typename E>
constexpr void static_assert_flags_power_of_two() noexcept {
  static_assert(detail::subtype_v<E> == detail::enum_subtype::flags, "magic_enum::static_assert_flags_power_of_two requires flags enum.");
  static_assert(detail::has_flags_power_of_two<E>(), "magic_enum::static_assert_flags_power_of_two: All flags enum values must be powers of two.");
}

// 禁止枚举值重复定义
template <typename E>
constexpr void static_assert_unique_enum_values() noexcept {
  static_assert(detail::has_unique_values<E>(), "magic_enum::static_assert_unique_enum_values: Enum values must be unique.");
}

// 禁止枚举名称重复定义
template <typename E>
constexpr void static_assert_unique_enum_names() noexcept {
  static_assert(detail::has_unique_names<E>(), "magic_enum::static_assert_unique_enum_names: Enum names must be unique.");
}

// 检查枚举名称是否符合全大写命名规范
template <typename E>
constexpr void static_assert_uppercase_enum_names() noexcept {
  static_assert(detail::has_uppercase_names<E>(), "magic_enum::static_assert_uppercase_enum_names: Enum names must be uppercase with underscores.");
}

// 检查枚举是否有有效范围
template <typename E>
constexpr void static_assert_enum_range() noexcept {
  static_assert(detail::is_reflected_v<E>, "magic_enum::static_assert_enum_range: Enum must be reflected.");
}

// 组合检查：确保枚举定义符合所有推荐规范
template <typename E>
constexpr void static_assert_enum_valid() noexcept {
  static_assert_enum_range<E>();
  static_assert_unique_enum_values<E>();
  static_assert_unique_enum_names<E>();
  static_assert_uppercase_enum_names<E>();
  
  if constexpr (detail::subtype_v<E> == detail::enum_subtype::flags) {
    static_assert_flags_power_of_two<E>();
  }
}

} // namespace magic_enum

#endif // NEARGYE_MAGIC_ENUM_VALIDATION_HPP