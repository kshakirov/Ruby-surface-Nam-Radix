# ADR-004: Étude 03 — Methods and Continuations

[Русский](0004-methods-and-continuations.md) · [ADR index](README.en.md)

- **Date:** 2026-12-13
- **Status:** first stage, experimental implementation
- **Code snapshot:** [`4d449a4`](https://github.com/kshakirov/Ruby-surface-Nam-Radix/commit/4d449a4)

## Architecture decision

A computation occupies a region in the `CODE` tape addressed by an offset. With static binding, the compiler resolves method names; `DEFINE`, `BIND`, and `END` are symbolic assembly constructs, not opcodes. This compilation layer is not implemented yet.

- `CALL offset` saves a continuation and moves the cursor to the target offset.
- Operandless `RETURN` moves the cursor to the saved return address.
- `CALL` and `RETURN` do not modify `RESULT`; the computation body produces the result separately.
- The initial cursor selects the entry point. The physical layout of bodies in `CODE` does not determine execution order.

## Engineering decision

`Arena` now has a third region, `CONT`. A cell stores the return address and the callee's code address:

```c
typedef struct {
    uint32_t return_offset;
    uint32_t code_offset;
} ContCell;
```

The prototype uses one cell: `CALL` stores the address of the next instruction before jumping, and `RETURN` reads it. The provisional model for nested calls appends entries to `CONT` and logically releases the last active entry on return. Returning need not physically free memory. Nested calls and recursion are not implemented yet.

## Verification status

The [étude](../../prototype/spatial-vm/test/etude_03_method.c) demonstrates a single call and return: the cursor follows `2 → 0 → 1 → 3 → 4` and halts. The check that `x = f()` stores the value `5` from `f` in `x` is still incomplete.

## Open research

Linear `CONT` is the baseline for comparing alternatives: spatial nesting of continuations, computing continuation addresses by analogy with route and conflict solvers, encoding execution paths, and organizing recursion.

**Hypothesis:** Ruby's object semantics do not require an object-based execution machine. A spatial VM with a semantics-preserving translation could constructively establish that claim for the Ruby subset checked. This étude alone does not establish it.
