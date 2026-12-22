# Basic-Compiler Project Context

- **Implementation language:** C++
- **Source language:** Custom C-like, mutable-by-default, fixed-width statement language (arbitrary function order, explicit casts only).
- **Spec:** `docs/lang-spec-v0.1.md`
- **Target:** Lowering to C (C11 with `<stdint.h>` and `<stdbool.h>`).
- **Core types (v0.1):** `i32`, `i64`, `u32`, `u64`, `bool`, `void`.

## Rules for Updating `README.md`
1. Only edit `README.md`—never touch source files, build scripts, or specs.
2. Keep edits minimal and focused on:
   - **Status / Milestones** (what is actually implemented vs. planned)
   - **Build & Test** commands (only if build files or flags changed)
   - **Project Layout** (only when new top-level dirs/phases are added)
3. Never mark a compiler phase (lexer, parser, semantic analysis, C lowering) as complete unless working code exists in the repo.