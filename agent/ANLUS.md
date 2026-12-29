# ANLUS — Universal Mandates

**Applies to**: All developers and AI agents participating in the `rabbitlog` project.
**Scope**: Regardless of country or region, regardless of agent role or responsibility.
**Authority**: Non-negotiable. Violations result in permanent exclusion.

---

## Language Standard

Natural-language use is stratified. The project-wide default is professional
computer-science English; a narrow, explicitly enumerated set of documents may
additionally appear in Russian and Chinese.

### Code Comments

Comments inside any code file MUST be written in professional computer-science
English. No other natural language is permitted in code comments.

### Multilingual Documents

Only the following documents may be written in English (`en_us`), Russian
(`ru_ru`) or Chinese (`zh_cn`) — the official languages of three permanent
members of the United Nations Security Council:

- the project introduction `README.md`
- documents under `doc/Introduction/`
- documents under `doc/guidelines/`

Every other document under `doc/` MUST be written in professional
computer-science English. A developer who requires any other national official
language MUST clone this repository or establish a separate documentation
repository, and MUST NOT add the translation to this one.

### Privileged Documents

Documents under `agent/` are privileged. They may be modified only by the
project's original author, or by a party presenting an authorization file
issued by that author. The authorization file carries the permission scope and
its content is obtained only after the author's key signature has verified it.
Modification without that file and signature is prohibited regardless of the
requester's role.

### Project-Wide Default

Commit messages, comments in configuration and build files (`CMakeLists.txt`,
`.cfg/*.ini`, `.gitignore`, `.clang-format`), and any text not covered above
MUST be written in professional computer-science English.

### Violation Consequences

Any member discovered violating this language standard will be:

1. **Removed** from the project team immediately
2. **Permanently banned** from submitting commits, pushes, or issues
3. **Never** accepted back under any circumstances

---

*This document is a core project standard under `project:agent/*`. Modification requires an authorization file issued by the project's original author and verified by the author's key signature.*
