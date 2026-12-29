# C++ 代码风格规范

项目：`rabbitlog`  
C++ 标准：C++26  
许可证：GPL 3.0

格式由仓库的 `.clang-format` 强制执行；以下规则描述机械格式化之外的约定。

---

## 1. 命名约定

| 元素 | 模式 | 示例 |
|------|------|------|
| 命名空间 | 小写、短片段 | `rbb::colorstd`、`rbb::format`、`rbb::test::lib` |
| 类 / 结构体 | `PascalCase` | `ColorParams`、`FormatJson`、`FormatXML` |
| 函数 / 方法 | `lowerCamelCase` | `build()`、`colorString()`、`timeString()`、`colorstdTestMain()` |
| 参数 / 局部变量 | `lower_snake_case` | `params`、`target`、`bold_font`、`msgstr` |
| 私有数据成员 | `lower_snake_case`（无前缀） | `reset`、`dark`、`red` |
| 内部常量 | `UPPER_SNAKE_CASE` | `LOG_WRITE_FILE_PATH`、`SPACE_04` |
| 项目类型别名 | 小写缩写 | `str`、`stv`、`i32`、`u32`、`smp` |
| 头文件保护宏 | `RBB_<NAME>_HPP` | `RBB_COLORSTD_HPP` |
| 宏 | `UPPER_SNAKE_CASE` | `UNIT_TEST_MODE` |

- 在项目代码中使用 `rbb_logtype.hpp` 中的项目别名：
  `stv` = `std::string_view`，`str` = `std::string`，`i32` = `int`，
  `u32` = `unsigned int`，`smp` = `std::unordered_map<str, str>`。
- 代码库中出现的命名空间末级缩写：`cfg`（config）、
  `k`（keys）、`v`（values）、`o`（output constants）、`ife`（test interface）、
  `lib`（test library）。
- 函数和方法使用 `lowerCamelCase`：单个词时全部小写
  （`build()`、`format()`），多个词时首词小写、后续词首字母大写
  （`colorString()`、`timeString()`）。构造函数、析构函数、运算符等语言定义的
  特殊成员不受此限制。

## 2. 类型与常量

### 项目别名

在 `rbb/inc/rbb_logtype.hpp` 中集中定义共享基础类型别名：

```cpp
namespace rbb
{
    using stv = std::string_view;
    using str = std::string;
    using u32 = unsigned int;
    using i32 = int;
    using smp = std::unordered_map<str, str>;
} // namespace rbb
```

### 常量

使用 `inline constexpr` 和项目字符串视图类型，并按用途分组在嵌套命名空间中：

```cpp
namespace rbb::wordstd::cfg::k
{
    inline constexpr stv LOG_FILE_OUTPUT_MODE{"LOG_FILE_OUTPUT_MODE"};
} // namespace rbb::wordstd::cfg::k
```

- 名称使用 `UPPER_SNAKE_CASE`。
- 值使用花括号初始化。
- 当有助于说明取值含义时，允许按组对齐行尾注释。
- 常量优先使用 `inline constexpr`，而不是宏。

### 聚合参数结构体

对于选项集合，使用带有默认成员初始化器的普通 `struct` 类型：

```cpp
struct ColorParams
{
    bool highlight{false};
    bool compatible{false};
    bool bold_font{false};
};
```

调用点使用指定初始化器：

```cpp
t.build({.highlight = true, .compatible = false, .bold_font = false});
```

## 3. 类与结构体

- 先声明数据成员，再声明公有接口。
- 当类拥有状态时，访问区按 `private` 后 `public` 排列。
- 每个逻辑声明组重复书写访问说明符：

```cpp
class Color
{
  private:
    str reset;
    str dark;

  public:
    Color() = default;
    ~Color() = default;

  public:
    auto build(const ColorParams params = {}) -> bool;

  public:
    auto dString(const str &target) -> str;
};
```

- 对于平凡的构造函数/析构函数优先使用 `= default`，对于禁用的拷贝操作
  使用 `= delete`。
- 重写的虚函数标记 `override`；纯虚接口使用 `= 0` 声明：

