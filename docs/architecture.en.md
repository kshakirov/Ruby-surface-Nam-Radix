# Architecture

[Русский](architecture.md) · [Documentation](README.en.md)

The goal is to normalize a subset of Ruby and lower it to flat Spatial VM instructions. For now there are two separate experiments:

- [Refal/NAM](../rewriting/refal/) explores recognizing and rewriting Ruby fragments. It does not yet lower them all the way to instructions.
- The [Spatial VM prototype](../prototype/spatial-vm/) executes a hand-written array of `CodeCell` records. The [machine](spatial-vm/machine.en.md) reads instructions from the [Arena](spatial-vm/arena.en.md), holds an intermediate result, and writes values to variable slots.

Use the [instruction set](spatial-vm/instruction-set.en.md) as the reference for the running machine and the [ADRs](adr/README.en.md) for the rationale. [Étude 03](adr/0004-methods-and-continuations.en.md) implements a single `CALL` / `RETURN` using one `CONT` cell. Nested calls, Offset Tape, and Radix-based name resolution remain [research topics](../research/README.en.md).
