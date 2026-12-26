# 0x0017F4F0 is AIFearState::AIFearState (2026-12-26)

The row carried the address name `??0Rva0017F4F0State@@QAE@PAX@Z`. BFME 1 evidence
for the real identity:

- The body passes the literal "AIFearState" (0x0109A4B0) to the
  AIInternalMoveToState constructor (ILT 0x00032182 -> 0x0014F280).
- It installs vftable 0x0109A458, recorded as `??_7AIFearState@@6B@`. Slots 4 and 6
  are the matched `AIFearState::onEnter` (0x00189800) and `update` (0x00173FB0);
  slot 0 reaches the deleting destructor at 0x00185310, which calls the matched
  `??1AIFearState@@UAE@XZ` (0x00185340).
- `tools/ilt_oracle.py check`: CONFIRMED (exact, p_false 1.24e-03) for
  `??0AIFearState@@QAE@PAVStateMachine@@@Z`; CONTRADICTED for the old name and for
  the `PAX` parameter spelling.

AIStateMachineConstructor.cpp (0x00185A20) already declares the class and emits this
constructor from the same source, so the row points there.

The deleting destructor at 0x00185310 (slot 0 through ILT 0x00028DD5) is also
AIFearState's: it calls ILT 0x00019BE6, which jumps to the matched
`??1AIFearState@@UAE@XZ` (0x00185340), and `ilt_oracle.py check` CONFIRMS (exact,
p_false 9.13e-04) `??_GAIFearState@@UAEPAXI@Z`. `add_match.py` refuses that row, because
the note of `?j_00019be6@@YAXXZ` says `target=thunk_FUN_00572430` rather than
0x00185340. Until it lands, `dir32_record.py retire` cannot remove the second recorded
name of the table, `??_7Rva0017F4F0State@@6B@`, which no source spells any more.
