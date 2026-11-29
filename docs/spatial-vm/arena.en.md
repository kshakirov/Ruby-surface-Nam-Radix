# Arena

[Русский](arena.md) · [Machine](machine.en.md) · [Addressing](addressing.en.md)

In [arena.h](../../prototype/spatial-vm/arena.h), `Arena` holds two pointers: `CodeCell *code` to the instruction array and `VarSlot *var` to the variable slot array. `VarSlot` contains one field, `uint64_t value`. The example's caller provides both arrays; `Arena` does not allocate them or require them to be adjacent.

`CODE` and `DATA` are logical regions of the current prototype. `CONT` and continuation memory management remain research ideas. The [instruction format](instruction-set.en.md) does not define Arena serialization.
