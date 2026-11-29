# ADR-002: `ASSIGN` from an immediate literal

[Русский](0002-assign-immediate-literal.md) · [ADR index](README.en.md)

**Status:** accepted · **Date:** 2026-11-22

The instruction has the form `ASSIGN(source, destination)`. For an immediate integer (`flags = 0`), `op1` carries the literal and `op2` carries the Arena variable index. The instruction writes `op1` to `VARS[op2]`; `op3` is unused. For example, `ASSIGN(3, 0)` writes `3` to `VARS[0]`.

Variables form a single logical one-dimensional array. The index is independent of the physical layout. Following Occam and MaxEnt, the design adds no extra structure until it is needed. Other sources are covered by separate decisions.
