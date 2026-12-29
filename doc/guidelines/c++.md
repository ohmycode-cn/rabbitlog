# C++ Code Style Guidelines

Project: `rabbitlog`  
C++ standard: C++26  
License: GPL 3.0

Formatting is enforced by the repository `.clang-format`; the rules below
describe the conventions beyond mechanical formatting.

---

## 1. Naming Conventions

| Element | Pattern | Example |
|---------|---------|---------|
| Namespace | lowercase, short segments | `rbb::colorstd`, `rbb::format`, `rbb::test::lib` |
| Class / Struct | `PascalCase` | `ColorParams`, `FormatJson`, `FormatXML` |
| Function / Method | `lowerCamelCase` | `build()`, `colorString()`, `timeString()`, `colorstdTestMain()` |
| Parameter / Local variable | `lower_snake_case` | `params`, `target`, `bold_font`, `msgstr` |
| Private data member | `lower_snake_case` (no prefix) | `reset`, `dark`, `red` |
| Internal constant | `UPPER_SNAKE_CASE` | `LOG_WRITE_FILE_PATH`, `SPACE_04` |
| Project type alias | lowercase abbreviation | `str`, `stv`, `i32`, `u32`, `smp` |
| Header guard | `RBB_<NAME>_HPP` | `RBB_COLORSTD_HPP` |
| Macro | `UPPER_SNAKE_CASE` | `UNIT_TEST_MODE` |

- Use project aliases from `rbb_logtype.hpp` inside project code:
  `stv` = `std::string_view`, `str` = `std::string`, `i32` = `int`,
  `u32` = `unsigned int`, `smp` = `std::unordered_map<str, str>`.
- Namespace leaf abbreviations observed in the codebase: `cfg` (config),
  `k` (keys), `v` (values), `o` (output constants), `ife` (test interface),
  `lib` (test library).
- Function and method names use `lowerCamelCase`: a single-word name is all
  lowercase (`build()`, `format()`), and a multi-word name starts lowercase
  with each subsequent word capitalized (`colorString()`, `timeString()`).
  Constructors, destructors, operators, and other language-defined special
  members are exempt.

## 2. Types and Constants

### Project Aliases

Collect shared primitive aliases in `rbb/inc/rbb_logtype.hpp`:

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

### Constants

Use `inline constexpr` with a project string-view type, grouped by purpose in
nested namespaces:

```cpp
namespace rbb::wordstd::cfg::k
{
    inline constexpr stv LOG_FILE_OUTPUT_MODE{"LOG_FILE_OUTPUT_MODE"};
} // namespace rbb::wordstd::cfg::k
```

- Names are `UPPER_SNAKE_CASE`.
- Values are brace-initialized.
- Trailing comments aligned per group are permitted when they clarify a value.
- Prefer `inline constexpr` over macros for constants.

### Aggregate Parameter Structs

Use plain `struct` types with default member initializers for option bundles:

```cpp
struct ColorParams
{
    bool highlight{false};
    bool compatible{false};
    bool bold_font{false};
};
```

Call sites use designated initializers:

```cpp
t.build({.highlight = true, .compatible = false, .bold_font = false});
```

## 3. Classes and Structs

- Declare data members first, then the public interface.
- Order access sections as `private` then `public` when a class owns state.
- Repeat the access specifier for each logical group of declarations:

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

- Prefer `= default` for trivial constructors/destructors and `= delete` for
  disabled copy operations.
- Mark overridden virtual functions `override`; declare pure virtual
  interfaces with `= 0`:

```cpp
class Format
{
  public:
    virtual auto format(const FormatParams &params) -> str = 0;
    virtual ~Format() = default;
};
```

- Name concrete implementations by suffixing the base name
  (`FormatJson`, `FormatText`, `FormatXML`).
- Use short inline constructors or member initialization where appropriate;
  keep invariants in the constructor body when validation is required.

## 4. Functions and Methods

### Trailing Return Types

All declarations and definitions use the trailing return type form:

```cpp
auto timeString() -> str;

auto Color::build(const ColorParams params) -> bool
{
    return true;
}
```

- `void` is written explicitly: `auto output(const str &line) -> void = 0;`.
- Use `auto` for locals whose type is evident from the initializer.

### Parameter Passing

- Pass non-trivial types by `const &`:
  `const str &target`, `const FormatParams &params`.
- Pass small scalars by value; by-value parameters may be marked `const`
  (for example `const int mode`).
- Mark function-local helper functions in a source file `static` or place them
  in an anonymous namespace.

### Body Style

- Function definitions use Allman braces on the next line.
- Single-statement `if`/`for` bodies may omit braces only when kept on one
  line; multi-statement bodies always use a braced block.
- Prefer Yoda-style comparisons for constants and null checks:

```cpp
if (nullptr == params.func || nullptr == params.flag || 1 == *params.flag)
    return 1;
```

- Loop counters and indices use a project integer alias with brace
  initialization:

```cpp
for (i32 i{0}; i < SIZE; i++)
    LIST[i] = "";
```

