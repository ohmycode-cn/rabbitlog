# C++ Code Style Guidelines

Project: `rabbitlog`  
C++ standard: C++26  
License: GPL 3.0

Formatting is enforced by the repository `.clang-format`; the rules below
describe the conventions beyond mechanical formatting.

## Table of Contents

1. [Naming Conventions](#1-naming-conventions)
2. [Types and Constants](#2-types-and-constants)
3. [Classes and Structs](#3-classes-and-structs)
4. [Functions and Methods](#4-functions-and-methods)
5. [File Header](#5-file-header)
6. [Headers](#6-headers)
7. [Source Files](#7-source-files)
8. [Formatting](#8-formatting)
9. [Modern C++ Usage](#9-modern-c-usage)
10. [Unit Test Conventions](#10-unit-test-conventions)
11. [Comments and Documentation](#11-comments-and-documentation)
12. [Known Deviations in Current Code](#known-deviations-in-current-code)

---


## 1. Naming Conventions

| Element | Pattern | Example |
|---------|---------|---------|
| Namespace | lowercase, short segments | `rbb::colorstd`, `rbb::format`, `rbb::test::lib` |
| Class / Struct | `PascalCase` | `ColorParams`, `FormatJson`, `FormatXML` |
| Enum class | `PascalCase` | `FormatStyles`, `Ttype` |
| Enumerator | `UPPER_SNAKE_CASE` | `SINGLE_LINE_STYLE`, `OLHY_PRINT` |
| Function / Method | `lowerCamelCase` | `build()`, `colorString()`, `timeString()`, `colorstdTestMain()` |
| Parameter / Local variable | `lower_snake_case` | `params`, `target`, `bold_font`, `msgstr` |
| Private data member | `lower_snake_case` (no prefix) | `reset`, `dark`, `red` |
| Internal constant | `UPPER_SNAKE_CASE` | `LOG_WRITE_FILE_PATH`, `SPACE_04` |
| Global read-only object | `UPPER_SNAKE_CASE` | `STATUS_CODE`, `MP` |
| Project type alias | lowercase abbreviation | `str`, `stv`, `i32`, `u32`, `smp` |
| Test shorthand alias | single uppercase letter | `S`, `T` |
| Header guard | `RBB_<NAME>_HPP` | `RBB_COLORSTD_HPP` |
| Macro | `UPPER_SNAKE_CASE` | `UNIT_TEST_MODE` |

- Use project aliases from `rbb_logtype.hpp` inside project code:
  `stv` = `std::string_view`, `str` = `std::string`, `i32` = `int`,
  `u32` = `unsigned int`, `smp` = `std::unordered_map<str, str>`.
- `std::string` construction from `std::string_view` is `explicit`; convert
  explicitly with `str{...}` when populating or looking up `smp`, for
  example `{str{k::COLON}, str{v::COLON}}` and
  `map->at(str{key::LEFT_SQUARE_BRACKET})`.
- Namespace leaf abbreviations observed in the codebase: `cfg` (config),
  `k` (keys), `v` (values), `o` (output constants), `ife` (test interface),
  `lib` (test library), `alias` (shared test aliases), `smps` (string maps).
- Local namespace aliases are short lowercase names bound inside a function
  (`namespace key = rbb::wordstd::k;`, `namespace l = rbb::test::ife::lim;`).
- Shared test shorthand aliases (`S` for status codes, `T` for the test
  mode type) live only in `test/rbb/inc/rbb_test_alias.hpp` inside
  `rbb::test::alias`. Test headers and sources import them with `using`
  declarations; do not redeclare them in individual headers, because
  duplicate `const auto` definitions in one namespace are conflicting
  declarations.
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

### Status Codes

Test and interface helpers use named status fields rather than magic numbers:

```cpp
struct StatusCode
{
    int ok{0};
    int no{1};
};
const struct StatusCode STATUS_CODE;
```

- `ok` (0) means success; `no` (1) means failure.
- In test/interface code use `S.ok` and `S.no`, where `S` is the alias
  declared in `rbb_test_alias.hpp`.
- Header-defined shared alias objects use
  `inline const auto S = rbb::test::lib::STATUS_CODE;` (an `inline` variable,
  not a separate `const` definition in every header that includes it).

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
    auto build(const ColorParams &params = {}) -> bool;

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
- Process-wide singleton interfaces declare constructors/destructors private,
  delete copy operations, and expose a static accessor such as
  `static auto get() -> Interface &` (see `rbb::test::ife::Interface`).
- Use short inline constructors or member initialization where appropriate;
  keep invariants in the constructor body when validation is required.

## 4. Functions and Methods

### Trailing Return Types

All declarations and definitions use the trailing return type form:

```cpp
auto timeString() -> str;

auto Color::build(const ColorParams &params) -> bool
{
    return true;
}
```

- `void` is written explicitly: `auto output(const str &line) -> void = 0;`.
- Use `auto` for locals whose type is evident from the initializer.
- `main()` keeps the conventional `int main()` signature; other project
  functions use trailing return types.

### Parameter Passing

- Pass non-trivial types by `const &`:
  `const str &target`, `const FormatParams &params`.
- Pass small scalars by value; by-value parameters may be marked `const`
  (for example `const int mode`).
- Mark function-local helper functions in a source file `static` or place them
  in an anonymous namespace.

### Body Style

- Function definitions use Allman braces on the next line.
- Single-statement `if`/`for`/`else` bodies may omit braces, with the body
  statement on the following line; multi-statement bodies always use a braced
  block. The formatter never collapses an `if`/`for` statement onto one line
  (`AllowShortIfStatementsOnASingleLine: Never`, `AllowShortLoopsOnASingleLine: false`).
- Prefer Yoda-style comparisons for constants and null checks:

```cpp
if (nullptr == params.func || nullptr == params.flag || S.no == *params.flag)
    return S.no;
```

- `switch` case labels align with the `switch` statement
  (`IndentCaseLabels: false`), and each non-final case ends with `break;`.

- Loop counters and indices use a project integer alias with brace
  initialization:

```cpp
for (i32 i{0}; i < SIZE; i++)
    LIST[i] = "";
```

- Use `nullptr` (not `0` or `NULL`) for pointer comparisons.
- Status-returning test/interface helpers use the named status fields
  `S.ok` (success, 0) and `S.no` (failure, 1) instead of numeric literals;
  boolean-returning APIs return `true` on success.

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
- Shared test types live in `test/rbb/inc/rbb_test_ttype.hpp`
  (`Ttype`, `StatusCode`, `STATUS_CODE`); shared shorthand aliases `S`
  and `T` live only in `test/rbb/inc/rbb_test_alias.hpp`.
- Test headers that use `S`/`T` include `rbb_test_alias.hpp` and import
  them with `using rbb::test::alias::S;` / `using rbb::test::alias::T;`;
  do not repeat the definitions.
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
  `inline constexpr` / `inline const` variables and header-defined functions
  are the exceptions.
- Do not mark an out-of-line function definition `inline` when its
  declaration is in a header; `inline` is only for definitions intended to
  be visible in every translation unit (this otherwise suppresses emission of
  the symbol and causes link errors).

## 7. Source Files

Naming and layout:

- Source path: `rbb/src/rbb_<subject>.cpp`.
- Test source path: `test/rbb/src/rbb_test_<subject>.cpp` or
  `test/rbb/ife/src/rbb_test_interface.cpp`.

### Include Order

Include order follows the RUAC C/C++ style guide and applies uniformly to
all C/C++ files (`.h`, `.hpp`, `.cpp`, `.c`, etc.). Group headers top to
bottom as follows:

1. **Group 1: Custom headers** (`"..."`).
2. **Group 2: Standard library headers** (`<...>`).
3. **Group 3: Macro-conditional headers** (`#ifdef` / `#if` ... `#endif`
   blocks), placed last. Include guards (`#ifndef` / `#define` / `#endif`)
   are not macro-conditional headers and do not belong to Group 3.

- Within each group, sort headers in Aa~Zz order: case-insensitive
  alphabetical order; when letters are equal, uppercase comes before
  lowercase (`A, a, B, b, C, c ... Z, z`).
- Each branch inside a macro-conditional block still follows custom headers
  first, then standard library headers, with each group sorted Aa~Zz.
- In platform-detection macros, Linux is the positive `#if` branch; other
  platforms (Windows, etc.) go in `#else` / `#elif` branches.
- `#include` sorting is not automatic (`SortIncludes: false`); maintain this
  order manually.
- Every source file includes its matching header; it takes its place in
  Group 1 according to the same Aa~Zz order.

```cpp
// 1. Custom headers (Aa~Zz)
#include "bar.hpp"
#include "foo.h"

// 2. Standard library headers (Aa~Zz)
#include <algorithm>
#include <vector>

// 3. Macro-conditional headers (Linux as positive branch)
#ifdef __linux__
    #include "linux_utils.h"
    #include <unistd.h>
#else
    #include "win_utils.h"
    #include <windows.h>
#endif
```

- Conditional test-mode code uses `#ifdef UNIT_TEST_MODE`; when test headers
  are only needed in test mode, place the guarded include block last as
  Group 3.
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
- Named functions never collapse to one line, and short `if`/`for`
  statements are never kept on a single line
  (`AllowShortIfStatementsOnASingleLine: Never`); unbraced single-statement
  bodies place the body on the following line.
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
- Use `const` and `constexpr` aggressively; `inline constexpr` /
  `inline const` avoids out-of-line definitions for header constants.
- Compose formatted text with `std::stringstream` and return `buf.str()`;
  bind reused tokens and fields to short brace-initialized locals before
  chaining `<<` operators (`auto map{&params.token};`,
  `auto sp1{oth::SPACE_01};`).

## 10. Unit Test Conventions

- GoogleTest/GoogleMock are vendored under `test/rbb/api/googletest`; only
  framework sources are compiled in `UNIT_TEST_MODE`.
- Test code lives in namespace `rbb::test::lib` (and the interface in
  `rbb::test::ife`, with dispatch helpers in `rbb::test::ife::lim`).
- Shared test shorthand aliases are centralized in
  `test/rbb/inc/rbb_test_alias.hpp` under `rbb::test::alias` (`S` for
  `StatusCode` values, `T` for `Ttype`) and imported with `using`
  declarations in `rbb::test::lib` / `rbb::test::ife`; define each shared
  alias only once.
- Test mode enums (`Ttype`: `OLHY_PRINT`, `OLHY_GTEST`, `BOTH_PRINT`) and
  status codes (`StatusCode`: `ok` = 0 success, `no` = 1 failure) are
  declared in `test/rbb/inc/rbb_test_ttype.hpp`.
- Test entry points take `const T mode`, return a status code, and are
  dispatched by `rbb::test::ife::Interface::main()`; propagate failure through
  the status `flag` so an earlier failed step is not lost.
- Use named status fields `S.ok` / `S.no` rather than `0` / `1` literals in
  test code.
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
- Test-only entry points are declared in `test/rbb/ife/inc/rbb_test_interface.hpp`
  and dispatched from `test/rbb/ife/src/rbb_test_interface.cpp` through
  `rbb::test::ife::Interface::main()`; `test/main.cpp` only calls the
  interface entry under `#ifdef UNIT_TEST_MODE`.
- Run GoogleTest through `::testing::InitGoogleTest()` and
  `RUN_ALL_TESTS()`.
- Test data should be deterministic; avoid relying on wall-clock values in
  assertions beyond format checks.

## 11. Comments and Documentation

- Comments and identifiers are written in professional computer-science
  English.
- Use `//` for implementation notes and trailing annotations; reserve
  `/** ... */` blocks for the file header and Doxygen-style annotations such
  as function comments.
- Document non-obvious invariants and ownership/lifetime expectations next to
  the declaration they constrain.

### Function Annotations

Function comments follow the RUAC C/C++ style guide:

- Comments must accurately describe the actual code.
- If a component has only a header file, every member function declared in
  the class must be annotated.
- If a header file and a source file both exist, member functions declared in
  the header need not be annotated; place the annotations in the matching
  source file.
- Use a Doxygen block with `@brief`, `@param`, `@return`, and
  `@details`.
- `@details` is required when the function uses delegation or a relatively
  complex implementation; it is optional otherwise.
- Attach the comment block directly above the documented function
  declaration or definition.

```cpp
/**
 * @brief
 *
 * @param
 *
 * @return
 *
 * @details
 *
 */
auto example(type param) -> type;
```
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
| `rbb/inc/rbb_strmap.hpp` | Namespace `rbb::smps` closes without a `// namespace rbb::smps` comment | Add the closing namespace comment |
| `test/main.cpp` | Local helper `static int runc()` does not use a trailing return type | `static auto runc() -> int` |
| `test/rbb/src/rbb_test_colorstd.cpp` | Uses `std::string` directly instead of the project alias | Include `rbb_logtype.hpp` and use `str` |
| Several existing files (`rbb_format_text.cpp`, `rbb_test_format_text.cpp`, `rbb_test_colorstd.cpp`, `rbb_strmap.cpp`, `test/rbb/ife/src/rbb_test_interface.cpp`, `test/main.cpp`, `rbb/src/rbb_output_console.cpp`, `rbb/src/rbb_output_file.cpp`) | Include group order and/or intra-group Aa~Zz sorting not yet updated | Apply the Include Order rules above |
