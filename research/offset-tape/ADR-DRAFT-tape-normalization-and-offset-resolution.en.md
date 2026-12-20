# ADR-DRAFT — Tape Normalization and Offset Resolution

[Русский](ADR-DRAFT-tape-normalization-and-offset-resolution.md) · [Research](../README.en.md)

**Project:** Ruby Surface NAM Radix

**Status:** Draft — a basis for prototyping, not an accepted tape format.

This follows the [Refal + Offset Tape hypothesis](ADR-DRAFT-refal-offset-tape.en.md)
and the [stable-offset addendum](ADR-DRAFT-refal-offset-tape-addendum-01.en.md).

The first standalone étude is [lexical scope qualification](ADR-DRAFT-lexical-scope-qualification.en.md).
It prepares the tape for reference resolution without performing it.

## One tape, specialized transformations

Normalization composes specialized transformations over a shared tape:
`T[i+1] = F[i](T[i])`, with the whole process written `F[n] ∘ … ∘ F[1]`.
Each stage may prepare the input for the next; different tasks may use
different stages and ordering.

- Parsers and other sequential passes recognize and mark the input stream,
  calculate offsets, and fill references.
- Refal matches structural patterns and rewrites expressions.
- Markov normal algorithms specify an ordered rewrite strategy.

One possible order is Ruby source → parser → marked tape → Refal → sequential
reference resolution → Refal → normalized tape.

## Representation and name qualification

The existing [Refal exercise](../../rewriting/refal/ruby-keywords-markup.ref)
can produce this tape:

```text
rk~~returns~~~ rk~~ifs~~~ ri~~xs~~~ ro~~==s~~~ ri~~0s~~~
```

The four-character markers have been checked in the exercise. Fields reserved
for offsets, references, identifiers, and semantic attributes are proposals,
not implemented machinery.

Scope information can be recorded in names on the tape. A conceptual
qualified identifier is `module*M.class*C.method*f.parameter*x`;
this is an example, not accepted syntax.

## Class information depends on program position

For straight-line code `a = Person.new; a.name; a = Company.new; a.name`,
the first use of `a` carries `Person` information and the second carries
`Company` information. A conceptual output could use
`Person_instance_a.name` and `Company_instance_a.name`. Reassignment changes
information for subsequent uses, not earlier ones. Branches and dynamically
determined classes are separate questions.

## Offset resolution

| Marked tape | Resolved tape |
| --- | --- |
| `DEF~~~f1` | `DEF~10~f1` |
| `DEF~~~f2` | `DEF~20~f2` |
| `CALL~~~f2` | `CALL~20~f2` |
| `CALL~~~f1` | `CALL~10~f1` |

`10` and `20` are illustrative. Refal can prepare the `DEF` and `CALL`
records; a specialized sequential pass binds calls to definitions and fills
the fields; Refal can then resume rewriting. The resolution algorithm and
the number of passes are open.

A physical tape position and a `CODE` address belong to different
representations. Structural rewrites can move tape records; fixed-width
markers preserve coordinates only for transformations that preserve length.

## Prototype and open questions

Start in Ruby: try annotation formats, compose passes, qualify names, resolve
references, and check transformations. Later, move performance-critical
passes to Rust as needed. The architecture should not depend on any one
pass's implementation language.

Open questions include field format and width, preserving offsets after
structural changes, physical addresses versus logical references resolved
later, branches, dynamic methods, and where to draw stage boundaries.

**One representation. Multiple computational mechanisms. Composable transformations.**
