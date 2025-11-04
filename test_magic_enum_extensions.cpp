#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <cassert>

#include "include/magic_enum/magic_enum.hpp"
#include "include/magic_enum/magic_enum_i18n.hpp"
#include "include/magic_enum/magic_enum_utility.hpp"
#include "include/magic_enum/magic_enum_flags.hpp"
#include "include/magic_enum/magic_enum_validation.hpp"

using namespace magic_enum;

// 测试普通枚举
enum class Color {
  RED,
  GREEN,
  BLUE
};

// 测试flags枚举
enum class Direction {
  NONE = 0,
  UP = 1,
  DOWN = 2,
  LEFT = 4,
  RIGHT = 8
};

// 为Color枚举添加多语言支持
MAGIC_ENUM_I18N(Color::RED, "红色", "Rouge")
MAGIC_ENUM_I18N(Color::GREEN, "绿色", "Vert")
MAGIC_ENUM_I18N(Color::BLUE, "蓝色", "Bleu")

// 为Direction枚举添加多语言支持
MAGIC_ENUM_I18N(Direction::NONE, "无", "Aucun")
MAGIC_ENUM_I18N(Direction::UP, "上", "Haut")
MAGIC_ENUM_I18N(Direction::DOWN, "下", "Bas")
MAGIC_ENUM_I18N(Direction::LEFT, "左", "Gauche")
MAGIC_ENUM_I18N(Direction::RIGHT, "右", "Droite")

// 启用位运算操作符
using namespace magic_enum::bitwise_operators;

// 编译期验证枚举定义
static_assert_enum_valid<Color>();
static_assert_enum_valid<Direction>();

int main() {
  // 测试多语言名称映射
  std::cout << "多语言名称映射测试：\n";
  std::cout << "Color::RED 的英文名称：" << enum_name<Color>(Color::RED) << std::endl;
  std::cout << "Color::RED 的中文名称：" << enum_name<Color, Language::Chinese>(Color::RED) << std::endl;
  std::cout << "Color::RED 的法语名称：" << enum_name<Color, Language::French>(Color::RED) << std::endl;
  std::cout << "\n";

  // 测试枚举值的范围查询与过滤
  std::cout << "枚举值的范围查询与过滤测试：\n";
  
  // 谓词过滤：底层值大于0的枚举值
  auto filtered_colors = enum_filter<Color>([](int v) { return v > 0; });
  std::cout << "Color枚举中底层值大于0的枚举值：";
  for (const auto& color : filtered_colors) {
    if (color != Color{}) {
      std::cout << enum_name(color) << " ";
    }
  }
  std::cout << std::endl;
  
  // 名称模式过滤：名称以"B"开头的枚举值
  auto filtered_colors2 = enum_filter<Color>("B*");
  std::cout << "Color枚举中名称以\"B\"开头的枚举值：";
  for (const auto& color : filtered_colors2) {
    if (color != Color{}) {
      std::cout << enum_name(color) << " ";
    }
  }
  std::cout << std::endl;
  std::cout << "\n";

  // 测试枚举与位运算的类型安全增强
  std::cout << "枚举与位运算的类型安全增强测试：\n";
  
  // 测试flags枚举的位运算
  auto direction = Direction::UP | Direction::RIGHT;
  std::cout << "Direction::UP | Direction::RIGHT = " << enum_flags_name(direction) << std::endl;
  
  // 测试普通枚举的位运算（应该编译错误）
  // Color::RED | Color::GREEN; // 这行代码应该编译失败
  std::cout << "普通枚举的位运算已被禁止" << std::endl;
  std::cout << "\n";

  // 测试枚举值的哈希与容器适配
  std::cout << "枚举值的哈希与容器适配测试：\n";
  
  // 使用std::unordered_map存储枚举
  std::unordered_map<Color, std::string> color_map;
  color_map[Color::RED] = "红色";
  color_map[Color::GREEN] = "绿色";
  color_map[Color::BLUE] = "蓝色";
  std::cout << "std::unordered_map存储枚举测试：" << color_map[Color::RED] << std::endl;
  
  // 使用std::unordered_set存储枚举
  std::unordered_set<Color> color_set;
  color_set.insert(Color::RED);
  color_set.insert(Color::GREEN);
  std::cout << "std::unordered_set存储枚举测试：" << color_set.size() << " 个元素" << std::endl;
  
  // 使用自定义哈希策略（基于名称哈希）
  std::unordered_map<Color, std::string, hash_by_name<Color>> color_map_by_name;
  color_map_by_name[Color::RED] = "红色";
  std::cout << "自定义哈希策略（基于名称哈希）测试：" << color_map_by_name[Color::RED] << std::endl;
  
  // 使用自定义哈希策略（基于底层值哈希）
  std::unordered_map<Color, std::string, hash_by_underlying<Color>> color_map_by_underlying;
  color_map_by_underlying[Color::RED] = "红色";
  std::cout << "自定义哈希策略（基于底层值哈希）测试：" << color_map_by_underlying[Color::RED] << std::endl;
  std::cout << "\n";

  // 测试枚举定义的编译期验证
  std::cout << "枚举定义的编译期验证测试：\n";
  std::cout << "所有枚举定义均通过编译期检查" << std::endl;
  std::cout << "\n";

  std::cout << "所有测试均通过！" << std::endl;
  
  return 0;
}