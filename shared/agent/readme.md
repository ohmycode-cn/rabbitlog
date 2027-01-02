# Agent Workflow Format

This document defines the workflow rules and session block format for AI agents operating in the `rabbitlog` project.

---

## 1. Mandatory Rules

Agents are **not allowed** to alter mandatory rules on their own.

- Agents may only read and write blocks belonging to their own session ID.
- If access to another session's block is required, the agent must explain the situation and submit a request first.

## 2. Session Block Format

Session state is stored in `submit.ini` using the following format:

```ini
[conversation profession]: <role>
[id]: <session_id>
[requirement]: <task requirement>
<session_id>:{
<content>};
```

The file is local, gitignored state created per session; it is never committed
to the repository.

| Field | Description |
|-------|-------------|
| `[conversation profession]` | Agent role (e.g. `submit agent`) |
| `[id]` | Session identifier (e.g. `ses_ffe5dca915dc1ffe9U60jq4g80`) |
| `[requirement]` | Task requirement or instruction |
| `{ ... };` | Block body — free-form content (summary, status, etc.) |

### Rules

- Each session owns exactly one block.
- Block content is free-form; structured data may be placed inside.
- Agents must not modify blocks belonging to other sessions.
- After task completion, clear the block content to `{};`.

## 3. Agent Workflow

When performing work in this project, agents follow this sequence:

### 3.1 Identity

Read `author.ini` at the project root for commit author identity:

```ini
USER=USER_NAME
MAIL=MAIL_ADDRESS@TARGET.example
```

If `author.ini` is missing, remind the user and offer to create it with explicit consent.

### 3.2 Commit

Follow the rules in `agent/commit-rules.md`:

1. Check changes with `git status` / `git diff`
2. Use professional CS terminology in commit messages (`<type>: <description>`)
3. Never push without explicit user instruction

### 3.3 Code Style

Follow the language-specific guidelines in `doc/guidelines/`:

| Language | Guideline | Translation |
|----------|-----------|-------------|
| Bash | `doc/guidelines/bash.md` | `doc/guidelines/zh_cn/bash.md` |
| C++ | `doc/guidelines/c++.md` | `doc/guidelines/zh_cn/c++.md` |
| Go | `doc/guidelines/go.md` | `doc/guidelines/zh_cn/go.md` |
| Python | `doc/guidelines/py3.md` | `doc/guidelines/zh_cn/py3.md` |

### 3.4 Testing

Place tests in the corresponding `test/` subdirectory. Run all tests before committing.

## 4. File Map

| Path | Purpose |
|------|---------|
| `author.ini` | Commit author identity (authoritative) |
| `agent/commit-rules.md` | Git commit and push rules |
| `shared/agent/readme.md` | This document — workflow format |
| `shared/agent/submit.ini` | Session block state (created per session, gitignored; never committed) |
| `shared/agent/task.md` | Agent handoff notes (local, gitignored; never committed) |
| `doc/guidelines/` | Per-language code style guidelines |
| `doc/guidelines/zh_cn/` | Chinese translations of the guidelines |
