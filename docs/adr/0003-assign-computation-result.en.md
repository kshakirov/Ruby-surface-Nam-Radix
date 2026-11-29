# ADR-003: `ASSIGN` from a computation result

[Русский](0003-assign-computation-result.md) · [ADR index](README.en.md)

**Decision status:** accepted. See the [instruction set](../spatial-vm/instruction-set.en.md) for implementation and test status.

## Context

[ADR-002](0002-assign-immediate-literal.en.md) describes literal assignment. The VM already has a separate `Machine.result` where `INT_ADD` stores its result. We need to write that result to a variable without recomputing it.

## Decision

For `ASSIGN`, bit 3 in `flags` selects `Machine.result` as the source; the first mode uses the exact field value `0x08`. The source is `Machine.result.value` and the destination is `VARS[op2]`. `op1` and `op3` are unused. The first experiment is limited to an immediate result; indirect results and flag combinations are not defined.

Acceptance example: with `x` at address 0, `x = 5 + 3` must leave `VARS[0].value == 8` after addition and assignment.
