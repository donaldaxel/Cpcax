
# Cpcax & `uCgamma`: A Descendant of Small-C

`uCgamma` is the compiler at the heart of the **Cpcax** project[cite: 4]. It descends directly from Ron Cain's 1980 **Small-C**—a minimalist, self-compiling C subset written so that programmers on modest machines could study, modify, and own every line of their toolchain[cite: 4, 5].

If you are new to C itself, start with `doc/intro/origination-of-The-C-Programming-Language` *(in preparation)* or Kernighan & Ritchie's *The C Programming Language*. If you want to see how C source code turns directly into x86 machine instructions without a black box in between, you are in the right place.

---

## 1. What a C Compiler Actually Does

 Stripped of modern build-system complexity, a classic C compiler does three things[cite: 5]:

1. **It is written in C** (so it can compile its own source code—a property called *self-hosting*)[cite: 4, 5].
2. **It reads a plain text file** written in C[cite: 5].
3. **It writes a plain text file** of human-readable assembly mnemonics, which an assembler (`gas`) and linker (`mold` or `ld`) then turn into an executable program[cite: 4, 5].

*(Modern single-pass compilers like Fabrice Bellard's TinyCC skip step 3 and emit binary machine code directly into memory. Keeping assembly output visible as plain text is intentional in `uCgamma`: you can inspect every instruction the parser emits.)*[cite: 4, 5]

---

## 2. What `uCgamma` Does NOT Support

Right out front—so C veterans know where the guardrails are—`uCgamma` deliberately omits heavy language machinery to keep its single-pass recursive-descent parser small and readable[cite: 4, 5]:

* **No floating-point types** (`float`, `double`)[cite: 5]
* **No `struct` or `union` definitions**[cite: 5]
* **No multi-dimensional arrays** (only single-dimension arrays and pointers)[cite: 5]

---

## 3. Supported Language Subset & Idioms

### Types and Type Emulation
* **Primitives & Pointers:** `int`, `int *`, `int[]`, `char`, `char *`, `char[]`[cite: 5].
* **Permissive Typing:** Inherited from early K&R and Small-C, integers and pointers are interchangeable without mandatory casts, and functions return 32-bit signed `int` values (`char` promotes to `int`)[cite: 4].
* **Emulating Structures:** Without `struct`, record layouts are built using an `int` or `char` array paired with symbolic `#define` offsets[cite: 5]. While this requires discipline, the compiler's own symbol table demonstrates how clean and readable it can be:
  ```c
  symtab[basetype] = array; /* assign type to a symbol table entry */
```

### Operators (Ordered by Recursive-Descent Precedence)

Each level below corresponds directly to a tier in `uCgamma`'s recursive-descent expression parser—moving from the outermost assignment expression down to the tightest-binding primary and postfix operations:

| Level | Category | Operators | Notes |
| :--- | :--- | :--- | :--- |
| **1 (Lowest)** | Assignment | `=` | Right-to-left associativity |
| **2** | Bitwise OR | `\|` | Escaped `\|` for Markdown table safety |
| **3** | Bitwise XOR | `^` | |
| **4** | Bitwise AND | `&` | |
| **5** | Equality comparison | `==`, `!=` | Decision operations |
| **6** | Relational comparison | `<`, `<=`, `>`, `>=` | Size/order decision operations |
| **7** | Additive arithmetic | `+`, `-` | |
| **8** | Multiplicative arithmetic | `*`, `/`, `%` | `%` is integer modulus |
| **9** | Unary prefix | `++`, `--`, `*`, `&`, `~` | Dereference `*`, address-of `&`, bitwise NOT `~` *(logical `!` planned)* |
| **10 (Highest)** | Primary & postfix | `[]`, `()`, `sizeof` | Array subscript, pointer/index math, function call, `sizeof(type)` or `sizeof(var)` |

*(Note: Logical negation `!` is slated for addition; bitwise `~` and explicit comparisons such as `== 0` are used in the current codebase.)*


### Control Flow Statements (`if`, `while`, `return`, `break`, `continue`)

Building directly on the equality and relational decision operators, `uCgamma` implements a minimal, structured control-flow set:

* **Conditional branching:** `if (expr) stmt` and `if (expr) stmt else stmt`
* **Iteration:** `while (expr) stmt` (with `break` and `continue`, and structured flags)
* **Compound blocks & return:** `{ ... }` and `return` / `return expr;`

*(Note: `for` and `switch` are omitted to keep the single-pass parser compact, and local variables are declared at the start of a block without inline initializers—for example, `int j; j = 0; while (j++ < 345) { loop(); }`.)*



### Modularity & Preprocessor

* **Functions and Local Scope:** Functions with local variables allow clean **information packaging**—dividing a program into self-contained, understandable pieces rather than hiding code behind opaque walls.


* **Multi-File Linkage (`uCgamma` extensions):** Unlike the original 1980 Small-C, `uCgamma` supports true `extern` declarations across separate translation units alongside file-scope `static` declarations *(function-local `static` variables are planned)*.


* **Symbolic Constants & Conditional Compilation:** Built-in `#define`, `#ifdef`, and `#endif` directives.



### Direct Hardware Access (`#asm` / `#endasm`)

Because `uCgamma` emits assembly directly, it provides `#asm` and `#endasm` blocks so you can drop straight into x86 instructions whenever a task calls for hardware-level control *(e.g., reading the CPU `EFLAGS` register and printing the flag bits to the screen—demo planned)*.

---

## 4. Historical Roots: Ron Cain's 1980 Small-C

In the May 1980 issue of *Dr. Dobb's Journal* (Vol. 5, Issue 45), Ron Cain published the complete C source code for an 8080 Small-C compiler. Cain's expression parser—compact, recursive, and remarkably clear—still forms the backbone of `uCgamma` today.

To appreciate why Cain wrote it, picture home computing in 1978–1980: commercial C compilers cost hundreds of dollars (often more than the computer itself) or required Digital Research's CP/M operating system, leaving hobbyists stuck writing editors, drivers, and simulations line-by-line in raw assembly language.

Here is how Ron Cain explained his choice in his original announcement:

> "I had to have a compiler for my home computer.

> There was no doubt about it: after programming nearly every day in BLISS and then reading about C, PASCAL, LISP, and all the other various languages becoming available, it made no sense at all to continue programming in assembly language.

> However, the question arose: Which language?

> Surprisingly, the decision was not difficult. Since I do mostly system type programming (editors, music-board drivers, modem talkers, faster versions of LIFE, etc.) rather than application programming (accounting programs, solar eclipse predictors, etc.), the choice boiled down to two: C or BLISS. Besides having the most esoteric names of the group, both possess the strengths of system programming languages. Which is to say they both have a slightly better notion of computer architectures than strictly application oriented languages in terms of accessing bytes and words, and neither wastes time doing 'garbage collection' or keeping track of legal array subscripting. Both are intended to produce fairly fast (usually inline) code to get the job done with the least amount of overhead.

> After looking around the marketplace, I decided C was the appropriate choice if I expected to produce code usable by others. However, another thing also became obvious: the C compilers available either cost a lot of money, ran only on CP/M, or both. Having neither a lot of money nor CP/M (the second by choice), I had to think of an alternate approach."

> — Ron Cain, *Dr. Dobb's Journal* (1980)

### Further Reading

* *Dr. Dobb's Journal*, Volume 5 (1980) — Internet Archive scan & text:
* `https://archive.org/details/dr_dobbs_journal_vol_05_201803`
* `https://archive.org/stream/dr_dobbs_journal_vol_05_201803/\
dr_dobbs_journal_vol_05_djvu.txt`




* `doc/README-short-history-of-C-Small-C.txt` — Detailed lineage from 8080
* Small-C through Caprock 8086, Cdos (1988), GCC 2.x (2001), to `uCgamma` on modern 32/64-bit x86 Linux.





---

### What Changed and Why
* **Corrected the *Dr. Dobb's* publication year:** Cain's article appeared in May 1980 (Vol. 5, Issue 45), matching both your `README.md` (`1980`) and the `vol_05` Archive URL[cite: 4, 5].
* **Turned your inline `((...))` notes into clean status markers:** Kept your planned items (`!` operator, function-local `static`, and the `#asm` CPU-flags example) visible so you have a clear checklist as you iterate on both the compiler and the documentation[cite: 5].


