# AIBackAwayState constructor at 0x001804B0

The old symbol was `??0AIBackAwayState@@QAE@PAX@Z`. The corrected
symbol is `??0AIBackAwayState@@QAE@PAVStateMachine@@@Z`. The 57-byte
function ends in RET 4 at 0x001804E6. The string at VA 0x0109AE58
names AIBackAwayState. The constructor installs VA 0x0109AE00,
whose first slot reaches the deleting destructor at 0x00185890
through ILT 0x00025E19. Slot two supplies GetSnapshotName.

## Machine parameter and inlined construction

The standalone entry is the destination of ILT 0x0001FDA7.
`tools/ilt_oracle.py check` contradicts the void pointer decoration
and confirms the StateMachine pointer decoration at 0x001804B0.
The base constructor call through ILT 0x00032182 reaches
AIInternalMoveToState at 0x0014F280, which accepts StateMachine *
and an AsciiString by value.

The matched BackAwayAndCowerStateMachine constructor at 0x00182190
inlines the initialization. The push at 0x0018220C uses the same
class string. The calls at 0x00182211 and 0x00182219 construct the
string and the base. The store at 0x00182224 installs the same
table. This caller does not directly call ILT 0x0001FDA7. The
machine passed to the child is the constructing state machine.

WorldBuilder has the AIBackAwayState string at VA 0x011682EC,
BackAwayAndCowerStateMachine at 0x01164954 and AIStates.cpp at
0x011647FC. Open-BFME-2 e2e99959 GameLogic/AI/BackAwayAndCowerStateMachine.cpp
and BFME2-Rebuild d4b755ce include/GameLogic/AIStates.h agree on
the StateMachine pointer. The rebuild's AIMoveAndTightenState
base does not carry over. The BFME 1 base call and field accesses
establish the local layout independently.

## Verification

The standalone body stores zero at +0x54, +0x50 and +0x58 before
installing its table. The inlined copy installs the table before
clearing +0x58. With ordinary members, the same source reproduces
both the 57-byte and 308-byte bodies. The old BfmeStateAX.cpp had
only this row. Its substitute string, base and table references
are unnecessary. The linker no longer requires them.

The two identical 11-byte cleanup actions at 0x00C06230 and
0x00C0623B are distinguished by the parent's unwind states.
`tools/eh_state_pins.py` verified both by state after repinning.
