# SeedNextCommandIDFromPlayerCount: 16-bit parameter proved, rename falsely rejected

link_queue rank 34 (596 B, `?SeedNextCommandIDFromPlayerCount@@YAXG@Z`
unresolved in `ConnectionManagerAttachPlayers.cpp`).

## What was established (target evidence)

The address 0x00682CF0 holds one 20-byte body:
`mov eax,[esp+4] / add eax,0xA / imul eax,eax,0x3E8 / mov word ptr
[0x12BA084],ax / ret`. The body alone cannot decide the parameter width,
because MSVC's cdecl has the caller extend a narrow argument to 32 bits, so a
`unsigned short` parameter compiles to the same dword load.

The sole caller decides it. 0x00666610
(`?attachPlayersFromGameInfo@BFMEConnectionManager@@QAEXPAX@Z`, matched, 597 B)
does at +0x2a..+0x3d:

    mov eax,[esi] ; call [eax+0x14]      ; the player count
    xor ecx,ecx
    mov cx,ax                            ; 66 8b c8 — low-word fill
    mov [ebx+0x12028],eax
    push ecx
    call 0x431ee4                        ; ILT ?j_00031ee4

Zero-fill, low-word fill, push is MSVC's argument setup for a **16-bit**
parameter. Measured, not assumed: declaring the callee `int` in the caller TU
emitted `0f b7 c8 / 51` (movzx) at that site and shifted every later REL32
offset, so the whole 597-byte body failed comparison. With the caller's
`unsigned short` declaration the body is byte-identical (verified).

So the identity of 0x00682CF0 is `?SeedNextCommandIDFromPlayerCount@@YAXG@Z`
and the ledger's `@@YAXH@Z` (Int) is a parameter-width over-claim. The
`unsigned short` declaration in the caller is correct, and the
`/alternatename` directive it carries is only there because the callee's
declared type disagrees.

## Why it did not land

`add_match --replace-rva 0x00682CF0 --correct-identity
'?SeedNextCommandIDFromPlayerCount@@YAXH@Z'` succeeded (row verified, body
bytes unchanged), and the caller verified 1/1 with the directive deleted. The
**pre-commit hook refused the commit**:

    PRE-COMMIT FAILED: retail's thunk table contradicts a new name
      outside every window of the target's slots 40083:24251-24261

`ilt_oracle.py check` contradicts *every* decoration at this address — not just
the one proposed:

    ?SeedNextCommandIDFromPlayerCount@@YAXG@Z  CONTRADICTED p_false=7.18e-04
    ?SeedNextCommandIDFromPlayerCount@@YAXI@Z  CONTRADICTED (same window)
    ?SeedNextCommandIDFromPlayerCount@@YAXF@Z  CONTRADICTED (same window)
    ?SeedNextCommandIDFromPlayerCount@@YAXE@Z  CONTRADICTED (same window)
    ?SeedNextCommandIDFromPlayerCount@@YAXJ@Z  CONTRADICTED (same window)
    ?SeedNextCommandIDFromPlayerCount@@YAXXZ   CONTRADICTED (same window)

The oracle's slot window does not move with the name, so it is not judging the
decoration at all: it is a false reject at 0x00682CF0. The existing `@@YAXH@Z`
row predates the check and is therefore not re-judged. Per the wave brief a
refusal by a sanctioned tool stays refused, so the repair is banked instead.

## Shape of the fix for whoever can lift the refusal

1. `game/GameEngine/Source/GameNetwork/SeedNextCommandIDFromPlayerCount.cpp`:
   `void SeedNextCommandIDFromPlayerCount(Int numPlayers)` →
   `unsigned short numPlayers` (the body's bytes are unchanged; verified).
2. Repoint the row to `?SeedNextCommandIDFromPlayerCount@@YAXG@Z` at
   0x00682CF0/20 B with this note as the identity evidence.
3. `game/GameEngine/Source/GameNetwork/ConnectionManagerAttachPlayers.cpp`:
   delete the three-line `// ...nothing defines this spelling...` comment and
   the `/alternatename` pragma; keep
   `void SeedNextCommandIDFromPlayerCount(unsigned short);`. The TU then
   verifies 1/1 (measured), and rank 34's `unresolved` line is gone.

Everything else in this TU is already matched, and no other TU references
either spelling (only a prose mention in
`game/GameEngine/Source/GameLogic/Object/PartitionDataDirtyList.cpp`).
