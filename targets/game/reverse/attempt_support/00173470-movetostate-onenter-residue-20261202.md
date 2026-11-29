# 0x00173470 `?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ` — 322 B, three-instruction residue

Time: t=55min, model=deepseek-v4-1-flash. Body: `targets/game/reverse/attempts/0x00173470.cpp`
(shape 0.971 instruction match, 323/322 B, prior attempt was 0.55).

## What is proven

`[BFME 2 donor]` Zero Hour `AIStates.cpp:2023` `AIMoveToState::onEnter` is the source, minus
the July-2003 `RIDER8` debug hook and minus the formation-speed tail (BFME 1 predates both;
retail's only tail is `jmp ?onEnter@AIInternalMoveToState`, matched thunk at 0x00021E27).
BFME 1 offsets, all witnessed elsewhere in the AI units: `m_machine` +0x1C, `m_goalPosition`
+0x24, `m_adjustsDestinations` +0x4C, `StateMachine::m_owner` +0x10, `Object::m_template`
+0x4, `m_id` +0x74, `m_position` +0x38, `m_geometryInfo` +0xAC, `m_ai` +0x204,
`ThingTemplate::m_kindof` +0xC8 bit 0x02000000.

Every call retail makes targets an ILT thunk, so each callee is declared under its real name
and bound with `/alternatename` (`?getGoalObject@StateMachine` -> `?j_0000e570`,
`?getIgnoredObstacleID@AIUpdateInterface` -> `?j_0001a36b`, `?getFinalOverride@Overridable
@@QBEPBV1@XZ` -> `?j_000022bb`, `_bfmeRetailCritterDesyncLog` -> `?j_0003a17a`). The two
CritterDesync strings are retail `0x01096494` "CritterDesync: setAdjustDestination(TRUE) 4"
and `0x01098F70` "...(FALSE) 5"; `g_012F0239`/`TheCRCParameterCheck` guard is the
`CRCDEBUG_LOG` shape already matched in `AIAttackMeleeSquishState_computePath.cpp`.

With that, 102 of 105 instructions match; the IVF/FPU half (`fmul [0x107533c]`, `fst/fadd/
fstp [esi+0x2c]`, `fcomp`/`test ah,5`/`jp`) matches exactly.

## The three residues (all in one 0x0A-byte window plus the else tail)

1. `+0088` PRE merge. Retail hoists ONE `mov ecx,[esi+0x1c]` above the `je 0x120` and both
   successors use it; VC7.1 in this tree duplicates it instead (taken path reloads into ecx,
   else path loads edx).
2. `+00AF` template read. Retail: `mov eax,[edi+0x10]` / `add eax,4` / `mov eax,[eax]`.
   Ours: `mov ecx,[edi+0x10]` / `mov eax,[ecx+4]`. The `add reg,4` + load pair cannot be
   produced by any foldable member access — tried `*(T**)((char*)this+4)`,
   `char *p = this; p += 4;`, slot-pointer locals, `((T**)this)[1]`; all fold to `[reg+4]`.
   The pointer must be *materialised* in retail, i.e. the real source used the slot address,
   not the member value.
3. `+0120` else tail is a pure register mirror of the by-value `Coord3D` copy
   (retail ecx=source, edx=dest; ours edx/eax). It follows from (1): once the machine load is
   hoisted into ecx the copy needs no new register. Not a separate lever.

## Levers already ruled out

* `Bool` return through a helper: `(mask & final->m_kindof) != 0` emits the `shr 0x19 / and
  al,1` pair (7 B over) — 0.971 -> 0.93. Keep the `if (... & mask) return true;` shape.
* Three explicit `.x/.y/.z` stores in the else branch: 319 B, keeps residues (1) and (2).
* `StateMachine *machine = m_machine;` inside the else branch: byte-identical to the plain
  `*getMachineGoalPosition()` form, so the hoist is not source-visible there.
* Naming `isKindOf` out of line (as `AIAttackAimAtTargetState_stateReturn_Bfme.cpp` does)
  makes it a call; retail inlines it, so the inline chain is required.

Next agent: the only unexplored direction is (2) — a source that materialises
`&Object::m_template` as a value (BFME's own `Thing::getTemplate()` may not be
`return m_template;`). Land (2) and (1)/(3) should fall out of the same schedule.
