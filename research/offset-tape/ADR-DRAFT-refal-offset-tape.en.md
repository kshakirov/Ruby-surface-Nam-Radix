# Research draft: Refal + Offset Tape for spatial compilation of Ruby

[Русский](ADR-DRAFT-refal-offset-tape.md) · [Research index](../README.en.md)

**Status:** research hypothesis, not an accepted architecture decision.

## Goal and division of work

Explore multiple transformations from Ruby source to flat Spatial VM assembly, without requiring a single pass or a traditional AST. Refal, drawing on Markov normal algorithms, matches constructs and performs symbolic and structural rewrites. A specialized automaton scans source and intermediate representations, annotates regions with positions, lengths, and categories, and handles address calculations. It can give Refal a selected region rather than the whole file. The two mechanisms may alternate.

## Tape and narrowing the search

A tentative entry is `(offset, length, kind, state)`: the start and size of a region, its category, and its processing state. This is not an agreed representation. Start with source annotations; the tape may evolve toward an intermediate machine representation. Prefer addressing regions without copying their text.

A successful transformation should reduce the amount of unresolved work. Skipping already processed regions is a future optimization, not a requirement for the first prototype. A recognized outer construct may still contain unprocessed inner expressions.

The core hypothesis is that the tape may become part of the compiler automaton's configuration, `(Tape, Cursor, Rules)`. A transition may update recognition results and the information that guides the next rewrite.

## Relation to the VM

The target is the existing Spatial VM's flat instruction stream. Name and scope resolution, de Bruijn addressing, offsets and references, and machine operand construction need not use the same mechanism. Radix remains an option where name resolution needs it.

## Experiment and success criterion

Start with `return if x ==0`: the Refal exercise recognizes `return`, records the half-open interval `[0,6)`, and processes the rest. Mark several keywords, build a tape of intervals, give a selected region to Refal, update the markup, and try repeated rewriting to a stable result. Do not optimize the number of passes yet.

Success means demonstrating: Ruby fragment → markup → region selection → Refal rewrite → tape update → Spatial VM instructions.

## Open questions and constraints

- How should nested or overlapping regions be represented? What happens to offsets when a rewrite changes length?
- How do we define progress, termination, and the division of work between Refal and the automaton?
- Can we reach assembly without a traditional AST? When does the tape become a machine configuration rather than a text index?

Keep the compiler experiment separate from the executing VM. Do not commit to a universal compiler or a conventional pipeline, optimize before checking rewrite semantics, or fix the tape representation prematurely. Use small executable experiments.

See [Addendum 01: stable offsets with rewriteable placeholders](ADR-DRAFT-refal-offset-tape-addendum-01.en.md).
