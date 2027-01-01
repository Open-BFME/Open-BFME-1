# Apt interpreter dispatch consolidation, second pass

## Source ownership

[The first pass](apt-interpreter-merge.md) placed 113 dispatch handlers in
`game/Libraries/Source/Apt/AptActionInterpreter.cpp` on the evidence of the
retail table at VA 0x012D5A68 and the WorldBuilder table at VA 0x013F8978
([placement note](apt-interpreter-placement.md)). It left 17 fragment files
holding 18 more handlers of the same table. This pass moves eleven of them
out of ten files.
The placement basis is the same: each moved handler is a populated slot of the
retail table, and the slot index is its action code.

| Slot | Retail RVA | Symbol | Former file |
| --- | --- | --- | --- |
| 0x15 | 0x008C7950 | `stackSubstring008C7950` | `Rva008C7950StackSubstring.cpp` |
| 0x1C | 0x008CD050 | `Rva008CD050` | `Rva8CD130NamedDispatch.cpp` |
| 0x1D | 0x008CD130 | `rva8CD130NamedDispatch` | `Rva8CD130NamedDispatch.cpp` |
| 0x21 | 0x008C7C80 | `Rva008C7C80` | `Rva008C6C20StringConcat.cpp` |
| 0x3D | 0x008D0B00 | `_FunctionAptActionCallFunction` | `Rva008C6320.cpp` |
| 0x42 | 0x008C8240 | `_FunctionAptActionInitArray` | `ArrayFromStack008C8240.cpp` |
| 0x43 | 0x008D0D80 | `_FunctionAptActionInitObject` | `Rva8D0D80BuildObject.cpp` |
| 0x45 | 0x008CDC00 | `_FunctionRva008CDC00` | `Rva008CDC00TargetPath.cpp` |
| 0x52 | 0x008D0F10 | `_FunctionAptActionCallMethod` | `Rva008D0F10InvokeNamedMember.cpp` |
| 0x9F | 0x008CAC20 | `_FunctionRva008CAC20` | `Rva008CAC20GotoFrame2.cpp` |
| 0xA5 | 0x008CE9E0 | `pushOperandContinue008CE9E0` | `PushOperandContinue008CE9E0.cpp` |

Helpers that only these handlers use moved with them: the two target-path
parsers 0x008C4DA0 and 0x008C6320 (the CallFunction body needs both visible,
see [008d0b00-parser-visibility.md](008d0b00-parser-visibility.md)), the
table insert 0x0089DBC0, the string join 0x008C6C20 and five unwind funclets.
Their placement is an inference from their single caller, not separate file
evidence. No ledger name changed. No EA name is claimed by this pass.

`Rva008C6C20StringConcat.cpp` keeps the string-pool lookup 0x008C3C00. No
evidence ties that body to the interpreter file, so it stays where it was.

## What changed in the bodies

Each handler was rewritten against the destination's existing views instead
of carrying its private copies, then verified byte for byte (22 rows through
`tools/bfme2_sweep.py rehome` and `tools/add_match.py --replace-existing`).
The affected sources verify 166 functions and four data rows.

- 0x008C8240 allocates its array inline while other sites call 0x008A90F0.
  The array class gained a second `operator new` overload with the inline
  allocation; its size argument pairs with the inherited sized delete
  0x008A9120 that the unwind funclet 0x00C59EA0 calls.
- 0x008C7950 calls the two UTF-8 slices of `EAStringC` through the
  one-pointer string view whose copy and destruction the file has inline.
- 0x008CAC20 reads the context fields at each use (macros), as the Try
  handler does; typed local copies changed the prologue.
- 0x008D0F10 keeps its own value and stack views under address-derived
  names (`Rva008D0F10Value`, `Rva008D0F10Stack`) because the destination's
  views of the same objects declare different members.
- The destination already held an inexact copy of 0x008C6C20 (411 bytes
  against retail's 413). It now registers the pooled node through a reference
  to the count, which reproduces retail.

## Not moved

Seven handlers stay in their fragments: 0x13 (`AptActionInterpreterStringEquals.cpp`),
0x14 (`Rva008C77F0PushStringLength.cpp`), 0x3A (`ClearObjectName008CD740.cpp`),
0x3B (`ClearNamedValue008CD8E0.cpp`), 0x49 (`AptActionInterpreterEquals2.cpp`),
0x4A (`AptActionInterpreterToNumber.cpp`) and 0x54 (`Rva008CEE40.cpp`) build an
`AptInteger` or another value inline and store the retail tables
`??_7AptValue@@6B@` and `??_7AptInteger@@6B@` by name. The destination defines
`AptValue` and `AptInteger` as wide views with virtual members, so the same
declaration is a redefinition there (C2373). They need one reconciled
`AptValue` layout first.

## Name comparison

The checker compares each removed file with the destination and pairs
declarations by position. None of the pairs below is a rename of a ledger
symbol.

- `Gen_uws16_00891a80` was the fragment's base class for the sized delete at
  0x00891A80. The destination's `Rva008A9B00` declares that delete itself.
  `Rva008A3160HeaderedDelete` is a different class for the delete at 0x008A3160.
- `flags` named the word at +6 of the fragment's string block, which the moved
  bodies never read. The destination's `AptStringHeader` keeps `m_unknown06`;
  0x008C3C00 compares that word with a 16-bit hash, so `flags` was unsupported.
- `EAStringC` is still declared in the destination and gained the two slice
  members. `BfmeStrVKI` is the destination's separate string view.
- `AptValue`, `AddRef` and `Release` were the TargetPath fragment's view. The
  destination keeps `AptValue` with `addRef` and `release`. `Rva8CD130Value`
  and its `rva008CDE50Slot00` and `rva008CDE50Slot04` are another view.
- `Rva8CCCE0Value` is still the parameter type of `rva8CCCE0ResolveValue`.
  `Rva8CEE00Handler` is unrelated.
- `m_data` and `m_next` remain the +8 and +0x0C fields of `Rva008C3B60Node`.
  `m_field8` and `m_fieldC` belong to `Rva8CE530Context`.
- `Rva008D0F10Value` is the CallMethod handler's own view, renamed from the
  fragment's private `Rva8CD130Value` because the destination already has a
  class of that name with other members. Both names are address-derived.
- `Rva008CCED0BytecodeRunnerValue` and `Rva008CCED0BytecodeRunnerOpcode` belong
  to the bytecode runner. `Rva8CD130Value` is still declared; `symbol` was a
  union member of the fragment's removed call wrapper.
