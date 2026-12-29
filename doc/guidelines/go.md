# Go Code Style Guidelines

Project: `rabbitlog`  
Go standard: Go 1.21+  
License: GPL 3.0

This guide follows the Microsoft Code With Engineering Playbook Go code
review recipe: code follows [Effective Go](https://go.dev/doc/effective_go),
is formatted with `gofmt`, and builds cleanly under `go vet`.

---

## 1. Naming Conventions

| Element | Pattern | Example |
|---------|---------|---------|
| Package | lowercase, single word | `shared`, `colorstd` |
| Exported type/function/constant | `PascalCase` | `Color`, `NewColor()`, `MaxSize` |
| Unexported type/function/constant | `lowerCamelCase` | `buildColor()`, `defaultList` |
| Local variable / parameter | `lowerCamelCase`, short | `msg`, `params`, `boldFont` |
| Struct field | `PascalCase` when exported, `lowerCamelCase` otherwise | `Highlight`, `boldFont` |
| Interface | `PascalCase`, method-based `-er` when single-method | `Formatter` with `Format()` |
| Receiver | short lowercase type initial | `func (c *Color) ...` |
| Test function | `TestXxx` | `TestColorBuild` |
| Benchmark function | `BenchmarkXxx` | `BenchmarkColorBuild` |
| Test helper | `lowerCamelCase` | `newTestColor()` |

- Use `mixedCaps` / `MixedCaps` instead of underscores. Underscores are
  reserved for test filenames (`shared_test.go`) and generated code.
- Treat acronyms as words with consistent case:
  `URL`, `ID`, `HTTP`, `JSON`, `XML`; exported `URLParser`, unexported
  `urlParser`.
- Keep local names short when scope is small (`i`, `n`, `c`); prefer
  descriptive names for package-level identifiers.
- Do not use Hungarian notation or type-prefixed names.

## 2. Constants and Variables

- Use `const` for compile-time values and `var` for runtime state.
- Export constants with `PascalCase`; do not use `ALL_CAPS` in Go.
- Group related declarations in a parenthesized block:

```go
const (
    ColorReset = "\033[0;0m"
    ColorRed   = "\033[0;31m"
    ColorGreen = "\033[0;32m"
)
```

- Use `iota` for related enumerations:

```go
type Level int

const (
    LevelDebug Level = iota
    LevelInfo
    LevelWarning
    LevelError
)
```

- Use `:=` for local variable declarations when the type is inferred;
  use `var` when the zero value is required or the type must be explicit.
- Prefer zero-value-ready structs; initialize option structs with field names:

```go
params := ColorParams{
    Highlight:  true,
    Compatible: false,
    BoldFont:   false,
}
```

- Keep package-level `var` declarations minimal; prefer functions and
  constants. Avoid mutable package globals unless synchronization is
  documented and enforced.

## 3. Functions and Methods

- Keep functions short and focused on one responsibility.
- Normal function names are `lowerCamelCase` when unexported and
  `PascalCase` when exported. Constructors are `NewXxx`:

```go
func NewColor(params ColorParams) *Color { ... }
func (c *Color) build() error { ... }
func (c *Color) RedString(target string) string { ... }
```

- Use pointer receivers when methods mutate state or the type is large;
  keep the receiver type consistent across the method set.
- Use value receivers for small immutable values.
- Prefer named return values only when they clarify the signature; avoid
  naked returns in longer functions.
- Declare interfaces where they are consumed, not where they are
  implemented; keep interfaces small.
- Use `defer` for cleanup immediately after acquiring a resource.

## 4. Error Handling

- Return errors as the last result:

```go
func loadConfig(path string) (*Config, error)
```

- Check errors immediately and handle them explicitly:

```go
cfg, err := loadConfig(path)
if err != nil {
    return nil, fmt.Errorf("load config %q: %w", path, err)
}
```

- Wrap errors with context using `%w`; inspect with `errors.Is` and
  `errors.As`.
- Define sentinel errors with the `Err` prefix:
  `var ErrUnknownMode = errors.New("unknown mode")`.
- Do not discard errors with `_` except when the operation is explicitly
  best-effort and documented.
- Do not use `panic` for normal error handling; reserve it for unrecoverable
  programming errors or package initialization invariants.
- Report error messages in lowercase without trailing punctuation.

## 5. Packages, Files, and Imports

- Package names are short, lowercase, and match the directory name.
- File names are lowercase with underscores where needed:
  `shared.go`, `color_test.go`.
- Place imports in three groups separated by blank lines:
  1. standard library
  2. third-party packages
  3. project packages

```go
import (
    "fmt"
    "strings"

    "example.com/rabbitlog/srs"
)
```

- Let `gofmt` / `goimports` order and format imports.
- Avoid import cycles and package-level init side effects.
- One package declaration per file; no blank line between the file header
  and the package doc comment.

## 6. File Layout and File Header

Every Go file follows the repository banner then the package declaration:

```go
/**
 * Date   : YYYY - MM - DD
 * Author : <name>
 * E-Mail : <email>
 * License: GPL3.0
 **/

// Package shared provides shared console color and output helpers.
package shared

import (
    "fmt"
)
```

Standard section order within a file:

1. File header banner
2. Package doc comment
3. `package` clause
4. Imports
5. Constants
6. Variables
7. Types
8. Functions and methods

## 7. Formatting

- All Go code MUST be formatted with `gofmt`; run it before submitting.
- Indentation uses tabs, matching `gofmt` output.
- Braces stay on the same line as the statement, never Allman style.
- Do not use parentheses in `if`, `for`, `switch`, or `select`.
- Use double-quoted strings for interpreted strings and backticks for raw
  strings; avoid unnecessary escapes.
- No semicolons at statement ends.
- Go has no fixed column limit; wrap long expressions with an extra tab
  when it improves readability. Do not manually align code against
  `gofmt`.

## 8. Comments and Documentation

- Write all comments and doc comments in professional computer-science
  English.
- Doc comments precede the declaration with no blank line and start with the
  declared identifier's name:

```go
// Color wraps strings in ANSI SGR color sequences.
type Color struct { ... }

// RedString wraps target with the red color code and reset sequence.
func (c *Color) RedString(target string) string { ... }
```

- Every exported identifier has a doc comment; keep unexported comments for
  intent, invariants, and non-obvious decisions.
- Use `//` line comments; reserve block comments for the file banner.
- The package comment appears on exactly one file per package and starts with
  `Package <name>`.

## 9. Testing

- Test files use the `_test.go` suffix and live in the matching package or
  external `package xxx_test` package.
- Test functions use `TestXxx(t *testing.T)`; benchmarks use
  `BenchmarkXxx(b *testing.B)`.
- Prefer table-driven tests with subtests:

```go
func TestColorString(t *testing.T) {
    tests := []struct {
        name string
        got  string
        want string
    }{
        {name: "red", got: "red", want: "red"},
    }
    for _, tt := range tests {
        t.Run(tt.name, func(t *testing.T) {
            if tt.got != tt.want {
                t.Fatalf("got %q, want %q", tt.got, tt.want)
            }
        })
    }
}
```

- Use `t.Fatalf` for failed setup and `t.Errorf` for value assertions.
- Tests must be deterministic and independent; avoid relying on wall-clock
  time or external state unless explicitly arranged.
- Run `go test ./...` and `go vet ./...` before submitting.

## 10. Tooling and Quality Gates

Following the Microsoft Go review recipe:

- `gofmt` is mandatory and is the automated formatting authority.
- `go vet` is mandatory; code must build with zero vet diagnostics.
- `revive` may be used as a linter; `golint` is deprecated and should not
  be added to new setups.
- Keep build output free of warnings before review.

## 11. Syntax Summary

- Indentation: **tabs** (via `gofmt`)
- Exported identifiers: `PascalCase`
- Unexported identifiers: `lowerCamelCase`
- Constants: `PascalCase` / `lowerCamelCase`, never `ALL_CAPS`
- Errors: last return value, wrapped with `%w`
- Control flow: no parentheses; braces on same line
- Imports: standard library, third-party, project groups
- Comments: English, doc comment starts with identifier name
