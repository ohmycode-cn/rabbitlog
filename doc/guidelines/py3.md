# Python 3 Code Style Guidelines

Project: `rabbitlog`  
Python standard: Python 3.12+  
License: GPL 3.0

---

## 1. Naming Conventions

| Element | Pattern | Example |
|---------|---------|---------|
| Class | `ClassName` | `Color`, `Outstd` |
| Function | `func_name()` | `time_string()` |
| Method | `func_name()` | `build()`, `d_string()` |
| Parameter | `param_name` | `highlight`, `bold_font` |
| Local variable | `var_name` | `msgstr`, `clr_hc` |
| Module constant (public) | `VAR_NAME` | `ONECE_TIME` |
| Internal constant | `__VAR_NAME__` | `__NULL_STRING__`, `__ANSI__` |
| Private member / method | `__name__` | `__ansi__`, `__fmt__` |

Functions and methods use snake_case. The double-underscore wrapper marks
internal or private scope, matching the `__VAR_NAME__` convention used by the
bash layer.

## 2. Constants

### Public Constants

No double underscores. Intended for external consumers:

```python
ONECE_TIME: str = "2026 - 12 - 29"
```

### Internal Constants

Declare with `__VAR_NAME__` so scope is visible at every use site:

```python
__NULL_STRING__: str = ""
__ANSI__: str = "\033"
```

### Class Constants

UPPER_CASE on the class body:

```python
class Outstd:
    COLOR = Color()
```

Python has no `readonly`. Immutability is by convention; use `typing.Final`
for values that must never be rebound:

```python
from typing import Final

__ANSI__: Final[str] = "\033"
```

## 3. Functions

Declare with `def` and annotate every parameter and the return:

```python
def time_string() -> str: ...


def build(highlight: bool = False, compatible: bool = False) -> bool: ...
```

- Type hints are mandatory on parameters and returns.
- Prefer an explicit `return` over mutating caller state.
- Use `@staticmethod` for class-scoped helpers that take no `self`.
- Output via `print()`.

## 4. Function Annotations

Follow Google-style docstrings, the PEP 257 equivalent of the bash layer's
`# Description:` / `# Args:` / `# Returns:` block:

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

- Comments, docstrings and identifiers are written in professional computer-science English.

## 5. File Header

Every module begins with a shebang and a module docstring carrying the standard
banner fields:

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

## 6. Section Blocks

Organize a module into fixed ordered regions:

1. Shebang
2. Module docstring
3. Imports
4. Module constants
5. Classes
6. Functions
7. `if __name__ == "__main__":` guard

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

## 7. Syntax

- Indentation: **4 spaces**, never tabs
- String literals: double quotes
- Interpolation: f-strings, for example `f"[{tag}] {msg}"`
- Type hints on every `def`
- Booleans are `True` / `False`; compare against `None` with `is None`
- No semicolons
- Builtin generics (`list[str]`, `dict[str, str]`) over `typing.List` / `typing.Dict`
