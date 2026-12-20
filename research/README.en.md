# Research

[Русский](README.md) · [Engineering documentation](../docs/README.en.md)

## Working with études

An étude examines the semantics of one language construct and how to map it
onto the machine.

1. Study the construct's semantics.
2. Define its representation in symbolic assembly.
3. Separate compiler responsibilities from VM responsibilities.
4. Specify test cases.
5. Build an experimental implementation.
6. Record results, hypotheses, and unresolved work.

A research pass can finish before all test cases are implemented. We study
different constructs and then return to earlier études with a better
understanding. The test cases remain semantic commitments; architecture and
implementation may change.

- Keep the VM minimal by composing simple operations to express complex constructs.
- Do not lock in architecture before testing it through études.
- One VM étude, one test file: plain C and `assert`.

**Minimalism is a result of research, not an initial guess.**

## Étude 02 — Local Variables and Assignment

**Status:** first research pass complete; implementation partial. Track the
remaining checks in [issue #2](https://github.com/kshakirov/Ruby-surface-Nam-Radix/issues/2).

- A single assignment stores a value in its destination variable and yields
  that value as an expression. The VM invariant is that every successful
  single assignment updates both the destination slot and `RESULT`.
- For `x = 5 + 3`, an arithmetic instruction produces `RESULT`, then
  `ASSIGN` uses it as the assignment source.
- Seven VM cases are planned: a literal, a computed result, another
  variable, addition with one or two addressed operands, a variable update,
  and chained assignment. The [test file](../prototype/spatial-vm/test/etude_02_assignment.c)
  implements and runs only the literal case so far.
- Lowering multiple assignment to a sequence of simple instructions is a
  separate Refal étude. It is compiler work, not a requirement to add a
  complex VM instruction.

Proposed pipeline: Ruby → symbolic assembly → name resolution → machine
instructions → Spatial VM. This is a work plan, not an end-to-end implementation.

## Research directions

[Draft: Tape Normalization and Offset Resolution](offset-tape/ADR-DRAFT-tape-normalization-and-offset-resolution.en.md) —
composing Refal passes with sequential name resolution; Ruby prototype.

[Draft: Lexical Scope Qualification](offset-tape/ADR-DRAFT-lexical-scope-qualification.en.md) —
a separate étude before reference and offset resolution.

These are research directions, not promises about the running VM. Record the
hypothesis or question, its status, a minimal experiment, and a checkable
success criterion.

| Direction | Question and experiment |
| --- | --- |
| Ruby semantics | Study lexical and syntactic rules, behavior, binding, and de Bruijn addressing, using ISO/IEC 30170:2012 as a reference. For each selected construct, compare the behavior of the normalized fragment with that of the Ruby example. |
| Refal / NAM | Explore Markov normal algorithms and symbolic rewriting. In the [Refal experiments](../rewriting/refal/), recognize and rewrite a small Ruby fragment while preserving its intended meaning. Gradual narrowing of the search and lowering to VM instructions are research topics. Supercompilation is a separate topic. |
| Offset Tape | [Hypothesis](offset-tape/ADR-DRAFT-refal-offset-tape.en.md) and [stable-offset addendum](offset-tape/ADR-DRAFT-refal-offset-tape-addendum-01.en.md). Check interval markup, selected-region rewriting, and preservation of neighboring offsets. |
| Spatial computation | Explore addressable code and data, continuations, and recursion without a conventional physical call stack. A future experiment should return to the right address after nested calls, then test recursion. Neither is implemented in the running VM. |
