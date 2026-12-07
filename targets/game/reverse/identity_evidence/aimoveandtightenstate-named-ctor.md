# 0x0017F3F0 is AIMoveAndTightenState's (owner, name) constructor

`game/GameEngine/Source/Common/BfmeStateBC.cpp` matched retail 0x0017F3F0 (54 B)
as a private Open-BFME5 view named `BfmeStateBC`. Retail evidence says the class
is `AIMoveAndTightenState`, and the ledger row name is corrected accordingly.

## BFME 1 target evidence

1. Retail 0x0017F3F0 is 54 bytes and follows the 6-byte literal name getter at
   retail 0x0017F3E0, whose matched row `?name@Rva0017F3E0Named@@QBEPBDXZ`
   (game/GameEngine/Source/Common/LiteralNameGetters_01.cpp) returns the shipped
   string `"AIMoveAndTightenState"`. It is the same getter-then-constructor
   sequence this tree already reads at 0x00171910 (AIAttackAreaState),
   0x00171970 (AICowerState), 0x00171A40 (AIRampageState) and 0x0017CA30
   (AIAttackState).
2. Retail 0x0017F3F0's final store installs the vftable at 0x0109A2F0.
   `targets/game/reverse/dir32_addresses.csv` records that virtual address as
   `??_7AIMoveAndTightenState@@6B@`, and slot zero of that table routes through
   ILT 0x00035BB1 to the matched
   `??_GAIMoveAndTightenState@@UAEPAXI@Z` at 0x00185260
   (game/GameEngine/Source/GameLogic/AI/AIMoveAndTightenStateDeletingDestructor.cpp,
   row notes: "exact constructor 0x0017F390 installs vtable 0x0109A2F0 whose
   slot zero routes through ILT 0x00035BB1").
3. The adjacent matched row `??0AIMoveAndTightenState@@QAE@PAVStateMachine@@@Z`
   at 0x0017F390 is the same class's `(StateMachine *)` overload: both bodies
   take the same 54 bytes, call the same AIInternalMoveToState base initialiser
   through ILT 0x00032182, write the same two fields in retail's order, and
   install the same vtable. Two overloads of one constructor, one after the
   other, match the .text layout retail has here.

## What is not claimed

The old name `BfmeStateBC` was an Open-BFME5 private view with no retail
evidence; nothing in the tree spells it except this unit's own comment. No
member, offset, bracing family or vtable slot changes with this correction: the
54 bytes, their relocations and the `.text` extent are unchanged, and only the
class and constructor spelling in the COFF symbol table follows retail's
identity. The `(owner, name)` parameter list stays as the matched body has it.

## Decoration

Retail's incremental-link thunk for this slot (tools/ilt_oracle.py check, thunk
slot 23442) confirms exactly one decoration:

    python3 tools/ilt_oracle.py check '??0AIMoveAndTightenState@@QAE@PAVStateMachine@@PBD@Z' 0x0017F3F0
    CONFIRMED  p_false=1.96e-04  (exact)

while the address-derived `PAX`/`PBD`-only spellings, the `AsciiString`
by-value form and the parameterless form are all CONTRADICTED. The constructor
takes `(StateMachine *, const char *)` and hands the name to the base
initialiser as an AsciiString; that is the body the 54 bytes already contain,
so only the parameter declaration changes.
