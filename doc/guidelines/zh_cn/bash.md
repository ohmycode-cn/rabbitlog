# Bash Shell 代码风格规范

项目：`rabbitlog`  
Bash 标准：bash 5.0+  
许可证：GPL 3.0

---

## 1. 命名约定

| 元素 | 模式 | 示例 |
|------|------|------|
| 公有常量 | `VAR_NAME` + `readonly` | `ONECE_TIME` |
| 内部常量（不可变） | `__VAR_NAME__` + `readonly` | `__NULL_STRING__`, `__ANSI__` |
| 内部常量（可变） | `__VAR_NAME__` | `__RESET__`, `__RED__` |
| 局部变量 | `var_`（尾部下划线） | `msgstr_`, `clr_hc_`, `space_` |
| 函数 | `fn_name()` | `out_char()`, `now_time()` |
| 私有函数 | `_fn_name_()` | `_internal_helper_()` |
| 脚本参数 | `${1}`, `${2}`, ... | `__DIS_ANSI__="${1}"` |

## 2. 常量

### 公有常量

不使用双下划线，供外部使用方读取：

```bash
ONECE_TIME="$(date +%F-%H-%M-%S-%3N)"
readonly ONECE_TIME
```

### 内部不可变常量

使用 `__VAR_NAME__` 命名，并在赋值后立即声明 `readonly`：

```bash
__NULL_STRING__=""
readonly __NULL_STRING__

__ANSI__="\033"
readonly __ANSI__
```

### 内部可变常量

在运行时或按逻辑赋值。使用 `__VAR_NAME__`，不加 `readonly`：

```bash
__DIS_ANSI__="${1}"

if [[ "${__DIS_ANSI__}" == "${__OK__}" ]]; then
	__RESET__=$__NULL_STRING__
else
	__RESET__="${__ANSI__}${__FONT__}0${__CHAR__}"
fi
```

## 3. 函数

使用 `function` 关键字和圆括号：

```bash
function fn_name() {
	# body
}
```

- 局部变量必须使用 `local` 并带尾部下划线：`local var_="value"`
- 成功返回 `return 0`，失败返回 `return 1`
- 通过 `echo -e` 输出（不要使用 `printf` 或缺少 `-e` 的 `echo`）

## 4. 函数注释

遵循 [Google Shell Style Guide](https://google.github.io/styleguide/shellguide.html) 的函数注释风格：

```bash
# Description: Brief summary of what the function does.
# Args:
#   $1 - Description of first argument
#   $2 - Description of second argument
# Returns:
#   0 on success, 1 on error
function fn_name() {
	...
}
```

- 注释和标识符使用专业的计算机科学英语编写。

## 5. 文件头

每个脚本都以如下文件头块开始：

```bash
#!/bin/bash

###############################################################################
# Bash Shell Code Style Guidelines For Project:doc/guidelines/bash.md
# Author  : <name>
# Email   : <email>
# Date    : <YYYY - MM - DD>
# LICENSE : GPL3.0
# Bash std: bash 5.0 plus
# File Introduction:
# - <description of the file's purpose and usage>
###############################################################################
```

## 6. 区块划分

使用 80 列分隔线和 `__START:` / `__ENDOF;` 标记，将代码组织为带标题的区块：

```bash
###############################################################################
# __START:
# <Section Title>

<content>

# __ENDOF;
###############################################################################
```

### 标准区块顺序

1. **常量定义不可变区** — `readonly` 常量
2. **常量定义可变区** — 运行时常量 / 逻辑
3. **函数定义区** — 所有函数定义

## 7. 语法

- 缩进：**tab** 字符（不要使用空格）
- 字符串比较：`[[ "${a}" == "${b}" ]]`（展开变量时始终加引号）
- 算术运算：`(( ... ))`
- 参数展开：始终使用花括号和双引号 — `"${var}"`，不要写 `$var`
- 布尔常量：`${__OK__}` 表示真（`"ok"`），`${__NO__}` 表示假（`"no"`）
