// __  __             _        ______                          _____ 
// |  \/  |           (_)      |  ____|                        / ____|_     _
// | \  / | __ _  __ _ _  ___  | |__   _ __  _   _ _ __ ___   | |   _| |_ _| |_
// | |\/| |/ _` |/ _` | |/ __| |  __| | '_ \| | | | '_ ` _ \  | |  |_   _|_   _|
// | |  | | (_| | (_| | | (__  | |____| | | | |_| | | | | | | | |____|_|   |_|  
// |_|  |_|\__,_|\__, |_|\___| |______|_| |_|\__,_|_| |_| |_|  \_____|        
//                __/ |       
//               |___/        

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

#include <magic_enum/magic_enum.hpp>
#include <magic_enum/exception.hpp>
#include <magic_enum/error_code.hpp>

#include <iostream>
#include <string>
#include <system_error>

using namespace magic_enum;

// Example enum for testing
enum class Color {
  Red = 0,
  Green = 1,
  Blue = 2
};

// Example enum with out of range values
enum class Number {
  One = 1,
  Two = 2,
  Three = 3
};

// Example enum with duplicate values
enum class DuplicateEnum {
  A = 1,
  B = 2,
  C = 1 // Duplicate value
};

// Example enum with non-ASCII name
enum class NonAsciiEnum {
  Hello = 1,
  世界 = 2, // Non-ASCII name
  Goodbye = 3
};

// Example of using magic_enum with exceptions
template <typename E>
void safe_enum_cast_example(int value) {
  try {
    // Enable exceptions for this function
    [[maybe_unused]] auto e = enum_cast<E>(value).value();
    std::cout << "safe_enum_cast_example: Successfully cast value " << value << " to enum\n";
  } catch (const EnumValueOutOfRangeError<E>& ex) {
    std::cerr << "safe_enum_cast_example: EnumValueOutOfRangeError - " << ex.what() << "\n";
  } catch (const MagicEnumError& ex) {
    std::cerr << "safe_enum_cast_example: MagicEnumError - " << ex.what() << "\n";
  } catch (const std::exception& ex) {
    std::cerr << "safe_enum_cast_example: std::exception - " << ex.what() << "\n";
  }
}

// Example of using magic_enum with error codes
template <typename E>
void error_code_enum_cast_example(int value) {
  auto result = enum_cast<E>(value);
  if (result.has_value()) {
    std::cout << "error_code_enum_cast_example: Successfully cast value " << value << " to enum\n";
  } else {
    std::error_code ec = result.error();
    std::cerr << "error_code_enum_cast_example: Error - " << ec.message() << " (code: " << ec.value() << ")\n";
  }
}

// Example of using enum_debug_info
void debug_info_example() {
  std::cout << "\nenum_debug_info_example:\n";
  std::cout << enum_debug_info<Color>();
  std::cout << "\n";
  std::cout << enum_debug_info<Number>();
}

// Example of handling null pointer errors
void null_pointer_example() {
  try {
    const char* null_name = nullptr;
    // This will throw NullEnumPointerError
    [[maybe_unused]] auto e = enum_cast<Color>(null_name).value();
  } catch (const NullEnumPointerError& ex) {
    std::cerr << "\nnull_pointer_example: NullEnumPointerError - " << ex.what() << "\n";
  }
}

// Example of handling duplicate enum values
void duplicate_value_example() {
  std::cout << "\nduplicate_value_example:\n";
  std::cout << enum_debug_info<DuplicateEnum>();
}

// Example of handling non-ASCII enum names
void non_ascii_example() {
  std::cout << "\nnon_ascii_example:\n";
  std::cout << enum_debug_info<NonAsciiEnum>();
}

int main() {
  std::cout << "magic_enum exception handling example\n";
  std::cout << "Version: " << MAGIC_ENUM_VERSION_STRING << "\n\n";

  // Test safe enum cast with valid value
  safe_enum_cast_example<Color>(1);

  // Test safe enum cast with invalid value
  safe_enum_cast_example<Color>(10);

  // Test error code enum cast with valid value
  error_code_enum_cast_example<Number>(2);

  // Test error code enum cast with invalid value
  error_code_enum_cast_example<Number>(10);

  // Test debug info
  debug_info_example();

  // Test null pointer handling
  null_pointer_example();

  // Test duplicate value handling
  duplicate_value_example();

  // Test non-ASCII handling
  non_ascii_example();

  std::cout << "\nExample completed successfully!\n";
  return 0;
}
