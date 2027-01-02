<p align="center">
  <img src="https://img.shields.io/badge/language-C%2B%2B26-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white" alt="C++26"/>
  <img src="https://img.shields.io/badge/build-CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white" alt="CMake"/>
  <img src="https://img.shields.io/badge/status-hiatus%20until%202027-orange?style=for-the-badge" alt="Status"/>
  <img src="https://img.shields.io/badge/license-GPL--3.0-green?style=for-the-badge" alt="License"/>
</p>

<h1 align="center">🐇 rabbitlog</h1>

<p align="center"><em>一个基于 C++26 编译标准实现的日志库。</em></p>

<p align="center">
  <a href="../../README.md">English</a> | <a href="README.ZH_CN.md">中文</a> | <a href="README.RU_RU.md">Русский</a>
</p>

**rabbitlog** 旨在为现代 C++ 应用提供高性能、高并发的日志功能。本仓库是对已归档的 [rabbitlog-old](https://github.com/ohmycode-cn/rabbitlog-old) 代码库的从零重写。

项目仍处于早期阶段。开发目前处于暂停状态，计划于 2027 年恢复。

## 📐 代码风格规范

所有贡献都必须遵循 [`../guidelines/`](../guidelines/) 中的各语言规范：

| 语言 | 规范 | 中文版 |
|------|------|--------|
| C++ | [c++.md](../guidelines/c++.md) | [c++.md](../guidelines/zh_cn/c++.md) |
| Python 3 | [py3.md](../guidelines/py3.md) | [py3.md](../guidelines/zh_cn/py3.md) |
| Bash | [bash.md](../guidelines/bash.md) | [bash.md](../guidelines/zh_cn/bash.md) |
| Go | [go.md](../guidelines/go.md) | [go.md](../guidelines/zh_cn/go.md) |

- 代码与注释使用专业的计算机科学英语编写。
- 在编辑某种语言的代码前，请先阅读对应规范，并在提交前运行该规范要求的格式化、静态检查与测试。
- 中文翻译仅供参考；如翻译与英文原文存在冲突，以英文规范为准。

## 🗂️ 项目布局

```
./
 |__ .cfg                        # Project configuration (key index)
 |   |__ c23.ini                 # C23 test header/source templates
 |   |__ cxx.ini                 # Header/source templates and scaffold spec
 |   |__ env.ini                 # Required dir/file index checked by --init envr
 |__ .github                     # GitHub repository configuration
 |   |__ workflows               # GitHub Actions workflows
 |   |   |__ static.yml          # Static site deployment workflow
 |__ .lib                        # Script resource library
 |   |__ help                    # Per-script help documents
 |   |   |__ mkfile.sh.txt       # Help text for mkfile.sh
 |   |   |__ runcmp.sh.txt       # Help text for runcmp.sh
 |   |__ template                # Scaffold templates for new project files
 |   |   |__ author.ini          # author.ini template
 |   |   |__ local.mkstd.cmake   # local.mkstd.cmake template
 |   |__ readme.md               # Overview (placeholder)
 |__ agent                       # AI agent working standards
 |   |__ ANLUS.md                # Universal mandates (language standard)
 |   |__ APS.md                  # Agent permission standards
 |   |__ commit-rules.md         # Git commit and push rules
 |   |__ readme.md               # Directory overview
 |__ bin                         # Build output (rabbitlog binary)
 |__ doc                         # Project documentation
 |   |__ api                     # API docs (reserved: rbb / srs / test)
 |   |   |__ rbb                 # C++ core API docs (reserved)
 |   |   |__ srs                 # Shared scripts API docs (reserved)
 |   |   |__ test                # Test API docs (reserved)
 |   |__ guidelines              # Per-language code style guidelines
 |   |   |__ bash.md             # Bash 5.0+ style guide
 |   |   |__ c++.md              # C++26 style guide
 |   |   |__ go.md               # Go 1.21+ style guide
 |   |   |__ py3.md              # Python 3.12+ style guide
 |   |   |__ zh_cn               # Chinese translations of the guidelines
 |   |   |   |__ bash.md         # Chinese translation of bash.md
 |   |   |   |__ c++.md          # Chinese translation of c++.md
 |   |   |   |__ go.md           # Chinese translation of go.md
 |   |   |   |__ py3.md          # Chinese translation of py3.md
 |   |__ Introduction            # Translated project introductions
 |   |   |__ AGENT.SYNC.GUIDE.md # Translation synchronization guide
 |   |   |__ README.RU_RU.md     # Russian introduction
 |   |   |__ README.ZH_CN.md     # Chinese introduction
 |__ log                         # Runtime log output (reserved)
 |__ rbb                         # C++ core library
 |   |__ api                     # Reserved API interface directory
 |   |   |__ inc                 # Reserved API headers
 |   |   |__ src                 # Reserved API sources
 |   |__ inc                     # Public headers
 |   |__ src                     # Implementation sources
 |__ shared                      # Agent session workflow
 |   |__ agent                   # Workflow format definition
 |   |   |__ readme.md           # Workflow rules and session block format
 |   |   |__ submit.ini          # Session block state (created per session, gitignored)
 |   |   |__ task.md             # Agent handoff notes (created per session, gitignored)
 |__ srs                         # Shared resource scripts (multi-language)
 |   |__ __init__.py             # Python package marker
 |   |__ readme.md               # Overview (placeholder)
 |   |__ shared.go               # Go shared utilities (placeholder)
 |   |__ shared.ps1              # PowerShell shared utilities (placeholder)
 |   |__ shared.py               # Python shared logging utilities
 |   |__ shared.sh               # Bash shared logging utilities
 |__ test                        # Test tree
 |   |__ rbb                     # Unit tests for the C++ core
 |   |   |__ api                 # Google Test API entry
 |   |   |   |__ googletest      # Vendored GoogleTest framework
 |   |   |__ c                   # C test tree
 |   |   |   |__ inc             # C test headers
 |   |   |   |__ src             # C test sources
 |   |   |__ ife                 # Only test interface, started from test/main.cpp
 |   |   |   |__ inc             # Test interface headers
 |   |   |   |__ src             # Test interface sources
 |   |   |__ inc                 # Test headers
 |   |   |__ src                 # Test sources
 |   |__ srs                     # Tests for shared resource scripts
 |   |   |__ bash                # Bash tests
 |   |   |__ golang              # Go tests (reserved)
 |   |   |__ powershell          # PowerShell tests (reserved)
 |   |   |__ python              # Python tests
 |   |__ main.cpp                # Program entry point, shared by both build modes
 |__ tmp                         # Test scratch output (content ignored)
 |__ .clang-format               # C++ code style format configuration
 |__ .clangd                     # clangd compile database configuration
 |__ .gitignore                  # Git ignore rules
 |__ .project.ini                # Project metadata (license key for templates)
 |__ CMakeLists.txt              # Build definition (C++26, rbb glob, UNIT_TEST_MODE)
 |__ LICENSE                     # GPL-3.0 license text
 |__ README.md                   # Project introduction (C++26 header)
 |__ author.ini                  # Commit author identity (local, gitignored)
 |__ dirf_struct.txt             # This directory structure document
 |__ index.html                  # Static project landing page
 |__ local.mkstd.cmake           # Compile-standard module (untracked, created manually)
 |__ mkfile.sh                   # C/C++ header/source pair scaffolding script
 |__ runcmp.sh                   # Build and test driver script
```



