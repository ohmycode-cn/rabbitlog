# Bash Shell Code Style Guidelines

Project: `rabbitlog`  
Bash standard: bash 5.0+  
License: GPL 3.0

---

## 1. Naming Conventions

| Element | Pattern | Example |
|---------|---------|---------|
| Public constant | `VAR_NAME` + `readonly` | `ONECE_TIME` |
| Internal constant (immutable) | `__VAR_NAME__` + `readonly` | `__NULL_STRING__`, `__ANSI__` |
| Internal constant (mutable) | `__VAR_NAME__` | `__RESET__`, `__RED__` |
| Local variable | `var_` (trailing underscore) | `msgstr_`, `clr_hc_`, `space_` |
| Function | `fn_name()` | `out_char()`, `now_time()` |
| Private function | `_fn_name_()` | `_internal_helper_()` |
| Script argument | `${1}`, `${2}`, ... | `__DIS_ANSI__="${1}"` |

## 2. Constants

### Public Constants

No double underscores. Intended for external consumers:

```bash
ONECE_TIME="$(date +%F-%H-%M-%S-%3N)"
readonly ONECE_TIME
```

### Internal Immutable Constants

Declare with `__VAR_NAME__` and `readonly` immediately after assignment:

```bash
__NULL_STRING__=""
readonly __NULL_STRING__

__ANSI__="\033"
readonly __ANSI__
```

### Internal Mutable Constants

Assigned at runtime or based on logic. Use `__VAR_NAME__`, no `readonly`:

```bash
__DIS_ANSI__="${1}"

if [[ "${__DIS_ANSI__}" == "${__OK__}" ]]; then
	__RESET__=$__NULL_STRING__
else
	__RESET__="${__ANSI__}${__FONT__}0${__CHAR__}"
fi
```

## 3. Functions

Use the `function` keyword with parentheses:

```bash
function fn_name() {
	# body
}
```

- Local variables MUST use `local` with trailing underscore: `local var_="value"`
- Use `return 0` for success, `return 1` for error
- Output via `echo -e` (not `printf` or `echo` without `-e`)

## 4. Function Annotations

Follow [Google Shell Style Guide](https://google.github.io/styleguide/shellguide.html) function comment style:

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

- Comments and identifiers are written in professional computer-science English.

## 5. File Header

Every script begins with a header block:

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

## 6. Section Blocks

Organize code into labeled sections using 80-column separator lines with `__START:` / `__ENDOF;` markers:

```bash
###############################################################################
# __START:
# <Section Title>

<content>

# __ENDOF;
###############################################################################
```

### Standard Section Order

1. **Constant Definition Immutable Area** — readonly constants
2. **Constant Definition mutable Area** — runtime constants / logic
3. **Definition Function Area** — all function definitions

## 7. Syntax

- Indentation: **tab** character (not spaces)
- String comparison: `[[ "${a}" == "${b}" ]]` (always quote expansions)
- Arithmetic: `(( ... ))`
- Parameter expansion: always brace-quoted — `"${var}"`, never `$var`
- Boolean constants: `${__OK__}` = true (`"ok"`), `${__NO__}` = false (`"no"`)
