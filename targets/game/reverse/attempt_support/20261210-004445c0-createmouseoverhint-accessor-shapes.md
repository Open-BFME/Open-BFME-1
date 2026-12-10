# 0x004445C0 InGameUI::createMouseoverHint: Zero Hour accessor shapes (2026-12-10)

Model claude-opus-5-5, wave 54 lane lifts-grands, about 12 minutes of probes.
Banked source: `targets/game/reverse/attempts/0x004445c0.cpp` (standalone TU, same
`// cl:` flags as the 2026-09-28 bank). The measurements below come from
`tools/probe.py --shape <bank> ?createMouseoverHint@InGameUI@@UAEXPBVGameMessage@@@Z 0x004445C0 --size 2194`.

## Result

| bank | size (retail 2194) | non-reloc bytes | shape | structural diffs |
|---|---|---|---|---|
| 2026-09-28 (gpt-6-astra) | 2192 | 1516 | 0.946 | 17 |
| this one | 2194 | 181 | 0.998 | 2 |

`re_log.py` measured the new bank at a positional score of 0.9175 and wrote that
figure into the bank header. The 0.998 above is the probe's shape score.

## Lever (measured, cumulative)

Where Zero Hour's InGameUI.cpp calls an inline accessor, the old bank read the
field straight through a view (`view->field`). Spelling the same read as an
inline accessor on the view changes MSVC 7.1's output even though the load is
the same:

1. `draw->getObject()` in `obj = draw ? ... : NULL`: the ternary is no longer
   jump-threaded (retail `xor ebp,ebp` / `cmp ebp,ebx`), and the underWindow
   return block moves back to retail +0x113. 0.946/17 -> 0.972/16.
2. `msg->getType()`: retail's `mov eax,[esi+0x10]; cmp eax,0x94`. -> 0.975/15.
3. `getContain()`, `getPosition()`, `getLocalPlayer()`, `getDefaultTeam()`,
   `getPlayerIndex()`, `getBoxesStored()` and `getPlayerColor()`: the
   this/draw/label frame slots (retail 0x1C/0x20/0x28) and the zero register's
   lifetime (retail EDI stops holding 0 before the tactical-view call) both
   match. -> 0.997/3.
4. The disguised branch keeps the direct `->color` read. With
   `getPlayerColor()` there, MSVC cross-jumps it into the garrison branch's load
   (2195 B, 427 diffs). With the direct read: 2194 B, 181 diffs.
5. Neither of the old bank's `volatile` forced reads (player, warehouseModule)
   is needed now. Removing each one leaves the output unchanged, so both are
   gone.

## Ruled out this session (no change from 181 / 0.998 unless stated)

- `this` used directly (macro) instead of the `self` local.
- The ControlBar record passed as a temporary by const reference.
- Inline accessors for the record arguments (`field74`, `field13A8`).
- A direct `->local` read for the garrison branch's local player: worse, 2195 B
  and 433 diffs.

## Residue (register choice only, frame and EH states already match)

- Garrison branch +0x56D..+0x593. Retail: `mov eax,[esi]; call [eax+8]`, then
  `mov ecx,[ThePlayers]; mov eax,[ecx+0xc]`. Ours: EDX for the vtable and the
  one-byte-shorter `mov eax,[ThePlayers]`, so everything up to the record block
  sits one byte early.
- Record block +0x63F..+0x667. Retail loads self into ECX, `field74` into EAX
  first, then `[ecx+0x13a8]`, and loads TheControlBar into ECX before
  `lea edx,record; push edx`. Ours: self into EAX, `field13A8` first, and
  `lea ecx,record; push ecx` before the TheControlBar load.
- GlobalData+0xA88 test (retail EAX/ECX, ours EDX/EAX) and `&rgb` for
  setCursorTooltip (retail ECX, ours EAX).

## Next step measured after banking: shape 1.000

Retail loads `field74` before `field13A8`. MSVC evaluates arguments right to
left, so this fits a constructor that takes `field74` last. Two edits to the
bank:

```
-	BfmeHintRecord010F5738( Int a, Int b ) : m_field4( a ), m_field8( b ) {}
+	BfmeHintRecord010F5738( Int b, Int a ) : m_field4( a ), m_field8( b ) {}
-	BfmeHintRecord010F5738 record( reinterpret_cast<BfmeHintObject *>( obj )->field74, self->field13A8 );
+	BfmeHintRecord010F5738 record( self->field13A8, reinterpret_cast<BfmeHintObject *>( obj )->field74 );
```

probe: 2193 B, 577 non-reloc bytes, `shape 1.000 identical once registers and
constants are normalised`. A normalized instruction diff against retail leaves
only the garrison branch:

- +0x56D/+0x571: retail `mov eax,[esi]; call [eax+8]`, ours `mov edx,[esi]; call [edx+8]`;
- +0x578: retail `mov ecx,[ThePlayers]; mov eax,[ecx+0xc]`, ours
  `mov eax,[ThePlayers]; mov eax,[eax+0xc]`.

Ours is one byte shorter there, so everything after it is shifted. That is why
the positional count rises from 181 to 577. The record block, the GlobalData
test and `&rgb` all match retail with this change. It is not in the bank
because re_log scores banks by position. The argument order is an inference
from retail's load order: the record class is still opaque.

Also tried and worse: default-constructing the record and assigning both
fields (2184 B, 966 diffs, shape 0.981).

## Landing notes

- The bank compiles against Zero Hour headers. A landing needs its own unit
  with BFME views, like `game/GameEngine/Source/GameClient/InGameUIPostDraw.cpp`
  for postDraw (aeb244e34). The row still points at the naked lift
  `InGameUICreateMouseoverHintThunk.cpp`.
- The view bindings that are not landed yet: BfmeHintMouseTooltipView
  setCursorTooltip, BfmePlayerDisplayNameView getPlayerDisplayName and the
  0x004C15D0 ControlBar record helper (see the earlier verdicts).
