# Research

[Русский](README.md) · [Engineering documentation](../docs/README.en.md)

These are research directions, not promises about the running VM. Record the hypothesis or question, its status, a minimal experiment, and a checkable success criterion.

| Direction | Question and experiment |
| --- | --- |
| Ruby semantics | Study lexical and syntactic rules, behavior, binding, and de Bruijn addressing, using ISO/IEC 30170:2012 as a reference. For each selected construct, compare the behavior of the normalized fragment with that of the Ruby example. |
| Refal / NAM | Explore Markov normal algorithms and symbolic rewriting. In the [Refal experiments](../rewriting/refal/), recognize and rewrite a small Ruby fragment while preserving its intended meaning. Gradual narrowing of the search and lowering to VM instructions are research topics. Supercompilation is a separate topic. |
| Offset Tape | [Hypothesis](offset-tape/ADR-DRAFT-refal-offset-tape.en.md) and [stable-offset addendum](offset-tape/ADR-DRAFT-refal-offset-tape-addendum-01.en.md). Check interval markup, selected-region rewriting, and preservation of neighboring offsets. |
| Spatial computation | Explore addressable code and data, continuations, and recursion without a conventional physical call stack. A future experiment should return to the right address after nested calls, then test recursion. Neither is implemented in the running VM. |
