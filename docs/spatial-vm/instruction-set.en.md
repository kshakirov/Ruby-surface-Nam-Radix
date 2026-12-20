# Spatial VM instruction set

[Русский](instruction-set.md) · [Machine](machine.en.md) · [Addressing](addressing.en.md)

Reference for the prototype on `dev`. An extension found only in the local working tree is labelled separately.

## Instruction format

[`CodeCell`](../../prototype/spatial-vm/arena.h) stores these fields in order:

| Field | Type |
| --- | --- |
| `opcode` | `uint8_t` |
| `flags` | `uint8_t` |
| `op1` | `uint32_t` |
| `op2` | `uint32_t` |
| `op3` | `uint32_t` |

The fields add up to 14 bytes. That is not `sizeof(CodeCell)`: C may insert padding for alignment. No binary storage or interchange format is defined.

## Flags

| Bit | Mask | Purpose | Status |
| --- | --- | --- | --- |
| 0 | `0x01` | Addressing mode for `op1` | Agreed layout; not implemented by current instructions |
| 1 | `0x02` | Addressing mode for `op2` | Same |
| 2 | `0x04` | Addressing mode for `op3` | Same |
| 3 | `0x08` | `Machine.result` as the source for `ASSIGN` | [ADR-003](../adr/0003-assign-computation-result.en.md); local implementation |
| 4–7 | `0xF0` | Reserved | Do not use |

`INT_ADD` and `ASSIGN` compare the **whole** `flags` field against an accepted value. They do not support bit combinations: an unsupported value advances the cursor without writing. `OP_NOP`, `OP_HALT`, `CALL`, and `RETURN` do not read the flags.

## Instructions

The table below describes the current implementation. The required `ASSIGN`
contract is specified separately.

Numeric codes come from [`Opcode`](../../prototype/spatial-vm/machine.h). A dash denotes an unread field.

| Code | Instruction | Flags | `op1` | `op2` | `op3` | Effect |
| --- | --- | --- | --- | --- | --- | --- |
| 0 | `OP_NOP` | Ignored | — | — | — | `cursor += 1`; data and result unchanged |
| 1 | `OP_HALT` | Ignored | — | — | — | `halted = true`; cursor unchanged |
| 2 | `INT_ADD` | `0x00` | Value A | Value B | — | `result.value = A + B`, `result.indirect = false`, `cursor += 1`; no Arena write |
| 3 | `ASSIGN` | `0x00` | Literal | VARS index | — | `VARS[op2].value = op1`, `cursor += 1`; result unchanged |
| 3 | `ASSIGN` | `0x08` | — | VARS index | — | `VARS[op2].value = result.value`, `cursor += 1`; result unchanged |

`INT_ADD` does not check for overflow. The first `ASSIGN 0x08` experiment is limited to a previously computed immediate result: the local implementation neither checks `indirect` nor dereferences the result.

### `ASSIGN` invariant

Every successful `ASSIGN(source, destination)` has two required effects,
regardless of its source or addressing mode:

1. Write the assigned value to the destination variable.
2. Update `RESULT` (`Machine.result`): `result.value` holds the assigned value
   and `result.indirect` describes its representation in `RESULT`. An immediate
   result has `result.indirect = false`.

Each supported mode must explicitly set both result fields, even when it uses
`RESULT` as its source. No additional enforcement mechanism is required yet.
The current `0x00` and `0x08` branches do not explicitly update both fields;
verification of this invariant is part of Étude 02.

## Checks and status

- **On `dev`:** [`main.c`](../../prototype/spatial-vm/main.c) executes two `OP_NOP`s, computes `3 + 5`, independently assigns literal `3` to `VARS[0]`, and halts. It asserts `VARS[0].value == 3` and prints the addition result and halt cursor.
- **Working tree only:** `machine_step` includes an `ASSIGN 0x08` branch, but the checked-in example does not exercise it. Separate acceptance check: for `x = 5 + 3`, run `INT_ADD`, then `ASSIGN 0x08` to slot 0, and check `VARS[0].value == 8`.
- **Étude 03:** `CALL` (opcode 4) stores `cursor + 1` in `CONT` and moves the cursor to `op1`. `RETURN` (opcode 5) reads no operands and resumes at the saved address. Neither instruction modifies `RESULT`. One call and return have been verified; see [ADR-004](../adr/0004-methods-and-continuations.en.md).
- **Not implemented:** reading the source from another variable and nested calls.
- **Acceptance criterion for each successful single assignment:** check the
  destination slot, `result.value`, and `result.indirect`.
