# StateMachine goal accessors at 000A1D80 and 000A14B0

All addresses are RVAs unless labelled VA. Retail image:
`inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe`, SHA256
`1fbdc0ced8f283732c094c4f0804ce8dc1e3e3675b720bcab066c94fed964e75`.

Two matched rows carried placeholder names for StateMachine's goal accessors:

| RVA | size | old row | corrected identity |
|---|---|---|---|
| 0x000A1D80 | 38 | `?bfmeGo1024F@BfmeF1024@@QAEDXZ` (BfmeConv1024.cpp) | `?isGoalObjectDestroyed@StateMachine@@QBE_NXZ` |
| 0x000A14B0 | 16 | `?dup_000a14b0@@YAXXZ` (gen-alias of the non-const getGoalObject's object symbol) | `?getGoalObject@StateMachine@@QBEPBVObject@@XZ` |

Both bodies move to `game/GameEngine/Source/Common/StateMachine_getGoalObject.cpp`,
beside the matched non-const `?getGoalObject@StateMachine@@QAEPAVObject@@XZ`
(0x000A1490) and `?halt@StateMachine@@UAEXXZ` (0x000A00A0), whose TU-local
StateMachine view already proves the goal id at +0x20.

## Native bodies

0x000A1D80, 38 bytes, then CC padding:
`8b412085c0750332c0c38b0d98082f0150e8bdd4f7ff85c07503b001c38a80440300002401c3`

- `mov eax,[ecx+20h]; test eax,eax; jne` / `xor al,al; ret`: no goal id, false.
- `mov ecx,[VA012F0898]` (TheGameLogic), `push eax`, `call` ILT 0x0001F253
  (GameLogic::findObjectByID, the same callee 0x000A1490 calls).
- `test eax,eax; jne` / `mov al,1; ret`: goal not found, true.
- `mov al,[eax+344h]; and al,1; ret`: bit 0 of the found object's byte at +0x344.

0x000A14B0, 16 bytes, then CC padding:
`8b41208b0d98082f0150e894ddf7ffc3`, the same instruction stream as 0x000A1490
(`8b41208b0d98082f0150e8b4ddf7ffc3`, differing only in the REL32). Retail was
linked without identical-code folding, so these are two functions.

## Identity

Retail ILT pins (targets/game/reverse/symbols.csv) and the ILT oracle:

- ILT 0x0000432C (`e9` to VA004A1D80) is pinned
  `?isGoalObjectDestroyed@StateMachine@@QBE_NXZ`.
  `python3 tools/ilt_oracle.py check ?isGoalObjectDestroyed@StateMachine@@QBE_NXZ 0x000A1D80`
  prints `CONFIRMED p_false=8.48e-04 (exact)`; the old placeholder
  `?bfmeGo1024F@BfmeF1024@@QAEDXZ` prints `CONTRADICTED` (outside every window
  of the target's slots 2619:2730-2742).
- ILT 0x000479BA (`e9` to VA004A14B0) is pinned
  `?getGoalObject@StateMachine@@QBEPBVObject@@XZ`;
  `ilt_oracle.py check` at 0x000A14B0 prints `CONFIRMED p_false=5.87e-04 (exact)`.
- `python3 tools/pin_consistency.py --symbol` reports both pins `consistent`
  (0x432C -> 0x000A1D80 extent 38, 0x479BA -> 0x000A14B0 extent 16).

Matched callers (`python3 tools/callers_of.py`), all EA-named states whose Zero
Hour bodies call `getMachine()->isGoalObjectDestroyed()`:
AIAttackApproachTargetState::onEnter (0x00174E10) and ::updateInternal
(0x001827C0), AIAttackMeleeHordeWaitState::onEnter/update (0x001758F0,
0x00175A80), AIAttackMeleeHordeWaitPathState::onEnter/update (0x00175C00,
0x00175C80), AIAttackPursueTargetState::onEnter/updateInternal (0x00176070,
0x00176250), AIAttackMeleeApproachState::onEnter (0x00176F70),
AIAttackMeleeEngageState::onEnter (0x00178140),
AIAttackMeleeHordeApproachTargetState::onEnter/update (0x001834E0,
0x001836A0), plus the opaque 0x00176580, 0x00177320 and 0x001775A0
(Rva001775A0.cpp, respelled from the placeholder in this change). Ten of the
named states' matched sources already spell
`?isGoalObjectDestroyed@StateMachine@@QBE_NXZ`; the HordeWaitPath and
HordeApproachTarget onEnter units call the ILT symbol `?j_0000432c@@YAXXZ`
directly, so the rename does not touch them.

0x000A14B0's callers are ExitConditions::shouldExit (0x0015BF80) and
GuardRetaliateExitConditions::shouldExit (0x0015EAB0), both `UBE` methods taking
a `const StateMachine *`; Zero Hour's ExitConditions::shouldExit calls
`machine->getGoalObject()` on that const pointer, i.e. the const overload. Zero
Hour's GeneralsMD Common/StateMachine.cpp defines the two getGoalObject
overloads adjacently, as retail places 0x000A1490 and 0x000A14B0, and
`targets/game/reverse/ea_evidence.csv` attributes 0x000A14B0 to
GameEngine/Source/Common/StateMachine.cpp.

## BFME difference from Zero Hour

Zero Hour's isGoalObjectDestroyed returns false for goal id 0 and otherwise
`getGoalObject() == NULL`. BFME keeps both tests and adds the third: a goal that
is still found reports bit 0 of Object +0x344. That byte is Object's
`m_privateStatus` in the BFME layout shim
(inputs/reference/shims/bfmeobjectlayout/GameLogic/Object.h) and in the matched
TU-local views (e.g. ObjectDefectionHelper.cpp, AIGroupStatePredicates.cpp);
bit 0 is Zero Hour's `EFFECTIVELY_DEAD`. The C++ reads the byte directly rather
than through an inline Object helper, so the unit emits no extra COMDAT.

BFME 2 corroborates the identity and the third test. Open-BFME-2 e2e999599,
`reverse/functions.csv`, rows `?isGoalObjectDestroyed@StateMachine@@QBE_NXZ`
at its 0x004D7ADD (30 bytes), "identity corrected from
?rva004D7ADD@TurretStateMachine@@QAE_NXZ": goal id at +0x20, null goal true,
else bit 0 of BFME 2's Object +0x438 (effectively dead). Its source,
`Code/GameEngine/Source/Common/StateMachine.cpp`, ends the body with
`return goal->isEffectivelyDead();`. BFME 2 calls getGoalObject out of line;
BFME 1 inlines it, and its addresses, sizes and Object offset are BFME 1's own.

The Zero Hour bodies in StateMachine.cpp were the only definitions of the two
real names, so the link kept them; they are removed there. Source shape: the
final test is written `(status & 1) ? true : false`; `(status & 1) != 0`
compiles to `movzx eax,...; and eax,1` (40 bytes) instead of retail's
`mov al,...; and al,1` (`tools/probe.py`, both overloads EXACT afterwards).
