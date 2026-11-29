# Logical addressing

[Русский](addressing.md) · [Flags and instructions](instruction-set.en.md)

`VARS[index]` is a single one-dimensional logical variable space. Both `ASSIGN` modes take their destination index from `op2`. It is a slot number, not a byte offset or a scope/index pair. The C prototype maps it to `arena->var[index]`. The caller owns the slot count; the VM does not check the index, so programs must supply a valid index.

Literal assignment and assignment from a computation result differ only in the source, not in how they address the destination. Reading from a variable slot and name-binding rules, including the investigation of de Bruijn indexing, are not implemented.
