# Research draft — Addendum 01: stable offsets with rewriteable placeholders

[Русский](ADR-DRAFT-refal-offset-tape-addendum-01.md) · [Refal + Offset Tape](ADR-DRAFT-refal-offset-tape.en.md)

**Status:** research hypothesis; the representation, sizes, and storage strategy are undecided.

Successive text rewrites can change a fragment's length and shift later regions. The proposal is to reserve space for rewriteable placeholders between source regions during preparation. Once prepared, coordinates of the original regions are fixed. Refal or the specialized automaton stores results inside those placeholders, so later passes can reuse the tape without recalculating neighboring offsets.

**Invariant:** rewriting a placeholder leaves the coordinates of all other regions unchanged, as long as rewrites fit the reserved space or use indirection without growing the placeholder.

Open questions: how much space to reserve, what to do when results exceed it, whether to use addressable external storage, how to perform repeated rewrites, and whether a placeholder can hold both processing state and output.

**First experiment:** rewrite a placeholder repeatedly and check that the offsets of adjacent source regions are unchanged.
