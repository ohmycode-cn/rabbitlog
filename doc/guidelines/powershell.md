# PowerShell Code Style Guidelines

Project: `rabbitlog`  
PowerShell standard: 7.0+  
License: GPL 3.0

---

## 1. Naming Conventions

| Element | Pattern | Example |
|---------|---------|---------|
| Public constant | `VAR_NAME` + `Set-Variable -Option ReadOnly` | `ONECE_TIME` |
| Internal constant (immutable) | `__VAR_NAME__` + `Set-Variable -Option ReadOnly` | `__NULL_STRING__`, `__ANSI__` |
| Internal constant (mutable) | `__VAR_NAME__` | `__RESET__`, `__RED__` |
| Local variable | `var_` (trailing underscore) | `$msgstr_`, `$clr_hc_`, `$space_` |
| Function | `fn_name` | `now_time`, `fmt_info` |
| Private function | `_fn_name_` | `_fmtout_` |
| Script parameter | `$ParamName` (via `param()` block) | `$DisAnsi` |

## 2. Constants

### Public Constants

No double underscores. Intended for external consumers:

```powershell
Set-Variable -Name ONECE_TIME -Value (Get-Date -Format "yyyy-MM-dd-HH-mm-ss-fff") -Option ReadOnly
```

### Internal Immutable Constants

Declare with `__VAR_NAME__` and `Set-Variable -Option ReadOnly`:

```powershell
Set-Variable -Name __NULL_STRING__ -Value "" -Option ReadOnly
Set-Variable -Name __ANSI__ -Value "`e" -Option ReadOnly
```

### Internal Mutable Constants

Assigned at runtime or based on logic. Use `__VAR_NAME__`, no `ReadOnly`:

```powershell
$__DIS_ANSI__ = $DisAnsi

if ($__DIS_ANSI__ -eq $__OK__) {
	$__RESET__ = $__NULL_STRING__
} else {
	$__RESET__ = "${__ANSI__}${__FONT__}0${__CHAR__}"
}
```

## 3. Functions

Use the `function` keyword without parentheses:

```powershell
function fn_name {
	# body
}
```

- Declare parameters in a `param()` block at the top of the function body
- Local variables use the trailing-underscore convention: `$var_ = "value"`
- Use `return` for early exit; errors via `Write-Error`
- Output via `Write-Output` (capturable) rather than `Write-Host`

## 4. Function Annotations

Follow [Google Shell Style Guide](https://google.github.io/styleguide/shellguide.html) function comment style:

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

- Comments and identifiers are written in professional computer-science English.

## 5. File Header

Every script begins with a header block:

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

## 6. Section Blocks

Organize code into labeled sections using 80-column separator lines with `__START:` / `__ENDOF;` markers:

```powershell
###############################################################################
# __START:
# <Section Title>

<content>

# __ENDOF;
###############################################################################
```

### Standard Section Order

1. **Constant Definition Immutable Area** — `Set-Variable -Option ReadOnly` constants
2. **Constant Definition mutable Area** — runtime constants / logic
3. **Definition Function Area** — all function definitions

## 7. Syntax

- Indentation: **tab** character (not spaces)
- String interpolation: always brace-quoted — `"${var}"`, never `"$var"`
- Subexpressions: `"$(Get-Date -Format '...')"`
- Parameter declaration: `param()` block with typed parameters (`[string]`, `[switch]`)
- Boolean constants: `$__OK__` = true (`"ok"`), `$__NO__` = false (`"no"`)
- ANSI escape: `` "`e" `` for the ESC character (PowerShell 7.0+)