- Use `nullptr` (not `0` or `NULL`) for pointer comparisons.
- Return `0` for success and non-zero (`1`) for failure in status-returning
  test/interface helpers; boolean-returning APIs return `true` on success.

## 5. File Header

Every header and source file begins with the same block comment:

```cpp
/**
 * Date   : YYYY - MM - DD
 * Author : <name>
 * E-Mail : <email>
 * License: GPL3.0
 **/
```

Keep aligned field colons exactly as shown. Update `Date` when a file is
created; do not rewrite it for ordinary edits.

## 6. Headers

Naming and layout:

- Header path: `rbb/inc/rbb_<subject>.hpp`.
- Test header path: `test/rbb/inc/rbb_test_<subject>.hpp` or
  `test/rbb/ife/inc/rbb_test_interface.hpp`.
- Start with both `#pragma once` and a conventional include guard:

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

- Include only what the declarations require.
- Close every namespace with a `// namespace ...` comment.
- Keep declarations in headers and definitions in the matching source file;
  inline constants are the main exception.

## 7. Source Files

Naming and layout:

- Source path: `rbb/src/rbb_<subject>.cpp`.
- Test source path: `test/rbb/src/rbb_test_<subject>.cpp` or
  `test/rbb/ife/src/rbb_test_interface.cpp`.
- Include the matching header first, then other project headers, then
  standard library headers (and `<gtest/gtest.h>` in test files):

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

- Conditional test-mode code uses `#ifdef UNIT_TEST_MODE` and includes test
  headers inside the guarded block when appropriate.
- `include` sorting is not automatic (`SortIncludes: false`); preserve
  logical grouping.
- Define each function in the namespace matching its declaration and include
  the closing namespace comment.

## 8. Formatting

The repository `.clang-format` is authoritative; key rules:

- Indentation: **4 spaces**, never tabs.
- Braces: **Allman** style (opening brace on the next line).
- `ColumnLimit: 0` — no forced column wrap; wrap for readability and align
  chained calls with 4-space continuation indent.
- Pointer/reference alignment: right (`const str &target`, `Interface &`).
- Namespace indentation: all contents indented 4 spaces.
- Access specifiers indent 2 columns left of members
  (`      private:` for a class declared at 4 spaces).
- No spaces inside parentheses, angle brackets, or square brackets; spaces
  inside braced initializer lists (`{"0", "30"}`) as produced by
  `SpacesInContainerLiterals: true`.
- Short statements stay on one line only for single-statement control bodies;
  named functions never collapse to one line.
- Keep at most one consecutive blank line.

## 9. Modern C++ Usage

- Compile as C++26 with `CMAKE_CXX_EXTENSIONS OFF`.
- Prefer standard library facilities already used by the project:
  - `std::println` / `std::format` / `std::string_view`
  - `std::chrono` for time handling
  - `std::osyncstream` for synchronized output
  - `std::make_unique` and `std::unique_ptr` for owned resources
- Use brace initialization for project types and aggregates:
  `auto t{&params};`, `i32 SIZE{9};`, `ColorParams params{};`.
- Use `using` declarations for local aliases:
  `using r = rbb::colorstd::Color;`.
- Use `const` and `constexpr` aggressively; `inline constexpr` avoids
  out-of-line definitions for header constants.

## 10. Unit Test Conventions

- GoogleTest/GoogleMock are vendored under `test/rbb/api/googletest`; only
  framework sources are compiled in `UNIT_TEST_MODE`.
- Test code lives in namespace `rbb::test::lib` (and the interface in
  `rbb::test::ife`).
- File-local test helpers and `TEST(...)` cases are placed in an anonymous
  namespace:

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

- Use `TEST(SuiteName, CaseName)` with PascalCase suite/case names and
  `EXPECT_*` assertions.
- Test-only entry points are declared in `test/rbb/inc` headers and
  dispatched from `rbb/src/main.cpp` under `#ifdef UNIT_TEST_MODE`.
- Run GoogleTest through `::testing::InitGoogleTest()` and
  `RUN_ALL_TESTS()`.
- Test data should be deterministic; avoid relying on wall-clock values in
  assertions beyond format checks.

## 11. Comments and Documentation

- Comments and identifiers are written in professional computer-science
  English.
- Use `//` for implementation notes and trailing annotations; reserve
  `/** ... **/` for the file header.
- Document non-obvious invariants and ownership/lifetime expectations next to
  the declaration they constrain.
- Keep test markers such as `// Here Write Google Test Source Code.` and
  `// Here Call Google Test TODO` intact unless the workflow changes.

---

## Known Deviations in Current Code

The following inconsistencies exist in the repository and should be avoided in
new code; they may be normalized later:

| Location | Deviation | Preferred form |
|----------|-----------|----------------|
| `rbb_colorstd.cpp` | Local constants `SIZE`, `LIST`, `CHAR`, `ANSI`, `FONT` use uppercase | `size`, `list`, `ch`, `ansi`, `font` |
| `rbb_colorstd.hpp` | `build(const ColorParams params = {})` passes a struct by value | `const ColorParams &params = {}` when no copy is needed |
| `rbb_format_json.cpp` | Project header included after `rbb_logtype.hpp` | Match header first |
