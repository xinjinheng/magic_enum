#include <magic_enum.hpp>
#include <magic_enum_containers.hpp>
#include <iostream>
#include <stdexcept>
#include <cassert>

// 定义测试枚举
enum class TestEnum { Value1, Value2, Value3, Value4 };
enum class TestFlags { Flag1 = 1 << 0, Flag2 = 1 << 1, Flag3 = 1 << 2 };

MAGIC_ENUM_DEFINE_FLAG_OPERATORS(TestFlags)

void test_enum_values_safe() {
    std::cout << "Testing enum_values_safe...\n";
    
    try {
        auto values = magic_enum::enum_values_safe<TestEnum>();
        assert(values.size() == 4);
        assert(values.at(0) == TestEnum::Value1);
        assert(values.at(1) == TestEnum::Value2);
        assert(values.at(2) == TestEnum::Value3);
        assert(values.at(3) == TestEnum::Value4);
        std::cout << "  ✓ Basic access works\n";
        
        // 测试越界访问
        try {
            values.at(4);
            assert(false && "Should have thrown exception for out of range access");
        } catch (const magic_enum::EnumValueOutOfRangeError<TestEnum>& e) {
            std::cout << "  ✓ Out of range access throws EnumValueOutOfRangeError\n";
            assert(e.value() == 4);
        }
        
        // 测试front()和back()
        assert(values.front() == TestEnum::Value1);
        assert(values.back() == TestEnum::Value4);
        std::cout << "  ✓ front() and back() work\n";
        
    } catch (const std::exception& e) {
        std::cerr << "  ✗ Exception: " << e.what() << std::endl;
        assert(false);
    }
}

void test_enum_names_safe() {
    std::cout << "Testing enum_names_safe...\n";
    
    try {
        auto names = magic_enum::enum_names_safe<TestEnum>();
        assert(names.size() == 4);
        assert(names.at(0) == "Value1");
        assert(names.at(1) == "Value2");
        assert(names.at(2) == "Value3");
        assert(names.at(3) == "Value4");
        std::cout << "  ✓ Basic access works\n";
        
        // 测试越界访问
        try {
            names.at(4);
            assert(false && "Should have thrown exception for out of range access");
        } catch (const magic_enum::EnumValueOutOfRangeError<TestEnum>& e) {
            std::cout << "  ✓ Out of range access throws EnumValueOutOfRangeError\n";
            assert(e.value() == 4);
        }
        
    } catch (const std::exception& e) {
        std::cerr << "  ✗ Exception: " << e.what() << std::endl;
        assert(false);
    }
}

void test_enum_entries_safe() {
    std::cout << "Testing enum_entries_safe...\n";
    
    try {
        auto entries = magic_enum::enum_entries_safe<TestEnum>();
        assert(entries.size() == 4);
        assert(entries.at(0).first == TestEnum::Value1 && entries.at(0).second == "Value1");
        assert(entries.at(1).first == TestEnum::Value2 && entries.at(1).second == "Value2");
        assert(entries.at(2).first == TestEnum::Value3 && entries.at(2).second == "Value3");
        assert(entries.at(3).first == TestEnum::Value4 && entries.at(3).second == "Value4");
        std::cout << "  ✓ Basic access works\n";
        
        // 测试越界访问
        try {
            entries.at(4);
            assert(false && "Should have thrown exception for out of range access");
        } catch (const magic_enum::EnumValueOutOfRangeError<TestEnum>& e) {
            std::cout << "  ✓ Out of range access throws EnumValueOutOfRangeError\n";
            assert(e.value() == 4);
        }
        
    } catch (const std::exception& e) {
        std::cerr << "  ✗ Exception: " << e.what() << std::endl;
        assert(false);
    }
}

void test_containers_safe() {
    std::cout << "Testing containers::safe...\n";
    
    try {
        // 测试enum_values
        auto values = magic_enum::containers::safe::enum_values<TestEnum>();
        assert(values.size() == 4);
        assert(values[0] == TestEnum::Value1);
        std::cout << "  ✓ enum_values works\n";
        
        // 测试enum_names
        auto names = magic_enum::containers::safe::enum_names<TestEnum>();
        assert(names.size() == 4);
        assert(names[0] == "Value1");
        std::cout << "  ✓ enum_names works\n";
        
        // 测试enum_entries
        auto entries = magic_enum::containers::safe::enum_entries<TestEnum>();
        assert(entries.size() == 4);
        assert(entries[0].first == TestEnum::Value1 && entries[0].second == "Value1");
        std::cout << "  ✓ enum_entries works\n";
        
        // 测试enum_flags_values
        auto flags_values = magic_enum::containers::safe::enum_flags_values<TestFlags>();
        assert(flags_values.size() == 3);
        assert(flags_values[0] == TestFlags::Flag1);
        std::cout << "  ✓ enum_flags_values works\n";
        
    } catch (const std::exception& e) {
        std::cerr << "  ✗ Exception: " << e.what() << std::endl;
        assert(false);
    }
}