```cpp
class Format
{
  public:
    virtual auto format(const FormatParams &params) -> str = 0;
    virtual ~Format() = default;
};
```

- 具体实现类在基类名后加后缀命名
  （`FormatJson`、`FormatText`、`FormatXML`）。
- 在适当情况下使用简短的 inline 构造函数或成员初始化；需要校验时在
  构造函数体中维护不变量。

## 4. 函数与方法

### 尾置返回类型

所有声明和定义都使用尾置返回类型形式：

```cpp
auto timeString() -> str;

auto Color::build(const ColorParams params) -> bool
{
    return true;
}
```

- `void` 需要显式写出：`auto output(const str &line) -> void = 0;`。
- 当初始化器已经清楚表明类型时，局部变量使用 `auto`。

### 参数传递

- 非平凡类型通过 `const &` 传递：
  `const str &target`、`const FormatParams &params`。
- 小标量按值传递；按值参数可以标记为 `const`
  （例如 `const int mode`）。
- 源文件内部的辅助函数标记 `static`，或放在匿名命名空间中。

### 函数体风格

- 函数定义使用 Allman 风格大括号（左大括号另起一行）。
- 单语句的 `if`/`for` 只有在保持单行时才可以省略大括号；多语句函数体
  始终使用带大括号的代码块。
- 常量比较和空指针检查优先使用 Yoda 风格：

```cpp
if (nullptr == params.func || nullptr == params.flag || 1 == *params.flag)
    return 1;
```

- 循环计数器和索引使用项目整数别名并采用花括号初始化：

```cpp
for (i32 i{0}; i < SIZE; i++)
    LIST[i] = "";
```

- 指针比较使用 `nullptr`（不要使用 `0` 或 `NULL`）。
- 返回状态码的测试/接口辅助函数成功返回 `0`、失败返回非零（`1`）；
  返回布尔值的 API 成功返回 `true`。

## 5. 文件头

每个头文件和源文件都以相同的块注释开始：

```cpp
/**
 * Date   : YYYY - MM - DD
 * Author : <name>
 * E-Mail : <email>
 * License: GPL3.0
 **/
```

保持字段冒号对齐方式与示例完全一致。创建文件时更新 `Date`；普通修改
不要重写该日期。

## 6. 头文件

命名与布局：

- 头文件路径：`rbb/inc/rbb_<subject>.hpp`。
- 测试头文件路径：`test/rbb/inc/rbb_test_<subject>.hpp` 或
  `test/rbb/ife/inc/rbb_test_interface.hpp`。
- 同时以 `#pragma once` 和传统 include guard 开始：

```cpp
#pragma once
#ifndef RBB_COLORSTD_HPP
#define RBB_COLORSTD_HPP

#include "rbb_logtype.hpp"

namespace rbb::colorstd
{
    // declarations
} // namespace rbb::colorstd

#endif // RBB_COLORSTD_HPP
```

- 只包含声明所需的头文件。
- 每个命名空间结尾都添加 `// namespace ...` 注释。
- 声明放在头文件中，定义放在对应的源文件中；inline 常量是主要例外。

## 7. 源文件

命名与布局：

- 源文件路径：`rbb/src/rbb_<subject>.cpp`。
- 测试源文件路径：`test/rbb/src/rbb_test_<subject>.cpp` 或
  `test/rbb/ife/src/rbb_test_interface.cpp`。
- 先包含匹配的头文件，再包含其他项目头文件，最后包含标准库头文件
  （测试文件中还有 `<gtest/gtest.h>`）：

```cpp
#include "rbb_test_interface.hpp"
#include "rbb_test_colorstd.hpp"

#include <chrono>
#include <format>

namespace rbb::timestd
{
    auto timeString() -> str
    {
        // implementation
    }
} // namespace rbb::timestd
```

- 条件测试模式代码使用 `#ifdef UNIT_TEST_MODE`，并在适当时在受保护块
  内包含测试头文件。
- `include` 不会自动排序（`SortIncludes: false`）；需保持逻辑分组。
- 将每个函数定义在与其声明匹配的命名空间中，并添加结束命名空间注释。

## 8. 格式化

仓库的 `.clang-format` 是权威配置；关键规则如下：

