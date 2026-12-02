# uCgamma (Cpcax Small-C)

`uCgamma` is a lightweight, one-pass recursive descent C compiler targeting 32-bit x86 assembly. It implements a core subset of early K&R C, designed primarily for simplicity, self-hosting capability, and educational study of fundamental parsing techniques.

---

## 1. Project Lineage & History

`uCgamma` is the compiler binary component of the broader **Cpcax** umbrella project (which includes standard library helpers, runtime routines, and demo programs). 

* **Origin:** Based on Ron Cain's original 8080 Small-C compiler published in *Dr. Dobb\u2019s Journal* (1980).
* **Lineage:** 8080 Small-C $\rightarrow$ Caprock 8086 $\rightarrow$ Cdos (1988) $\rightarrow$ Linux/GCC 2.x (2001) $\rightarrow$ Modern x86-64 Linux (2025\u20132026).

---

## 2. Technical Overview & Current Features

### Core Architecture
* **Single-Pass Compilation:** Uses recursive descent to emit standard x86 assembly directly during parsing.
* **Self-Hosting:** Able to compile its own source code to yield functional compilers.
* **Typing Model:** Permissive, weakly typed model inherited from early Small-C. Pointers and integers are treated interchangeably without mandatory explicit casting. Functions return 32-bit signed values (`char` promotes to `int`).

### Restricted syntax:
* **This section assumes the reader has a fair amount of knowledge of the C programming language**
* **Data types:** int, char, `int*, char*, int[], char[]`, all of which are categorized as respectively variable, array, pointer, function in the symbol table enumeration.
* **Operators in precedence order from low to high:** 
* assign "=", bitwise OR "|", bitwise XOR "^", bitwise AND "&", equal "==", "!=", compare "<", ">", "<=", ">=", shifts "<<", ">>", additive "+", "-", multiplicative `"*", "/", "%"`, unary `"-", "*", "&", "++", "--", "~", "!"`, postfix [] (), and sizeof().

* **Note: There are no "&&" nor "||" operators, the bitwise operators does not supplant them on a direct basis.

### Active Language Features
* **Linkage & Scope:** True `extern` declarations, supporting separate compilation and link-time binding across multiple source files, alongside `static int` declarations.
* **Integrated Preprocessor:** Built-in handling of `#define`, `#ifdef`, `#endif`, and compiler `#predefines` (with expanded macro table buffer capacity for self-hosting).
* **Code Generation:** Emits clean, human-readable AT&T syntax x86 assembly targeted directly at GNU Assembler (`gas`).

---

## 3. Toolchain & Environment

* **Host System:** x86-64 Linux environment (tested under Linux Mint using 32-bit multilib drivers).
* **Target Output:** 32-bit x86 ELF binaries.
* **Assembler & Linker:** Standard `gas(1)` assembler paired with `mold(1)` for dynamic linking.
* **Build Infrastructure:** Integrated helper scripts (`snapshot-cpcax.sh`) utilizing `rsync` and diff logs for quick iteration. Full build-and-link cycles may execute in under 0.5 seconds on a current system like AMD Ryzen 3 3200G.
* **Include & Toolchain Paths:** Wrapper scripts (such as `mold-wrap.sh`) honor the `$GCC2_HOME` environment variable. Because `uCgamma` does not yet read runtime environment variables directly, `/opt/gcc2` and `/opt/gcc2/uC/include` (for syntax `<includeme.h>`) are currently compiled in as fixed default paths.
* **Debugging Tools:** Verified compatibility with `gdb`, `nm(1)`, and `valgrind`.
* **Host Environment:** On a `x86_64` Linux system you need to install libc6:i386, which provides what is needed to run 32-bit legacy ELF format on a modern system.

---

## 4. Planned Extensions & Project Roadmap

The project aims to keep the parser readable while introducing targeted improvements:

* **Basic Parameter Checking:** Optional function signature parsing to enforce argument count verification at compile time.
* **Unsigned Operations:** Introduction of explicit `unsigned int` / `unsigned char` typing.
* **Explicit Width Types:** Planned additions for fixed-width primitives (`int32`, `int64`).
* **Runtime Bounds Helpers:** Optional runtime check routines to verify pointer bounds against the BSS segment.

---

## 5. Project Status & Documentation

* **Current Status:** In active local development.
* **Additional Documentation:**
  * `doc/README-Cpcax-Small-C.txt` \u2013 Explaining the syntax and ABI documentation (missing).
  * `doc/README-short-history-of-C-Small-C.txt` \u2013 Historical context and detailed revision notes.
  * `doc/Changelog.md` \u2013 Incremental release history.
