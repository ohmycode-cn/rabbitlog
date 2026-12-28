<p align="center">
  <img src="https://img.shields.io/badge/language-C%2B%2B26-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white" alt="C++26"/>
  <img src="https://img.shields.io/badge/build-CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white" alt="CMake"/>
  <img src="https://img.shields.io/badge/status-hiatus%20until%202027-orange?style=for-the-badge" alt="Status"/>
  <img src="https://img.shields.io/badge/license-GPL--3.0-green?style=for-the-badge" alt="License"/>
</p>

<h1 align="center">🐇 rabbitlog</h1>

<p align="center"><em>A logging library implemented on the C++26 compilation standard.</em></p>

**rabbitlog** aims to provide high-performance, high-concurrency logging for modern C++ applications. This repository is a ground-up rewrite of the archived [rabbitlog-old](https://github.com/ohmycode-cn/rabbitlog-old) codebase.

The project is still in its early stages. Development is currently on hiatus and is planned to resume in 2027.

## 🗂️ Project Layout

```
./
 |__ .cfg                        # Project configuration (key index)
 |   |__ env.ini                 # Required dir/file index checked by --init envr
 |__ .exa                        # C++ file template definitions
 |   |__ cxx.ini                 # Header/source templates and scaffold spec
 |__ .lib                        # Script resource library
 |   |__ help                    # Per-script help documents
 |   |   |__ mkfile.sh.txt       # Help text for mkfile.sh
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
 |   |   |__ c++.md              # C++ style guide (placeholder)
 |   |   |__ go.md               # Go style guide (placeholder)
 |   |   |__ py3.md              # Python style guide (placeholder)
 |__ log                         # Runtime log output (reserved)
 |__ rbb                         # C++ core library
 |   |__ inc                     # Public headers
 |   |__ src                     # Implementation sources
 |__ shared                      # Agent session workflow
 |   |__ agent                   # Workflow format definition
 |   |   |__ readme.md           # Workflow rules and session block format
 |   |   |__ submit.ini          # Session block state (local, gitignored)
 |__ srs                         # Shared resource scripts (multi-language)
 |   |__ readme.md               # Overview (placeholder)
 |   |__ shared.go               # Go shared utilities (placeholder)
 |   |__ shared.ps1              # PowerShell shared utilities (placeholder)
 |   |__ shared.py               # Python shared utilities (placeholder)
 |   |__ shared.sh               # Bash shared logging utilities
 |__ test                        # Test tree
 |   |__ rbb                     # Unit tests for the C++ core
 |   |   |__ api                 # Google Test API entry
 |   |   |   |__ googletest      # Vendored GoogleTest framework
 |   |   |__ ife                 # Only test interface, started from rbb/src/main.cpp
 |   |   |   |__ inc             # Test interface headers
 |   |   |   |__ src             # Test interface sources
 |   |   |__ inc                 # Test headers
 |   |   |__ src                 # Test sources
 |   |__ srs                     # Tests for shared resource scripts
 |   |   |__ bash                # Bash tests
 |   |   |__ golang              # Go tests (reserved)
 |   |   |__ powershell          # PowerShell tests (reserved)
 |   |   |__ python              # Python tests (reserved)
 |__ tmp                         # Test scratch output (content ignored)
 |__ .gitignore                  # Git ignore rules
 |__ .project.ini                # Project metadata (license key for templates)
 |__ CMakeLists.txt              # Build definition (C++26, rbb glob, UNIT_TEST_MODE)
 |__ LICENSE                     # GPL-3.0 license text
 |__ README.md                   # Project introduction (C++26 header)
 |__ author.ini                  # Commit author identity (local, gitignored)
 |__ dirf_struct.txt             # This directory structure document
 |__ local.mkstd.cmake           # Compile-standard module (untracked, created manually)
 |__ mkfile.sh                   # C++ header/source pair scaffolding script
 |__ runcmp.sh                   # Build and test driver script
```