- 缩进：**4 个空格**，禁止使用 tab。
- 大括号：**Allman** 风格（左大括号另起一行）。
- `ColumnLimit: 0` — 不强制按列宽换行；为提高可读性可以换行，链式调用
  使用 4 空格续行缩进对齐。
- 指针/引用对齐：靠右（`const str &target`、`Interface &`）。
- 命名空间缩进：所有内容缩进 4 个空格。
- 访问说明符比成员缩进少 2 列
  （在缩进 4 个空格的类中写作 `      private:`）。
- 圆括号、尖括号或方括号内部不加空格；花括号初始化列表内部加空格
  （`{"0", "30"}`），与
  `SpacesInContainerLiterals: true` 的输出一致。
- 短语句只允许单语句控制体保持在一行；具名函数绝不折叠成单行。
- 最多保留一个连续空行。

## 9. 现代 C++ 用法

- 使用 C++26 编译，并设置 `CMAKE_CXX_EXTENSIONS OFF`。
- 优先使用项目已经采用的标准库设施：
  - `std::println` / `std::format` / `std::string_view`
  - `std::chrono` 处理时间
  - `std::osyncstream` 进行同步输出
  - `std::make_unique` 和 `std::unique_ptr` 管理所有权资源
- 项目类型和聚合体使用花括号初始化：
  `auto t{&params};`、`i32 SIZE{9};`、`ColorParams params{};`。
- 局部别名使用 `using` 声明：
  `using r = rbb::colorstd::Color;`。
- 积极使用 `const` 和 `constexpr`；`inline constexpr` 可避免头文件常量的
  类外定义。

## 10. 单元测试约定

- GoogleTest/GoogleMock 以 vendored 形式位于 `test/rbb/api/googletest`；在
  `UNIT_TEST_MODE` 下只编译框架源文件。
- 测试代码位于命名空间 `rbb::test::lib`（接口位于
  `rbb::test::ife`）。
- 文件内测试辅助函数和 `TEST(...)` 用例放在匿名命名空间中：

```cpp
namespace rbb::test::lib
{
    namespace
    {
        TEST(ColorBuildTest, DefaultsDisableHighlight)
        {
            using r = rbb::colorstd::Color;
            r t;
            EXPECT_TRUE(t.build());
            EXPECT_EQ(t.rString("x"), "x");
        }
    } // namespace
} // namespace rbb::test::lib
```

- 使用 `TEST(SuiteName, CaseName)`，套件名/用例名采用 PascalCase，并使用
  `EXPECT_*` 断言。
- 仅测试使用的入口在 `test/rbb/inc` 头文件中声明，并通过
  `rbb/src/main.cpp` 中的 `#ifdef UNIT_TEST_MODE` 分发。
- 通过 `::testing::InitGoogleTest()` 和 `RUN_ALL_TESTS()` 运行 GoogleTest。
- 测试数据应保持确定性；除格式检查外，避免在断言中依赖墙上时钟值。

## 11. 注释与文档

- 注释和标识符使用专业的计算机科学英语编写。
- 使用 `//` 编写实现说明和行尾注释；文件头保留 `/** ... **/` 形式。
- 在受约束的声明旁记录非显而易见的不变量以及所有权/生命周期预期。
- 除非工作流发生变化，否则保留
  `// Here Write Google Test Source Code.` 和
  `// Here Call Google Test TODO` 等测试标记。

---

## 当前代码中的已知偏差

仓库中存在以下不一致之处，新代码应避免，后续可统一修正：

| 位置 | 偏差 | 首选形式 |
|------|------|----------|
| `rbb_colorstd.cpp` | 局部常量 `SIZE`、`LIST`、`CHAR`、`ANSI`、`FONT` 使用大写 | `size`、`list`、`ch`、`ansi`、`font` |
| `rbb_colorstd.hpp` | `build(const ColorParams params = {})` 按值传递结构体 | 不需要拷贝时使用 `const ColorParams &params = {}` |
| `rbb_format_json.cpp` | 项目头文件在 `rbb_logtype.hpp` 之后包含 | 先包含匹配的头文件 |
