# Orthiscript — Custom Programming Language

**Orthiscript** is a custom domain-specific programming language designed and implemented using **Flex** (Lexical Analyzer) and **Bison** (Parser Generator) with a C backend.

## Features Implemented
1. **Custom Identity**: Named `Orthiscript` with the custom file extension `.os`.
2. **Variables**: Dynamic variable declaration and assignment (e.g., `x = 10;`).
3. **Operators**:
   - Arithmetic: `+`, `-`, `*`, `/`
   - Comparison: `>`, `<`, `==`, `!=`, `>=`, `<=`
4. **Control Flow**:
   - Conditional statements: `if (...) { ... } else { ... }`
   - Loops: Fully functional `for` loops (e.g., `for (i = 0; i < 5; i = i + 1) { ... }`)
5. **I/O & String Support**:
   - Output: `print(...)` supporting both numeric/variable expressions and custom string literals (e.g., `print("Orthi");`)
   - Input: `input(...)`
6. **Advanced Features**:
   - Status tracking (`status;`) and audit logging to monitor variable states and lifecycle changes.

## Repository Contents
- `lexer.l`: Flex tokenizer rules.
- `parser.y`: Bison grammar rules.
- `ast.h` & `ast.c`: Abstract Syntax Tree data structures, string evaluation, and tree walker interpreter.
- `main.c`: Driver program for file execution.
- `Makefile`: Build automation script.
- `test.os`: Comprehensive test script covering loops, string printing, and all language requirements.
- `Language_Manual.txt`: User manual and compilation/execution instructions.

## Compilation and Execution
To compile and run your Orthiscript programs, open your terminal in the project directory and run:

```bash
make clean
make
./orthiscript test.os