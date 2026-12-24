# Language Spec — v0.1

## 1. Overview & Design Goals
- **Style:** C-like, imperative, statement-oriented in v0.1 (expression-valued blocks deferred to v0.2).
- **Target:** Lowering to C (C11 via explicit fixed-width types).
- **Mutability:** Mutable by default (`let x: i32 = 1; x = 2;`).
- **Scope:** Minimalist core; defer strings, heap allocations, generics, and modules to v0.2+.

## 2. File & Entry Point
- **Extension:** `.minic` (example).
- **Entry point:** `fn main() -> i32` (or `void` lowered to returning `0` in C's `main`).
- **Declarations:** Top-level functions may be declared in any order (supports mutual recursion; resolver collects signatures before checking bodies).

## 3. Lexical Rules
- **Whitespace:** Spaces, tabs, `\r`, `\n` are insignificant outside literals.
- **Comments:** Line comments `// ...`; block comments `/* ... */` (decide whether nested).
- **Identifiers:** `[A-Za-z_][A-Za-z0-9_]*`, case-sensitive.
- **Keywords (draft):** `fn`, `let`, `if`, `else`, `while`, `break`, `continue`, `return`, `as`, `true`, `false`, `void`, `bool`, `i32`, `i64`, `u32`, `u64` (adjust widths as desired).
- **Literals:** Decimal integers (optional `_` separators), booleans `true` / `false`.

## 4. Type System
- **Fixed-width primitives:** `i32`, `i64`, `u32`, `u64`, `bool`, `void`.
- **Conversions:** Explicit casts only via `expr as Type` (no implicit widening/narrowing).
- **Type checking rules:**
  - `void` is only valid as a function return type (not a variable or parameter type).
  - Conditions in `if` and `while` must have type `bool`.
  - Function call argument count and types must match the declaration exactly.

## 5. Grammar (Informal)
- **Program:** zero or more `fn` declarations.
- **Function:** `fn <ident>(<params>) -> <type> { <stmt>* }`
- **Statements:**
  - `let <ident>: <type> = <expr>;`
  - `<ident> = <expr>;` (assignment)
  - `if (<expr>) { <stmt>* } (else { <stmt>* })?`
  - `while (<expr>) { <stmt>* }`
  - `break;` / `continue;`
  - `return (<expr>)?;`
  - `<expr>;` (expression statement, e.g., function call)
- **Expressions & Precedence (high to low):**
  1. Primary: literals, identifiers, `(expr)`, calls `f(args...)`
  2. Cast: `as Type` (or postfix/unary—pick one and document associativity)
  3. Unary: `-`, `!`
  4. Multiplicative: `*`, `/`, `%` (left-associative)
  5. Additive: `+`, `-` (left-associative)
  6. Relational: `<`, `<=`, `>`, `>=` (left-associative)
  7. Equality: `==`, `!=` (left-associative)
  8. Logical AND: `&&` (left-associative, short-circuiting)
  9. Logical OR: `||` (left-associative, short-circuiting)

## 6. Semantics & Edge Cases
- **Evaluation order:** Left-to-right for binary operands, casts, and call arguments.
- **Scoping:** Lexical block scopes; shadowing rules (decide: allow in inner blocks, forbid duplicate in same scope).
- **Control-flow exits:** Non-`void` functions must provably return on all paths; semantic analysis rejects missing returns.
- **Integer overflow:** **TBD (v0.1 open question)** — decide whether to document as unspecified/UB (matching C), trap/abort, or wrap via unsigned lowering.
- **Intrinsics (v0.1):** e.g., `print_i32(x: i32) -> void` (maps to a small C runtime helper).

## 7. Lowering Notes (to C)
- Emit `#include <stdint.h>`, `#include <stdbool.h>`, and a minimal runtime header.
- Map `i32` -> `int32_t`, `i64` -> `int64_t`, `u32` -> `uint32_t`, `u64` -> `uint64_t`, `bool` -> `bool`.
- Emit forward C declarations for all functions before their definitions to satisfy arbitrary declaration order.

## 8. Feature Parking Lot (v0.2+)
- Arrays / slices, structs, pointers/references
- Strings & I/O formatting
- Expression-bodied blocks / `if` expressions
- Modules / imports & generics