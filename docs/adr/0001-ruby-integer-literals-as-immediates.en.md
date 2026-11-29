# ADR-001: Ruby integer literals as immediates

[Русский](0001-ruby-integer-literals-as-immediates.md) · [ADR index](README.en.md)

**Status:** accepted · **Date:** 2026-11-22

The prototype preserves the necessary computation semantics of its Ruby subset without reproducing the object model when it is not needed. An integer literal such as `5` in `x = 5` is not boxed as a Ruby `Integer`; it is passed directly as an `ASSIGN` operand with `flags = 0` and stored in the corresponding `VarSlot`.

Instruction operands are `uint32_t`, so an immediate spans 0 through 4,294,967,295. A `uint64_t` variable slot does not extend that range. Negative and out-of-range literals are not represented; detection of out-of-range values or overflow before VM execution is a requirement, not a claim about a working compiler.

Open options for larger integers include signed or 64-bit immediates, addressable values in Arena `DATA`, and fixed-width C23 `_BitInt(N)`. The original GCC 15 observation of `__BITINT_MAXWIDTH__ = 65535` is a compiler property, not a VM format or arbitrary-precision arithmetic. Addressing and `ASSIGN` semantics are covered by separate decisions.
