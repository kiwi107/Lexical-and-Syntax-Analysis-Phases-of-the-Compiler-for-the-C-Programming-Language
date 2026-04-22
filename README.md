# C Compiler — Lexical & Syntax Analysis

> A from-scratch implementation of the **Lexical Analysis** and **Syntax Analysis** phases of a compiler for the **C programming language**, built in modern C++.

![Parse Tree Preview](parse_tree.svg)

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Architecture](#project-architecture)
- [Lexical Analysis (Lexer)](#-lexical-analysis-lexer)
  - [Token Categories](#token-categories)
  - [Symbol Table](#symbol-table)
- [Syntax Analysis (Parser)](#-syntax-analysis-parser)
  - [Grammar Rules](#grammar-rules)
  - [Parse Tree](#parse-tree)
  - [Error Reporting](#error-reporting)
- [Parse Tree Output](#-parse-tree-output)
- [Build & Run](#-build--run)
- [Project Structure](#-project-structure)

---

## Overview

This project implements the **front-end pipeline** of a compiler for the C programming language — the two foundational phases that transform raw source text into a structured, validated representation:

1. **Lexical Analysis** — Scans source code and categorizes every character sequence into typed tokens according to the C language specification.
2. **Syntax Analysis** — Consumes the token stream, enforces grammar rules, builds a symbol table, and produces a **visual Parse Tree** as SVG output.

---

## Features

| Feature | Details |
|---|---|
| **Full Tokenizer** | Regex-based lexer covering all C token types |
| **Parse Tree Generation** | Hierarchical tree output rendered as SVG via Graphviz |
| **Symbol Table** | Tracks declared identifiers and their current values |
| **Error Reporting** | Descriptive syntax errors with the offending token |
| **`if-else` Parsing** | Full conditional branching with nested blocks |
| **`while` Loop Parsing** | Iterative block parsing with condition validation |
| **Variable Declarations** | Type-specifier + declarator + optional initializer |
| **Assignment Parsing** | Arithmetic assignment expressions `x = x + 1;` |
| **Multi-base Numerics** | Decimal, Octal, Hexadecimal, and Binary literals |
| **Pointer Declarations** | Pointer declarator support (`*identifier`) |

---

## Project Architecture

```
Source Code (string)
        │
        ▼
┌───────────────────┐
│  LexicalAnalysis  │   ← Regex engine tokenizes input
│     (Lexer)       │   ← Fills Symbol Table for identifiers
└────────┬──────────┘
         │  Token Stream
         ▼
┌───────────────────┐
│     Parser        │   ← Recursive-descent grammar rules
│  (Syntax Analysis)│   ← Validates structure & scoping
└────────┬──────────┘
         │  parseTreeNode* (AST/Parse Tree)
         ▼
┌───────────────────┐
│  Parse Tree SVG   │   ← Graphviz DOT → SVG visualization
│  (parse_tree.svg) │   ← Terminal nodes in RED
└───────────────────┘
```

---

##  Lexical Analysis (Lexer)

**File:** `LexicalAnalysis.h` / `LexicalAnalysis.cpp`

The `LexicalAnalysis` class implements a **regex-based, maximal-munch tokenizer**. All token patterns are stored as an ordered array of `(name, regex)` pairs. The input string is matched against the combined alternation regex, and each match is classified by checking which individual pattern it satisfies — ambiguities are resolved by pattern priority order.

Whitespace and comments are recognized and silently skipped.

### Token Categories

| Category | Examples |
|---|---|
| `TYPE_SPECIFIER` | `int`, `float`, `char`, `double`, `void`, `long`, `short` |
| `KEYWORD` | `if`, `else`, `while`, `for`, `return`, `struct`, `enum`, `static`, `const`, ... |
| `IDENTIFIER` | `main`, `x`, `myVar`, `_count` |
| `BASE10 INTEGER` | `0`, `42`, `1024` |
| `BASE16` | `0xFF`, `0x1A3C` |
| `BINARY` | `0b1010`, `0B0011` |
| `BASE8` | `0755`, `017` |
| `FLOATING NUMBER` | `3.14`, `2.0e10` |
| `STRING_LITERAL` | `"hello world"` |
| `CHARACTER_LITERAL` | `'a'`, `'\n'` |
| `COMMENT` | `// line comment`, `/* block */` |
| Arithmetic Operators | `+`, `-`, `*`, `/`, `%`, `++`, `--` |
| Relational Operators | `==`, `!=`, `<`, `>`, `<=`, `>=` |
| Logical Operators | `&&`, `\|\|`, `!` |
| Bitwise Operators | `&`, `\|`, `^`, `~`, `<<`, `>>` |
| Assignment Operators | `=`, `+=`, `-=`, `*=`, `/=`, `%=`, `<<=`, `>>=`, `&=`, `\|=`, `^=` |
| Punctuation | `{`, `}`, `(`, `)`, `[`, `]`, `;`, `,`, `.`, `->` |
| `Invalid token` | Anything not matching any other pattern |

### Symbol Table

The `LexicalAnalysis::symbolTable` is a **static `std::map<string, Token>`** that persists across the entire compilation. Every time a new identifier is declared and parsed, it is inserted into the symbol table via `addToTable()`. During parsing, the symbol table is consulted to:

- **Prevent redeclaration** — re-declaring an already-defined identifier triggers a "Can't redefine variables" error.
- **Enforce use-before-declaration** — using an undeclared identifier in an expression or assignment causes an "undefined" error immediately.

---

##  Syntax Analysis (Parser)

**File:** `Parser.h` / `Parser.cpp`

The `Parser` class implements a hand-written **recursive-descent parser** (top-down, predictive). It operates on the token stream produced by the lexer and builds a `parseTreeNode` tree that mirrors the grammatical structure of the source code.

### Grammar Rules
This parser supports a simplified C-like grammar.

#### Program Structure

- A program consists of zero or more entry points.
- The only valid entry point is:

`int main() { ... }`

---

#### Blocks

Inside `main`, a block can be one of:

- Variable declaration  
- If statement  
- While loop  
- Assignment  

---

#### Variable Declarations

**Syntax:**

`TypeSpecifier var [= value], var [= value], ...;`

**Examples:**

`int x;`  
`int x = 5, y, *z = 10;`

---

#### Declarators

A declarator can be:

- A variable name: `x`  
- A pointer: `*x`, `**ptr`  

---

#### Initializers

- Must be a simple arithmetic expression.

---

#### Arithmetic Expressions

Supported forms:

- Integer (optional sign): `5`, `-10`, `+3`  
- Variable: `x`  

---

#### If Statement

**Syntax:**

`if (condition) { ... }`

**Optional else:**

`else { ... }`

---

#### While Loop

**Syntax:**

`while (condition) { ... }`

---

#### Boolean Expressions

Supported conditions:

- Variable vs variable: `x < y`  
- Variable vs integer: `x >= 10`  

---

#### Assignment

**Syntax:**

`variable = value;`

**Examples:**

- Assign integer: `x = 5;`  
- Assign variable: `x = y;`  
- Simple operations:  
  `x = y + z;`  
  `x = y - 3;`  

---

### Parse Tree

The parse tree is built using the `parseTreeNode` struct:

```cpp
class parseTreeNode {
public:
    std::string name;       // node label
    bool isTerminal;        // true = leaf (token), false = non-terminal
    std::deque<parseTreeNode*> children;
};
```

- **Non-terminal nodes** (grammar rule nodes) are rendered in **black** in the SVG.
- **Terminal nodes** (actual tokens from source) are rendered in **red** in the SVG.

The visualization pipeline uses **Graphviz**:

```
Parse Tree (in memory)
      │
      ▼  visualize_parse_tree()
parse_tree.dot  (DOT format)
      │
      ▼  dot -Tsvg
parse_tree.svg  (opened automatically)
```

Unique node IDs are generated using a counter to correctly handle repeated token names (e.g., multiple `;` tokens) without merging nodes in the graph.

### Error Reporting

Errors are stored in `Parser::error` string and printed to `stdout`. The parser reports:

| Error | Trigger |
|---|---|
| `Error near X expected Y` | `match()` called but token type/name mismatches |
| `Can't redefine variables` | Identifier already present in symbol table |
| `X is undefined` | Identifier not found in symbol table during expression |
| `Error: Expected entry point int main(){}` | Source doesn't begin with `int main()` |
| `Error: Expected semicolon at the end of declaration` | Missing `;` after variable declaration |
| `Error: Invalid expression syntax near: X` | Unrecognized boolean expression structure |

---

## Parse Tree Output

The following SVG was generated by compiling and running the compiler on this input C snippet:

```c
int main()
{
    int x = 2;
    if (x > 5)
    {
        x = x + 1;
    }
    else
    {
        x = x - 1;
    }
}
```

### Example 1 — `if-else` with variable declaration

The resulting parse tree for the snippet above:

![Parse Tree Output](parse_tree.svg)

> 🔴 **Red nodes** = terminal tokens (actual source code tokens)  
> ⚫ **Black nodes** = non-terminal nodes (grammar rule derivations)

### Example 2 — `while` loop with nested `if-else`

```c
int main()
{
    int x = 2;
    while (x > 5)
    {
        int y = 6;
        if (y % 2 == 0)
        {
            x = 6;
        }
        else
        {
            x = 7;
        }
    }
}
```

The resulting parse tree for the snippet above:

![Parse Tree 2 Output](parse_tree2.jpeg)

> 🔴 **Red nodes** = terminal tokens (actual source code tokens)  
> ⚫ **Black nodes** = non-terminal nodes (grammar rule derivations)

---

## Build & Run

### Prerequisites

- `g++` (GCC with C++11 or later)
- [`Graphviz`](https://graphviz.org/download/) installed and `dot` on your `PATH` (required for SVG visualization)

### Using Make

```bash
# Build the compiler
make

# Build and run
make run

# Clean build artifacts
make clean
```

### Manual Compilation

```bash
g++ main.cpp Parser.cpp LexicalAnalysis.cpp -o Compiler
./Compiler
```

### Expected Output

On successful parse, the program will:

1. Print any assignment side-effects to `stdout`
2. Write `parse_tree.dot` (Graphviz DOT format)
3. Render `parse_tree.svg` via `dot`
4. Open `parse_tree.svg` automatically

On error, it will print a descriptive error message and exit.

---

## Project Structure

```
.
├── main.cpp              # Entry point: test input, drives lexer + parser + SVG
├── LexicalAnalysis.h     # Token class, regex patterns, symbol table declaration
├── LexicalAnalysis.cpp   # getTokens(), addToTable(), read_file()
├── Parser.h              # Parser class declaration, all grammar method signatures
├── Parser.cpp            # Full recursive-descent parser implementation
├── parseTreeNode.h       # Parse tree node struct definition
├── Makefile              # Build targets: all, run, clean
├── parse_tree.svg        # Sample SVG output (Graphviz-rendered parse tree)
└── Compiler.exe          # Pre-built Windows executable
```

---

## Key Design Decisions

- **Ordered regex patterns** — Pattern priority is resolved by array ordering, ensuring e.g. `==` matches before `=`, `++` before `+`, and keywords before identifiers.
- **Maximal munch** — The combined alternation regex allows the C++ `<regex>` engine to find the longest possible match at each position.
- **Recursive descent** — Each grammar non-terminal maps to exactly one method in the `Parser` class, making the grammar rules explicit and easy to extend.
- **Lookahead** — The parser uses `currentToken` as a single-token lookahead alongside direct lookahead into the `buffer` deque (up to 4 tokens) for boolean expression disambiguation.
- **Unique node IDs in DOT output** — A monotonically increasing counter is appended to each node's name in the DOT file, correctly handling repeated token values in the graph without incorrectly merging nodes.


