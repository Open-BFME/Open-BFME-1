# `?bfmeBlocksFormationRefresh@AIUpdateInterface@@QAE_NXZ` at 0x00278830 — identity solved, two-byte compiler wall

Link queue #21 (census bae96e9c26): 570 B in
`game/GameEngine/Source/GameLogic/Object/Behavior/AimWeaponBehaviorUpdate.cpp`
blocked on this name; nothing in the tree defines it, and `symbols.csv` already
pins it at 0x00278830 (the pin note is in the ledger).  The body is a gen-dump
row today: `?d_00278830@@YAXXZ`, 99 B, `game/gen_asm/d_00272800.asm`.

## Boundary and identity (established, not inferred)

- Extent 99 B, `ret` at +0x62 (0x00278892), `push esi; mov esi,ecx` prologue.
- **Sibling proves the class**: the row at 0x00278720 is
  `?isIdle@AIUpdateInterface@@UBE_NXZ`, 78 B, matched, in
  `game/GameEngine/Source/GameLogic/Object/Update/AIUpdateInterfaceIsIdle.cpp`
  (notes: "AIUpdateInterface vtable slot 96").  The 0x00278830 body calls
  `[vptr+0x180]` = slot 96 = the same `isIdle`, and reads the same
  `Object` members that unit's view already declares: `+0x204 m_ai`,
  `+0x214 m_linked`.  The 96-slot vtable-filler pattern is the one
  `AimWeaponBehaviorUpdate.cpp` uses, so the class view exists twice already.
- `+0x1D8` and `+0x324` come from `AIUpdateInterfaceCtorThunk.cpp`
  (`int m_locomotorGoalType` at +0x1d8, `bool m_324` at +0x324).
- Callee: `call 0x0003251F` is the ILT of 0x000A2CF0, pinned as
  `?rva000A2CF0@Rva000A2CF0View@@QBE_NW4Rva001CCFC0KindOrdinal@@@Z`; the
  argument is `push 0x6C`, the same ordinal
  `Rva001CCFC0OwnerApplyMask.cpp` passes to the same target.  `ecx` at the call
  is the linked **Object** (`[eax+0x214]`), not the AI, so the call site is a
  method on the object view (the pin's class name), which is why the body's
  view of that class is typed as the pin's `Rva000A2CF0View` in the candidate.

## Byte map (retail, 99 B)

```
56 8bf1                     push esi; mov esi,ecx          ; cur = this
8b4608                      mov eax,[esi+8]                ; m_object
8b88 14020000               mov ecx,[eax+0x214]            ; linked
85c9 7426                   jz tail
57                          push edi
8bb9 04020000               mov edi,[ecx+0x204]            ; ai = linked->m_ai
85ff 741a                   jz out
6a6c / e8 <0x3251F>         push 6Ch; call 0x000A2CF0
84c0 750f                   jz next
8bf7                        mov esi,edi                    ; cur = ai      <- (1)
8b4e08 / 8b89 14020000      mov ecx,[esi+8]; mov ecx,[ecx+0x214]
85c9 75dc                   jnz loop
out: 5f                     pop edi
tail: 8a86 24030000 84c0    mov al,[esi+0x324]; test al,al  <- (2)
      7404 b001 5e c3       if set -> 1
8b16 8bce ff92 80010000     mov edx,[esi]; mov ecx,esi; call [edx+0x180]  <- (3)
84c0 7404 32c0 5ec3
8b86 d8010000 85c0          mov eax,[..+0x1D8]; test eax,eax             <- (4)
0f95c0 5ec3                 setne al
```

## The two measured walls (do not repeat these)

Source shape is settled; only the flag mode is left, and the two modes each get
half of the body right.  16 loop shapes (while/for/do/goto forms, in-loop
`break`s vs one short-circuit `if`, const views, `void*` casts, the pin's class
type instead of a private `OtherAI`, swapped declarations, renamed variables —
names and declaration order change nothing) were compiled in one private file
and measured:

| flags | length | deltas |
| --- | --- | --- |
| `/O1` (= `/Os`) | 97 | (1) copy deferred: `mov eax,[edi+8]…; mov esi,edi` instead of `mov esi,edi; mov ecx,[esi+8]`; (2) `cmp byte [esi+0x324],0`; (3) `mov eax,[esi]` / `call [eax+0x180]`; (4) `cmp dword [..+0x1D8],0` then `setne` after `pop esi` |
| `/O2`, `/Ox`, `/O1 /Ot` | 99 | (2),(3),(4) exactly retail's, but the allocator gives **`cur`→edi and `ai`→esi** (retail: `cur`→esi, `ai`→edi) and defers `mov cur,ai` past the reload |

So `/Os` picks the callee-saved pair retail did, `/Ot` emits retail's three
boolean-materialisation sites; no single flag mode does both, and 16 shapes did
not move either choice.  `/O2 /Os`, `/O2 /Ob1`, `/O1 /Ob1`, `/O1 /Oi`,
`/O2 /Oy-`, `/O2 /Gs-`, `/O1 /Ot /Oy` were all measured too.

## Candidate

`00278830.cpp.txt` beside this note is the `/O2` shape: 99 B, byte-identical to
retail except that every `esi`/`edi` is exchanged and `mov cur,ai` sits one
reload later.  Compile it with
`python3 -c "import sys; sys.path.insert(0,'tools'); import build as B;
B.try_compile_source(...)"` and compare against
`0x00278830..0x00278893` in retail; the remaining question is only how to make
MSVC 7.1 assign `cur` to `esi` *and* emit the `/Ot` tail.

Next levers not yet tried: a TU where this function is not the first body
(allocator state), `/arch:` or `/G` processor variants, and `#pragma optimize`
sequences per function (MSVC accepts `optimize("t", on)` on a function, which
applies the `/Ot` preference locally — worth pairing with a TU-wide `/Os` that
sets the allocator mode).

t=85min model=deepseek-v4-1-flash blocker=codegen/register-assignment-and-Os-Ot-split
census=bae96e9c26 boundary=0x00278830/99B
