# mkfile.sh — `--nosrc` / `--noinc` implementation handoff

Audience: implementing agent. Submit agent only prepared this design.
Do not ask the submit agent to implement these flags.

## Goal
Finish functional support for two new CLI flags in `mkfile.sh` (currently stubs that only `fmt_warn`). Also finish small consistency fallout from the `--root` value change.

## Flag semantics (confirmed naming)

| Flag | Meaning | Skip |
|------|---------|------|
| `--nosrc` | no **source** | `.cpp` under `<root>/src` |
| `--noinc` | no **include/header** | `.hpp` under `<root>/inc` |

**Bug in stubs:** warning texts are swapped.

- `--nosrc` currently says "header files" → should say source/`.cpp`.
- `--noinc` currently says "source code files" → should say header/`.hpp`.
- Drop placeholder wording "If this is an expected behavior, please ignore it" once flags are real.

## Design

### Mutable state (`Constant Definition mutable Area`, near `__PATH_ON__`)

```bash
__NOSRC__="${__NO__}"
__NOINC__="${__NO__}"
```

Set to `${__OK__}` when the corresponding flag is parsed (same boolean idiom as `__PATH_ON__`).

### `_parser_`

- `--nosrc)` → `shift`; `__NOSRC__="${__OK__}"`; warn about skipping **source** files.
- `--noinc)` → `shift`; `__NOINC__="${__OK__}"`; warn about skipping **header** files.
- After the existing `--path` / `--file` checks, add both-flags validation:
  - If `__NOSRC__` and `__NOINC__` are both `${__OK__}` → `fmt_error` (nothing to create), `__MKFILE_FLAG__="${__NO__}"`, `return 1`.
- Summary lines may add `Create hpp / Create cpp` (yes/no) for predictability.

### `_mkfile_` (conditional create)

Only validate/build/create what is enabled.

| Step | Header (`__NOINC__` off) | Source (`__NOSRC__` off) |
|------|--------------------------|---------------------------|
| Build path | `hpp_file_=...` | `cpp_file_=...` |
| Dir must exist | `inc_dir_` | `src_dir_` |
| No overwrite | `[[ -e hpp ]]` | `[[ -e cpp ]]` |
| Create | `: > hpp` | `: > cpp` |
| Log | `fmt_done` | `fmt_done` |

- With `--nosrc`: do **not** require `src_dir_` to exist; do not touch `.cpp`.
- With `--noinc`: do **not** require `inc_dir_` to exist; do not touch `.hpp`.
- Preserve philosophy (`.tpt/cxx.ini`): never `mkdir`, never overwrite, fail fast, predictable.

### Docs / help updates (same file)

1. File header supported flags: add `--nosrc`, `--noinc`.
2. `_help_` table rows for both flags.
3. Fix stale `--root` help and panic text: accepted CLI tokens are **`rbb|test`**, not `rbb|test/rbb` (internal dirs remain `rbb` and `test/rbb`).
4. `_parser_` / `_mkfile_` Google-style Annotations must match new behavior (bash.md §4).

### Out of scope

- Content initialization from `.tpt/cxx.ini` templates (already deferred).
- Creating missing directories.
- Tests may be added later under `test/` by the implementer; submit agent does not run tests on handoff.

## Critical file

- `/home/ffmc/projects/dev/rabbitlog/mkfile.sh` only (plus optional help/examples).

## Verification (implementer)

- `bash -n mkfile.sh` and shellcheck clean.
- `--path --file name` → creates both files.
- `--nosrc` → only `.hpp`; no `src` dir requirement.
- `--noinc` → only `.cpp`; no `inc` dir requirement.
- `--nosrc --noinc` → exit 1, no files.
- `--root test` → `test/rbb/.../rbb_test_*`; `--root rbb` warns redundant; other root values fail.
- Never overwrite existing files.
