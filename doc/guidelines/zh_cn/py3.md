# Python 3 代码风格规范

项目：`rabbitlog`  
Python 标准：Python 3.12+  
许可证：GPL 3.0

---

## 1. 命名约定

| 元素 | 模式 | 示例 |
|------|------|------|
| 类 | `ClassName` | `Color`, `Outstd` |
| 函数 | `func_name()` | `time_string()` |
| 方法 | `func_name()` | `build()`, `d_string()` |
| 参数 | `param_name` | `highlight`, `bold_font` |
| 局部变量 | `var_name` | `msgstr`, `clr_hc` |
| 模块常量（公有） | `VAR_NAME` | `ONECE_TIME` |
| 内部常量 | `__VAR_NAME__` | `__NULL_STRING__`, `__ANSI__` |
| 私有成员 / 方法 | `__name__` | `__ansi__`, `__fmt__` |

函数和方法使用 snake_case。双下划线包裹用于标记内部或私有作用域，与
bash 层使用的 `__VAR_NAME__` 约定保持一致。

## 2. 常量

### 公有常量

不使用双下划线，供外部使用方读取：

```python
ONECE_TIME: str = "2026 - 12 - 29"
```

### 内部常量

使用 `__VAR_NAME__` 声明，使作用域在每个使用位置都清晰可见：

```python
__NULL_STRING__: str = ""
__ANSI__: str = "\033"
```

### 类常量

在类体内使用 UPPER_CASE：

```python
class Outstd:
    COLOR = Color()
```

Python 没有 `readonly`。不可变性依靠约定；对于必须禁止重新绑定的值，
使用 `typing.Final`：

```python
from typing import Final

__ANSI__: Final[str] = "\033"
```

## 3. 函数

使用 `def` 声明函数，并为每个参数和返回值添加类型注解：

```python
def time_string() -> str: ...


def build(highlight: bool = False, compatible: bool = False) -> bool: ...
```

- 参数和返回值必须提供类型提示。
- 优先使用显式 `return`，而不是修改调用方状态。
- 对于不需要 `self` 的类作用域辅助函数，使用 `@staticmethod`。
- 通过 `print()` 输出。

## 4. 函数注释

遵循 Google 风格 docstring，即 bash 层
`# Description:` / `# Args:` / `# Returns:` 注释块的 PEP 257 对应形式：

```python
def format(params: FormatParams) -> str:
    """Render one log record.

    Args:
        params: The record fields to render.

    Returns:
        The rendered line, terminated by a newline.
    """
    ...
```

- 注释、文档字符串和标识符使用专业的计算机科学英语编写。

## 5. 文件头

每个模块以 shebang 和包含标准 banner 字段的模块 docstring 开始：

```python
#!/usr/bin/env python3
"""
 * Date   : YYYY - MM - DD
 * Author : <name>
 * E-Mail : <email>
 * License: GPL3.0
 * File Introduction:
 * - <description of the module's purpose and usage>
"""
```

## 6. 区块划分

将模块组织为固定顺序的区域：

1. Shebang
2. 模块 docstring
3. 导入语句
4. 模块常量
5. 类
6. 函数
7. `if __name__ == "__main__":` 保护块

```python
#!/usr/bin/env python3
"""Module docstring."""

import sys

__NULL_STRING__: str = ""


class Color:
    ...


def time_string() -> str:
    ...


if __name__ == "__main__":
    sys.exit(0)
```

## 7. 语法

- 缩进：**4 个空格**，禁止使用 tab
- 字符串字面量：双引号
- 字符串插值：f-string，例如 `f"[{tag}] {msg}"`
- 每个 `def` 都必须有类型提示
- 布尔值为 `True` / `False`；与 `None` 比较使用 `is None`
- 不使用分号
- 优先使用内置泛型（`list[str]`、`dict[str, str]`），而不是
  `typing.List` / `typing.Dict`
