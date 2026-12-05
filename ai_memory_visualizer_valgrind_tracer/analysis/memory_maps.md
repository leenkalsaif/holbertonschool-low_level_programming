# Memory Maps

## Program 1: stack_example.c

### Overview
`main` holds `x`, passes its address to `increment`, then calls the recursive `factorial(x)`. Everything is on the STACK. No heap memory is used.

### Step 1 - line 20: `main` begins, `int x = 5`
```
STACK                         HEAP
+----------------------+      (empty)
| main frame           |
|   x = 5              |
|   f = (uninitialized)|
+----------------------+
```
- `x` and `f` live until `main` returns (line 26).
- `f` is uninitialized until line 24; reading it before then is undefined behavior.

### Step 2 - line 23: call `increment(&x)`
```
STACK
+----------------------+
| increment frame      |
|   p = &x  -----------+--+
+----------------------+  |
| main frame           |  |
|   x = 5  <-------------+   (p aliases x)
|   f = (uninit)       |
+----------------------+
```
- `p` holds the address of `x`, so `*p` and `x` are the same object.
- Line 15 executes `*p = *p + 1`, so `x` becomes 6.
- When `increment` returns, its frame and `p` are dead. `x` stays 6 because it belongs to `main`'s frame.

### Step 3 - line 24: `factorial(6)` recursion, deepest point
```
STACK (top = lowest on screen)
+----------------------+
| factorial(1)         |  n = 1, returns 1 at line 8 (no result computed)
+----------------------+
| factorial(2)         |  n = 2, result = (waiting)
+----------------------+
| factorial(3)         |  n = 3, result = (waiting)
+----------------------+
| factorial(4)         |  n = 4, result = (waiting)
+----------------------+
| factorial(5)         |  n = 5, result = (waiting)
+----------------------+
| factorial(6)         |  n = 6, result = (waiting)
+----------------------+
| main frame           |  x = 6, f = (uninit)
+----------------------+
```
- There are 6 separate frames, each with its own `n` and its own `result`. They are different objects that merely share names.
- Each frame dies when its call returns. Unwinding: factorial(1) returns 1, factorial(2) computes 2, then 6, 24, 120, 720.
- `result` is first written at line 9, after the recursive call returns.

### Step 4 - line 24 completes: `f = 720`
```
STACK
+----------------------+
| main frame           |
|   x = 6              |
|   f = 720            |
+----------------------+
```
All factorial frames are dead. Their stack slots may be reused by later calls such as `printf`, but nothing may be read from them.

### Lifetimes summary
| Object | Region | Created | Destroyed |
|---|---|---|---|
| `x` | STACK (main) | line 20 | `main` returns, line 26 |
| `f` | STACK (main) | line 21 | `main` returns, line 26 |
| `p` | STACK (increment) | line 23 call | `increment` returns |
| `n`, `result` (x6) | STACK (factorial) | each call | each return |

## Program 2: aliasing_example.c

### Overview
Allocates two heap blocks. `b` is an alias of `a`. `c` is an independent copy.

### Step 1 - line 11: `a = malloc(6)`
```
STACK                       HEAP
+-----------------+         Block A (6 bytes)
| main frame      |         +-------------------+
|  a --------------+------->| (uninitialized)   |
|  b = (uninit)   |         +-------------------+
|  c = (uninit)   |
+-----------------+
```
- Block A lives from `malloc` (line 11) until `free` (line 27).
- 6 bytes is exactly enough for "hello" plus the NUL terminator.

### Step 2 - line 14: `strcpy(a, "hello")`
Block A holds `h e l l o \0`. No pointers change.

### Step 3 - line 15: `b = a`
```
STACK                       HEAP
| a -------------+          Block A
| b -------------+-------->| h e l l o \0 |
```
- `b` is a copy of the pointer value, not of the data. Both hold the same address, so `a == b`.
- There is still only one heap block.

### Step 4 - line 16: `b[0] = 'J'`
Block A now holds `J e l l o \0`. Reading through `a` shows "Jello" because `a` and `b` refer to the same block. Line 17 prints `same=1`.

### Step 5 - line 18: `c = malloc(6)`
```
STACK                       HEAP
| a ----+                   Block A: J e l l o \0
| b ----+------------------>
| c ------------------------> Block C (uninitialized)
```
`c` points to a different block, so `c != a`.

### Step 6 - lines 24-25: `strcpy(c, a); c[0] = 'M'`
Block C holds `M e l l o \0`. Block A still holds `J e l l o \0`, because `strcpy` copied the data and `c` is independent. Line 26 prints `a=Jello c=Mello`.

### Step 7 - line 27: `free(b)`
```
STACK                       HEAP
| a ----+                   Block A: FREED (invalid to access)
| b ----+------------------>
| c ------------------------> Block C: M e l l o \0
```
- `free(b)` releases Block A. It does not change `a` or `b`, so both now hold the address of freed memory. They are dangling pointers.
- `b` was chosen to free it, but `a` would have done the same thing. Freeing both would be a double free.

### Step 8 - lines 28-29: `a = NULL; b = NULL`
Both dangling pointers are cleared. No pointer refers to Block A anymore.

### Step 9 - line 30: `free(c)`
Block C is released. At line 31 no heap blocks remain, so there is no leak.

### Alias and ownership table
| Block | Pointers that refer to it | Who frees it | When |
|---|---|---|---|
| A (line 11) | `a`, `b` (lines 11-27) | `free(b)`, line 27 | once only |
| C (line 18) | `c` | `free(c)`, line 30 | once only |

### Lifetimes summary
| Object | Region | Created | Destroyed |
|---|---|---|---|
| `a`, `b`, `c` | STACK (main) | function entry | `main` returns |
| Block A | HEAP | line 11 | line 27 |
| Block C | HEAP | line 18 | line 30 |

## AI Correction Log

### Example 1
- **Tool/prompt used:** (write the tool name and your exact prompt)
- **What the AI said:** (quote or paraphrase the wrong part)
- **Why it was wrong/incomplete/misleading:** (precise memory reasoning)
- **Correction:** (what actually happens, with line numbers)
- **How I verified:** (see section 4 below)
