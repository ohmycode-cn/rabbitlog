# Go 代码风格规范

项目：`rabbitlog`  
Go 标准：Go 1.21+  
许可证：GPL 3.0

本指南遵循 Microsoft Code With Engineering Playbook 的 Go 代码评审建议：
代码遵循 [Effective Go](https://go.dev/doc/effective_go)，使用 `gofmt` 格式化，
并能在 `go vet` 下干净构建。

---

## 1. 命名约定

| 元素 | 模式 | 示例 |
|------|------|------|
| 包 | 小写、单个单词 | `shared`, `colorstd` |
| 导出类型/函数/常量 | `PascalCase` | `Color`, `NewColor()`, `MaxSize` |
| 未导出类型/函数/常量 | `lowerCamelCase` | `buildColor()`, `defaultList` |
| 局部变量 / 参数 | `lowerCamelCase`，简短 | `msg`, `params`, `boldFont` |
| 结构体字段 | 导出时 `PascalCase`，否则 `lowerCamelCase` | `Highlight`, `boldFont` |
| 接口 | `PascalCase`，单方法时用基于方法的 `-er` 命名 | `Formatter` 含 `Format()` |
| 接收者 | 简短的、小写的类型首字母 | `func (c *Color) ...` |
| 测试函数 | `TestXxx` | `TestColorBuild` |
| 基准函数 | `BenchmarkXxx` | `BenchmarkColorBuild` |
| 测试辅助函数 | `lowerCamelCase` | `newTestColor()` |

- 使用 `mixedCaps` / `MixedCaps` 而非下划线。下划线保留给测试文件名
  （`shared_test.go`）和生成代码。
- 将缩写词视为单词并保持大小写一致：
  `URL`、`ID`、`HTTP`、`JSON`、`XML`；导出为 `URLParser`，未导出为
  `urlParser`。
- 作用域较小时保持局部变量名简短（`i`、`n`、`c`）；包级标识符优先使用
  具有描述性的名称。
- 不要使用匈牙利命名法或带类型前缀的名称。

## 2. 常量与变量

- 编译期值使用 `const`，运行时状态使用 `var`。
- 导出常量使用 `PascalCase`；Go 中不使用 `ALL_CAPS`。
- 使用带括号的声明块组织相关声明：

```go
const (
    ColorReset = "\033[0;0m"
    ColorRed   = "\033[0;31m"
    ColorGreen = "\033[0;32m"
)
```

- 对于相关枚举使用 `iota`：

```go
type Level int

const (
    LevelDebug Level = iota
    LevelInfo
    LevelWarning
    LevelError
)
```

- 当类型可由初始化值推断时，使用 `:=` 声明局部变量；当需要零值或必须
  显式指定类型时使用 `var`。
- 优先使用可直接使用零值的结构体；选项结构体使用字段名初始化：

```go
params := ColorParams{
    Highlight:  true,
    Compatible: false,
    BoldFont:   false,
}
```

- 包级 `var` 声明应尽量少；优先使用函数和常量。除非已记录并强制执行
  同步措施，否则避免可变的包级全局变量。

## 3. 函数与方法

- 保持函数简短并专注于单一职责。
- 普通函数在未导出时使用 `lowerCamelCase`，导出时使用
  `PascalCase`。构造函数命名为 `NewXxx`：

```go
func NewColor(params ColorParams) *Color { ... }
func (c *Color) build() error { ... }
func (c *Color) RedString(target string) string { ... }
```

- 当方法会修改状态或类型较大时使用指针接收者；在同一方法集内保持接收者
  类型一致。
- 对小型不可变值使用值接收者。
- 仅在能澄清签名时使用命名返回值；较长函数中避免裸返回。
- 接口应在使用方声明，而不是在实现方声明；保持接口小巧。
- 获取资源后立即使用 `defer` 进行清理。

## 4. 错误处理

- 将 error 作为最后一个返回值：

```go
func loadConfig(path string) (*Config, error)
```

- 立即检查错误并显式处理：

```go
cfg, err := loadConfig(path)
if err != nil {
    return nil, fmt.Errorf("load config %q: %w", path, err)
}
```

- 使用 `%w` 包装错误以附加上下文；使用 `errors.Is` 和
  `errors.As` 进行错误检查。
- 使用 `Err` 前缀定义哨兵错误：
  `var ErrUnknownMode = errors.New("unknown mode")`。
- 不要用 `_` 丢弃错误，除非该操作明确属于尽力而为且已有文档说明。
- 不要用 `panic` 处理普通错误；将其保留给不可恢复的编程错误或包初始化
  不变量。
- 错误消息使用小写且不带结尾标点。

## 5. 包、文件与导入

- 包名简短、小写，并与目录名一致。
- 文件名使用小写，必要时使用下划线：
  `shared.go`、`color_test.go`。
- 导入语句分为三组，以空行分隔：
  1. 标准库
  2. 第三方包
  3. 项目包

```go
import (
    "fmt"
    "strings"

    "example.com/rabbitlog/srs"
)
```

- 让 `gofmt` / `goimports` 对导入进行排序和格式化。
- 避免循环导入和包级初始化的副作用。
- 每个文件只有一个包声明；文件头和包文档注释之间不留空行。

## 6. 文件布局与文件头

每个 Go 文件都先使用仓库 banner，然后是包声明：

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

文件内标准区块顺序：

1. 文件头 banner
2. 包文档注释
3. `package` 子句
4. 导入
5. 常量
6. 变量
7. 类型
8. 函数与方法

## 7. 格式化

- 所有 Go 代码必须使用 `gofmt` 格式化；提交前运行它。
- 缩进使用 tab，与 `gofmt` 输出一致。
- 大括号与语句保持在同一行，绝不使用 Allman 风格。
- `if`、`for`、`switch` 或 `select` 中不使用圆括号。
- 解释型字符串使用双引号，原始字符串使用反引号；避免不必要的转义。
- 语句结尾不加分号。
- Go 没有固定的列宽限制；当有助于可读性时，使用额外一个 tab 对长表达式
  换行。不要手动对齐代码而违背 `gofmt` 的输出。

## 8. 注释与文档

- 所有注释和文档注释使用专业的计算机科学英语编写。
- 文档注释位于声明之前且不留空行，并以所声明标识符的名称开头：

```go
// Color wraps strings in ANSI SGR color sequences.
type Color struct { ... }

// RedString wraps target with the red color code and reset sequence.
func (c *Color) RedString(target string) string { ... }
```

- 每个导出标识符都有文档注释；未导出注释用于说明意图、不变量和非显而易
  见的决策。
- 使用 `//` 行注释；块注释仅用于文件 banner。
- 包注释在每个包中恰好出现在一个文件里，并以 `Package <name>` 开头。

## 9. 测试

- 测试文件使用 `_test.go` 后缀，并位于匹配的包或外部 `package xxx_test`
  包中。
- 测试函数使用 `TestXxx(t *testing.T)`；基准测试使用
  `BenchmarkXxx(b *testing.B)`。
- 优先使用带子测试的表驱动测试：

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

- 失败的测试准备使用 `t.Fatalf`，值断言使用 `t.Errorf`。
- 测试必须确定且相互独立；除非明确安排，否则避免依赖墙上时钟时间或外部
  状态。
- 提交前运行 `go test ./...` 和 `go vet ./...`。

## 10. 工具与质量关卡

遵循 Microsoft Go 代码评审建议：

- `gofmt` 是强制要求，也是自动格式化权威。
- `go vet` 是强制要求；代码构建时不得出现任何 vet 诊断信息。
- `revive` 可用作 linter；`golint` 已弃用，不应加入新配置。
- 评审前保持构建输出无警告。

## 11. 语法总结

- 缩进：**tab**（通过 `gofmt`）
- 导出标识符：`PascalCase`
- 未导出标识符：`lowerCamelCase`
- 常量：`PascalCase` / `lowerCamelCase`，绝不使用 `ALL_CAPS`
- 错误：最后一个返回值，使用 `%w` 包装
- 控制流：不使用圆括号；大括号在同一行
- 导入：标准库、第三方、项目包三组
- 注释：英文，文档注释以标识符名称开头
