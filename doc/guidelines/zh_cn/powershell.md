# PowerShell 代码风格规范

项目：`rabbitlog`  
PowerShell 标准：7.0+  
许可证：GPL 3.0

---

## 1. 命名约定

| 元素 | 模式 | 示例 |
|------|------|------|
| 公有常量 | `VAR_NAME` + `Set-Variable -Option ReadOnly` | `ONECE_TIME` |
| 内部常量（不可变） | `__VAR_NAME__` + `Set-Variable -Option ReadOnly` | `__NULL_STRING__`, `__ANSI__` |
| 内部常量（可变） | `__VAR_NAME__` | `__RESET__`, `__RED__` |
| 局部变量 | `var_`（尾部下划线） | `$msgstr_`, `$clr_hc_`, `$space_` |
| 函数 | `fn_name` | `now_time`, `fmt_info` |
| 私有函数 | `_fn_name_` | `_fmtout_` |
| 脚本参数 | `$ParamName`（通过 `param()` 块） | `$DisAnsi` |

## 2. 常量

### 公有常量

不使用双下划线，供外部使用方读取：

```powershell
Set-Variable -Name ONECE_TIME -Value (Get-Date -Format "yyyy-MM-dd-HH-mm-ss-fff") -Option ReadOnly
```

### 内部不可变常量

使用 `__VAR_NAME__` 声明，并加上 `Set-Variable -Option ReadOnly`：

```powershell
Set-Variable -Name __NULL_STRING__ -Value "" -Option ReadOnly
Set-Variable -Name __ANSI__ -Value "`e" -Option ReadOnly
```

### 内部可变常量

在运行时或按逻辑赋值。使用 `__VAR_NAME__`，不加 `ReadOnly`：

```powershell
$__DIS_ANSI__ = $DisAnsi

if ($__DIS_ANSI__ -eq $__OK__) {
	$__RESET__ = $__NULL_STRING__
} else {
	$__RESET__ = "${__ANSI__}${__FONT__}0${__CHAR__}"
}
```

## 3. 函数

使用 `function` 关键字，不带圆括号：

```powershell
function fn_name {
	# body
}
```

- 参数在函数体顶部的 `param()` 块中声明
- 局部变量使用尾部下划线约定：`$var_ = "value"`
- 使用 `return` 提前退出；错误通过 `Write-Error` 输出
- 通过 `Write-Output`（可捕获）输出，而不是 `Write-Host`

## 4. 函数注释

遵循 [Google Shell Style Guide](https://google.github.io/styleguide/shellguide.html) 的函数注释风格：

```powershell
# Description: Brief summary of what the function does.
# Args:
#   $Param - Description of parameter
# Returns:
#   Description of return value
function fn_name {
	param([string]$Param)
	...
}
```

- 注释和标识符使用专业的计算机科学英语编写。

## 5. 文件头

每个脚本都以如下文件头块开始：

```powershell
###############################################################################
# PowerShell Code Style Guidelines For Project:doc/guidelines/powershell.md
# Author  : <name>
# Email   : <email>
# Date    : <YYYY - MM - DD>
# LICENSE : GPL3.0
# PS std  : PowerShell 7.0 plus
# File Introduction:
# - <description of the file's purpose and usage>
###############################################################################
```

## 6. 区块划分

使用 80 列分隔线和 `__START:` / `__ENDOF;` 标记，将代码组织为带标题的区块：

```powershell
###############################################################################
# __START:
# <Section Title>

<content>

# __ENDOF;
###############################################################################
```

### 标准区块顺序

1. **常量定义不可变区** — `Set-Variable -Option ReadOnly` 常量
2. **常量定义可变区** — 运行时常量 / 逻辑
3. **函数定义区** — 所有函数定义

## 7. 语法

- 缩进：**tab** 字符（不要使用空格）
- 字符串插值：始终使用花括号 — `"${var}"`，不要写 `"$var"`
- 子表达式：`"$(Get-Date -Format '...')"`
- 参数声明：`param()` 块，并使用带类型的参数（`[string]`、`[switch]`）
- 布尔常量：`$__OK__` 表示真（`"ok"`），`$__NO__` 表示假（`"no"`）
- ANSI 转义：`` "`e" `` 表示 ESC 字符（PowerShell 7.0+）
