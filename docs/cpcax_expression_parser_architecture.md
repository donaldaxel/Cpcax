# uCgamma (Cpcax Small-C) Expression Parser & `lval[]` Semantic Flow

`uCgamma` parses C expressions using a classic Small-C top-down recursive-descent chain (`expression()` $\rightarrow$ `heir1()` $\dots$ $\rightarrow$ `heir11()` $\rightarrow$ `primary()`).

* **Call-chain framing (Levels 0–12):** Level **0** (`expression()`) is the top entry point handling comma sequences, and Level **12** (`primary()`) is the bottom leaf where tokens are consumed and `lval[]` metadata originates. The 11 core C operator precedence tiers live in `heir1()` through `heir11()`.
* **Data flow:** As recursion descends from `0` to `12`, operators with higher precedence bind tighter. As recursion unwinds back up from `12` to `0`, `lval[]` metadata flows upward while 32-bit x86 values are computed in `EAX` (using the hardware stack for left-hand intermediate operands).

---

## 1. Call-Chain & Semantic Flow Map

| Level | Parser \
Function | Operators | `lval[]` State & x86 Register Flow |
| :---- | :-------- | :------ | :---------------------- |
| **0 (Top)** | `expression()` | `;` (sequence) | Flushes any pending address via `rvalue()` so the final result is an rvalue in `EAX`. |
| **1** | `heir1()` | `=` | Reads `lval[SYM]` and `lval[STO]`; pushes LHS address onto stack, evaluates RHS into `EAX`, emits `MOV EAX, (lhs)`. |
| **2** | `heir2()` | `\|` | Pure rvalues: left operand on stack, right in `EAX`; emits `OR` $\rightarrow$ `EAX`. |
| **3** | `heir3()` | `^` | Pure rvalues: left operand on stack, right in `EAX`; emits `XOR` $\rightarrow$ `EAX`. |
| **4** | `heir4()` | `&` | Pure rvalues: left operand on stack, right in `EAX`; emits `AND` $\rightarrow$ `EAX`. |
| **5** | `heir5()` | `==`, `!=` | Inspects `lval[TYPE]`; compares operands via `CMP` + `SETE`/`SETNE` $\rightarrow$ `0` or `1` in `EAX`. |
| **6** | `heir6()` | `<`, `<=`, `>`, `>=` | Inspects `lval[TYPE]` (signed vs. pointer comparison); `CMP` + `SETcc` $\rightarrow$ `0` or `1` in `EAX`. |
| **7** | `heir7()` | `<<`, `>>` | Left operand in `EAX`, shift count in `ECX`; emits `SHL` / `SHR` $\rightarrow$ `EAX`. |
| **8** | `heir8()` | `+`, `-` | Checks `lval[TYPE]` for pointer scaling (`×4` for `int*`); emits `ADD` / `SUB` $\rightarrow$ `EAX`. |
| **9** | `heir9()` | `*`, `/`, `%` | Left operand in `EAX`, right on stack; `CDQ` + `IMUL` / `IDIV` $\rightarrow$ quotient (`EAX`) or remainder (`EDX` $\rightarrow$ `EAX`). |
| **10** | `heir10()` | `-`, `*`, `&`, `++`, `--`, `~`, `!` | Updates `lval[FLAGS]` (e.g., `&` suppresses dereference; `*` marks indirect lvalue); negates, inverts, or increments/decrements `EAX`. |
| **11** | `heir11()` | `[]`, `()` | Uses `lval[SYM]` & `lval[TYPE]`; emits array index scaling (`[]`) or function `CALL` setup (`()`) $\rightarrow$ `EAX`. |
| **12 (Bottom)** | `primary()` | ident, number, string, `sizeof` | **Origin:** populates all `lval[]` slots; loads immediate literal into `EAX` or records symbol address metadata. |

---

## 2. Notable Omissions from Standard ANSI C

* **No logical short-circuit operators (`&&`, `||`):** Control-flow branching inside expressions is not implemented; conditional checks use separate `if` statements or bitwise `&` / `|` on `0`/`1` comparison results.
* **No struct/union member operators (`.`, `->`):** `uCgamma` operates on scalar types (`int`, `char`), pointers, and 1D arrays without composite record types.

---

## 3. What is Lvalue
 **L-values** and **Symbol Table** (symtab) are neighboring concepts,
 but they serve different roles in the "life" of a variable.

In a **Recursive Descent Parser**, an L-value isn't exactly a "stage of
materialization, it is a **contract** about how you are going to use a
piece of memory.

* **The lval structure** is a **contract** about how you are going to
use a piece of memory.

### 3.a. The Core Definition of Lvalue
The simplest way to distinguish them is by their position relative to the
assignment operator (`=`):

* **L-value (Left-value):** Refers to a **location** (a memory address). It
represents a "container" that can *hold* a value. It must persist beyond a
single expression.
* **R-value (Right-value):** Refers to the **actual data** (the bits). It
is a temporary "value" that is being moved or operated on.

> **The Mnemonic:** An **L**-value is a **L**ocation. An **R**-value is **R**ead-only (usually).


---


## 4. How `lval[]` Moves Up the Tree

1. **Creation at the Leaf (`primary()`):** When `primary()` sees an identifier, it looks up the symbol table and fills `lval[]` with its symbol pointer (`SYM`), storage class (`STO`), data type (`TYPE`), and indirection flags (`FLAGS`), deferring the actual memory fetch until an operator needs an rvalue.
2. **Modification at Postfix & Unary (`heir11()`, `heir10()`):** Array subscripting (`[]`), pointer dereferencing (`*`), and address-of (`&`) adjust `lval[]` rather than immediately emitting a load, allowing expressions like `&arr[i]` or `*p = 5` to resolve to an address.
3. **Inspection & Consumption (`heir8()`, `heir1()`, `expression()`):**
   * `heir8()` checks `lval[TYPE]` to scale integer offsets during pointer arithmetic.
   * `heir1()` uses the target address recorded in `lval[]` to store the right-hand side of an assignment (`=`).
   * Any binary arithmetic or top-level `expression()` calls `rvalue()` to convert a pending lvalue address into a concrete 32-bit value in `EAX`.


