# 0x0058E390 HelpBoxText callback: wf session 2026-12-04/05

Target `?rva0058E390@Rva00592640Owner@@QAEXPBURva0058E390Point@@0II@Z`, 1810 B.
Baseline (bank `targets/game/reverse/attempts/0x0058e390.cpp`, re-probed): 1810/1810, 14 non-reloc diffs, first +0x114.
**Best: `build/wf/0x0058e390/best_d.cpp` (same as best.cpp with the Display view named `Display`): 1810/1810, 12 diffs, first +0x1c5.**
Flags: bank cl line unchanged (`/DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Include`). `/O2 /Ob2`, `/G6`, `/Ox /Gs` inert; `/Ob0` breaks.

## What fixed the copy-forward site (+0x114/+0x11c): three things together
1. A separate `BfmeVec2EV imageSize2 = second;` local (no `first = second` reuse); the row-2 draw takes `&imageSize2`.
2. POD `BfmeVec2EV` (as landed BfmeConv2043.cpp) with mixed copy kinds: pre `imageSize1` field-wise, `imageSize2 = second` block, in-if `imageSize1 = imageSize2` field-wise (fld_fld_blk and blk_blk_fld also work; all-field-wise stays 185).
3. **The body of `Rva00589040Draw` (0x00589040, the callee receiving &largest/&imageSize1/&imageSize2) visible in the TU.** Any of `inline`, `inline __declspec(noinline)`, `__declspec(noinline)`, defined before or after the target; reached through the bank's `(DrawImage)` cast (never inlined there).
Without (3) the separate-local form is 183-185 diffs: `imageSize2` gets its own slot and `image2` packs onto `first`'s dead slot (every frame offset under it shifts 4). With Draw visible, `imageSize2` packs onto `first`'s slot at [esp+0x58] as in retail, and the in-if read comes from it. Hypothesis (matches shape_levers "Callees must share the TU..." and "visible out-of-line destructor"): an escaped local whose address reaches an opaque call is kept live, which blocks slot sharing. Draw visibility was inert on the old single-variable bank forms (14 / 26).

## Remaining 12 bytes (x87 scheduling only, two sites; slots and frame match)
```
+01bd retail: mov eax,[esi+0xc]; cmp word [eax+0x10],0; mov eax,[esp+0x1c]; fadd [esp+0x28]
      ours:   mov eax,[esi+0xc]; cmp word [eax+0x10],0; fadd [esp+0x28]; mov eax,[esp+0x1c]
+0212 retail: lea eax,[esp+0x18]; push eax; lea eax,[esp+0x18]; fstp [esp+0x30]; push eax
      ours:   lea eax,[esp+0x18]; fstp [esp+0x2c]; push eax; lea eax,[esp+0x18]; push eax
```
(`y += height` vs the hoisted text1 isEmpty load; the `h1 = (float)height` store vs drop4->getSize argument pushes.)

## Ruled out on the 12-diff base (all measured, see results.jsonl)
- y+=: `y = y + height`, `y = height + y`, `(float)height`, three placements around rowHeight/center/data.
- h1: implicit conversion, two-statement, `const`, `* 1.0f`; `rowHeight` as if/ternary-swapped (size changes); w4/h4 order (16).
- isEmpty spellings (e3/e4 inert; getLength / if forms change size); `hasText1` bool hoist and `getLength()` tests (size changes).
- Point ctor/copy-ctor body forms.
- visible noinline StringBase<unsigned short> copy ctor / releaseBuffer (text1/text2 escape): inert.
- width/height: separate declarations, swapped order (37), `ICoord2D`-style struct (176, x87 sites unchanged).
- extents placement / noinline variants: inert.
- `data` local removal: C4189 error (unused) – n/a.

## Landing notes
- COMDATs emitted besides the target: `?Rva00589040Draw@@YAXHMMPBVRva00589040Vec2@@0@Z` (EXACT vs 0x00589040, 130 B) and `?bfmeExtentsEV@BfmeHostEV@@QAEXPAVBfmeVec2EV@@00@Z` (EXACT vs 0x005890F0, 164 B). Both are `inline __declspec(noinline)` copies of bodies already landed strong in Rva00589040Draw.cpp and BfmeConv2043.cpp: a landing must make those shared (header inline noinline) or rehome, else LNK2005.
- `TheDisplay` must mangle as `?TheDisplay@@3PAVDisplay@@A`: best_d.cpp uses a private `class Display` view (same as Rva00589040Draw.cpp); reconcile with canonical game/GameEngine/Include/GameClient/Display.h before landing.
- `isEmpty` local specialization conflicts with string_base.h (out of line in StringBase.cpp) – inherited.
- ilt_oracle check: target name CONTRADICTED (p=4.6e-4), Draw ledger name CONTRADICTED (p=3.9e-4) – both address-derived names.
- No new pins/data rows needed; callees: j_00001efb->extents, j_00024f41->Draw, StringBase<G> copy ctor 0x888400, releaseBuffer 0x8881d0, floor IAT.
- Suggested home: the TU that holds 0x00589040/0x005890F0 (GameClient/GUI/Palantir), since retail evidently compiled Draw visible to this body.

## Donor
BFME 2 e2e99959950e: no HelpBoxText callback or this body (rg HelpBoxText/helpbox in Code: only unrelated W3DControlBar helpbox images). No ZH twin searched beyond that.

## Next leads
- TU context (shape_levers 2026-11-30): compile a mini copy of the +0x1b9..+0x220 block inside a matched sibling GUI draw unit that schedules `fild; ...; push; lea; fstp; push` like retail.
- Other inline helpers in the real retail TU (between 0x589040 and 0x58E390) may be the context that shifts these two ties.
