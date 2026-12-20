# ADR-DRAFT — Lexical Scope Qualification

[Русский](ADR-DRAFT-lexical-scope-qualification.md) · [Research](../README.en.md) · [Tape normalization](ADR-DRAFT-tape-normalization-and-offset-resolution.en.md)

**Project:** Ruby Surface NAM Radix

**Status:** Draft · **Type:** research étude

## Objective and stage boundary

Make lexical ownership explicit on an already marked Ruby tape.
Qualification enriches names; it neither resolves method calls nor computes
offsets. A later reference resolution pass uses qualified names to connect a
use to its definition or binding.

## Lexical qualification

Source:

```ruby
module M
  class Person
    def age_after(x)
      y = x + 10
      return y
    end
  end
end
```

Conceptual qualified names:

```text
module*M
module*M.class*Person
module*M.class*Person.method*age_after
module*M.class*Person.method*age_after.parameter*x
module*M.class*Person.method*age_after.local*y
```

The tape records which scope owns each name. A separate scope tree is not
required as a permanent program representation. The notation is illustrative,
not an accepted markup format.

## Instance qualification

In the straight-line sequence `a = Person.new; a.name; a = Company.new; a.name`,
the two uses of `a.name` might be represented as `Person_instance_a.name`
and `Company_instance_a.name`. Reassignment changes what is known at later
program positions, not the variable's lexical scope. If the class cannot be
determined statically at a position, do not guess.

## Composition and invariants

`Marked Tape → Lexical Scope Qualification → Instance Qualification → Reference Resolution → Offset Resolution`

Each stage is a separate tape transformation. Use sequential passes and Refal
as appropriate; the algorithms are open.

- Qualification must preserve source semantics and represent scope on the tape.
- Subsequent binding must connect a use to the correct definition or binding;
  unknown information stays unknown.
- Compute physical offsets after structural changes or recompute them when
  record positions change.

## First experiment

Build a Ruby prototype for modules, classes, methods, formal parameters, local
variables, instance creation, and sequential assignments. Blocks, closures,
branches, inheritance, and dynamic resolution are outside this étude.

**Expected result:** a tape with qualified identifiers suitable for subsequent
reference resolution and offset calculation. The prototype and semantic
preservation checks are still pending.