void test_array_safe() {
    std::cout << "Testing array_safe...\n";
    
    try {
        // 创建一个数组
        magic_enum::containers::safe::array<TestEnum, int> arr = {10, 20, 30, 40};
        assert(arr.size() == 4);
        assert(arr[TestEnum::Value1] == 20);
        assert(arr.at(TestEnum::Value2) == 30);
        std::cout << "  ✓ Basic array access works\n";
        
        // 测试越界访问
        try {
            arr.at(static_cast<TestEnum>(4));
            assert(false && "Should have thrown exception for out of range enum value");
        } catch (const magic_enum::EnumValueOutOfRangeError<TestEnum>& e) {
            std::cout << "  ✓ Out of range enum value throws EnumValueOutOfRangeError\n";
            assert(e.value() == 4);
        }
        
        // 测试get函数
        assert(magic_enum::containers::safe::get<1>(arr) == 20);
        assert(magic_enum::containers::safe::get(arr, TestEnum::Value3) == 40);
        std::cout << "  ✓ get function works\n";
        
        // 测试get函数越界
        try {
            magic_enum::containers::safe::get<4>(arr);
            assert(false && "Should have thrown exception for out of range index");
        } catch (const std::out_of_range& e) {
            std::cout << "  ✓ Out of range index throws out_of_range\n";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "  ✗ Exception: " << e.what() << std::endl;
        assert(false);
    }
}

void test_bitset_safe() {
    std::cout << "Testing bitset_safe...\n";
    
    try {
        // 创建一个bitset
        magic_enum::containers::safe::bitset<TestFlags> bits;
        bits.set(TestFlags::Flag1);
        bits.set(TestFlags::Flag3);
        assert(bits.test(TestFlags::Flag1) == true);
        assert(bits.test(TestFlags::Flag2) == false);
        assert(bits.test(TestFlags::Flag3) == true);
        std::cout << "  ✓ Basic bitset operations work\n";
        
        // 测试越界访问
        try {
            bits.test(static_cast<TestFlags>(8)); // 超出范围的值
            assert(false && "Should have thrown exception for out of range enum value");
        } catch (const magic_enum::EnumValueOutOfRangeError<TestFlags>& e) {
            std::cout << "  ✓ Out of range enum value throws EnumValueOutOfRangeError\n";
            assert(e.value() == 8);
        }
        
        // 测试从字符串构造
        magic_enum::containers::safe::bitset<TestFlags> bits2("Flag1|Flag3");
        assert(bits2 == bits);
        std::cout << "  ✓ Bitset from string works\n";
        
        // 测试无效字符串
        try {
            magic_enum::containers::safe::bitset<TestFlags> bits3("InvalidFlag");
            assert(false && "Should have thrown exception for invalid flag string");
        } catch (const std::invalid_argument& e) {
            std::cout << "  ✓ Invalid flag string throws invalid_argument\n";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "  ✗ Exception: " << e.what() << std::endl;
        assert(false);
    }
}

void test_set_safe() {
    std::cout << "Testing set_safe...\n";
    
    try {
        // 创建一个set
        magic_enum::containers::safe::set<TestEnum> s;
        s.insert(TestEnum::Value1);
        s.insert(TestEnum::Value3);
        assert(s.contains(TestEnum::Value1) == true);
        assert(s.contains(TestEnum::Value2) == false);
        assert(s.contains(TestEnum::Value3) == true);
        std::cout << "  ✓ Basic set operations work\n";
        
        // 测试越界访问
        try {
            s.contains(static_cast<TestEnum>(4)); // 超出范围的值
            assert(false && "Should have thrown exception for out of range enum value");
        } catch (const magic_enum::EnumValueOutOfRangeError<TestEnum>& e) {
            std::cout << "  ✓ Out of range enum value throws EnumValueOutOfRangeError\n";
            assert(e.value() == 4);
        }
        
        // 测试插入重复值
        auto [it, inserted] = s.insert(TestEnum::Value1);
        assert(inserted == false);
        std::cout << "  ✓ Inserting duplicate values works\n";
        
    } catch (const std::exception& e) {
        std::cerr << "  ✗ Exception: " << e.what() << std::endl;
        assert(false);
    }
}

int main() {
    std::cout << "Running exception safety tests for magic_enum...\n\n";
    
    test_enum_values_safe();
    test_enum_names_safe();
    test_enum_entries_safe();
    test_containers_safe();
    test_array_safe();
    test_bitset_safe();
    test_set_safe();
    
    std::cout << "\nAll tests passed! ✓\n";
    return 0;
}
