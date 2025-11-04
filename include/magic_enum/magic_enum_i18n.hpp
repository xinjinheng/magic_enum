//  __  __             _        ______                          _____ 
// |  \/  |           (_)      |  ____|                        / ____|_     _
// | \  / | __ _  __ _ _  ___  | |__   _ __  _   _ _ __ ___   | |   _| |_ _| |_
// | |\/| |/ _` |/ _` | |/ __| |  __| | '_ \| | | | '_ ` _ \  | |  |_   _|_   _|
// | |  | | (_| | (_| | | (__  | |____| | | | |_| | | | | | | | |____|_|   |_|
// |_|  |_|\__,_|\__, |_|\___| |______|_| |_|\__,_|_| |_| |_|  \_____|
//                __/ | https://github.com/Neargye/magic_enum
//               |___/  version 0.9.7

#ifndef NEARGYE_MAGIC_ENUM_I18N_HPP
#define NEARGYE_MAGIC_ENUM_I18N_HPP

#include "magic_enum.hpp"

#include <array>
#include <type_traits>

namespace magic_enum {

// 多语言支持命名空间
namespace i18n {

// 语言标签类型，用于标识不同的语言
struct LanguageTag {
  const char* name;
};

// 预定义一些常见的语言标签
inline constexpr LanguageTag English{"en"};
inline constexpr LanguageTag Chinese{"zh"};
inline constexpr LanguageTag French{"fr"};
inline constexpr LanguageTag German{"de"};
inline constexpr LanguageTag Spanish{"es"};
inline constexpr LanguageTag Japanese{"ja"};
inline constexpr LanguageTag Korean{"ko"};
inline constexpr LanguageTag Russian{"ru"};

// 多语言名称映射的基类模板
// 必须为每个枚举类型和语言类型特化此模板
 template <typename E, typename Language, typename = void>
 struct EnumNames {
   // 默认实现，返回空数组
   static constexpr std::array<string_view, 0> values{};
 };

// 辅助函数，用于获取指定语言的枚举名称
 template <typename E, typename Language, E Value>
 constexpr string_view enum_name_i18n() noexcept {
   using D = std::decay_t<E>;
   constexpr auto names = EnumNames<D, Language>::values;
   constexpr auto index = enum_index<Value>();
   static_assert(index < names.size(), "magic_enum::i18n::enum_name_i18n: Language not supported for this enum value");
   return names[*index];
 }

// 辅助函数，用于获取指定语言的枚举名称（运行时版本）
 template <typename E, typename Language>
 constexpr string_view enum_name_i18n(E value) noexcept {
   using D = std::decay_t<E>;
   constexpr auto names = EnumNames<D, Language>::values;
   if (const auto index = enum_index<D>(value)) {
     if (*index < names.size()) {
       return names[*index];
     }
   }
   return {}; // 未找到对应的语言名称
 }

// 用户可以通过特化此模板来为枚举类型添加多语言支持
// 示例：
// enum class Color { Red, Green, Blue };
// 
// template <>
// struct EnumNames<Color, i18n::Chinese> {
//   static constexpr std::array<string_view, 3> values = {"红色", "绿色", "蓝色"};
// };
// 
// template <>
// struct EnumNames<Color, i18n::French> {
//   static constexpr std::array<string_view, 3> values = {"Rouge", "Vert", "Bleu"};
// };

} // namespace i18n

// 为了方便使用，在magic_enum命名空间下提供一个别名
 template <typename E, typename Language, E Value>
 constexpr string_view enum_name() noexcept {
   return i18n::enum_name_i18n<E, Language, Value>();
 }

// 运行时版本的多语言枚举名称查询
 template <typename E, typename Language>
 constexpr string_view enum_name(E value) noexcept {
   return i18n::enum_name_i18n<E, Language>(value);
 }

} // namespace magic_enum

#endif // NEARGYE_MAGIC_ENUM_I18N_HPP
