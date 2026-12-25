# Basic-Compiler

A C++ compiler implementation targeting C11 for a custom C-like, mutable-by-default, fixed-width statement language.

## Project Status & Milestones

- **Language Specification (v0.1):** [Defined](docs/lang-spec-v0.1.md)
- **Lexer:** Implemented
- **Parser:** Planned / Not Started
- **Semantic Analysis:** Planned / Not Started
- **C Lowering:** Planned / Not Started

## Build & Test

To build the project:
```bash
cmake -S . -B build
cmake --build build
```

To run tests:
```bash
bash projects/01-calcAST/tests/run_tests.sh build/projects/01-calcAST/calc_ast
```

## Project Layout

- `docs/lang-spec-v0.1.md` - Language specification v0.1
- `src/` - Source files
- `projects/` - Playground projects (e.g., `01-calcAST`)
- `CMakeLists.txt` - Build configuration

## Documentation

See the [Language Specification v0.1](docs/lang-spec-v0.1.md) for complete details on syntax, types, grammar, and lowering rules.
