# Spatial VM state and execution step

[Русский](machine.md) · [Instruction set](instruction-set.en.md)

The `Machine` structure in [machine.h](../../prototype/spatial-vm/machine.h) contains:

| Field | Purpose |
| --- | --- |
| `Arena *arena` | Access to code and variable slots |
| `size_t code_count` | Number of instructions in the code array |
| `size_t cursor` | Current instruction index, not a byte offset |
| `bool halted` | Halt flag |
| `Result result` | Last computation result: `uint32_t value` and `bool indirect` |

[`machine_step`](../../prototype/spatial-vm/machine.c) executes one instruction. It asserts that the machine pointer is non-null, the machine is not halted, and the cursor is within the code array. `OP_HALT` marks the machine halted without moving the cursor. The [example program](../../prototype/spatial-vm/main.c) calls the step function in an outer loop until halt.

With `flags = 0`, `INT_ADD` writes an immediate result and sets `indirect = false`. There is no separate validity flag for a computed result. Indirect results are not supported yet. `CALL` and `RETURN` use one `CONT` cell without changing `RESULT`. The initial `cursor` selects the entry point; nested calls are not supported yet.
