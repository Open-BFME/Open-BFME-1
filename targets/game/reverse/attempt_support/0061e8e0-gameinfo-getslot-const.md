# Handoff: GameInfo::getSlot const overload at 0061E8E0 (blocked on a contradicted ILT pin)

Copies lane, wave 53, 2026-12-10, model claude-opus-5-5. Status: blocked, source ready.
Queue rows (census e646f34103): 251 `??0BfmeAptScreenMapTransfer@@QAE@PAX@Z` (losers, 138 B)
and 387 `?bfmeProvide@Rva0050FE50Host@@QAEXHPAD_N@Z` (wrong_selected, 82 B).

All addresses are RVAs unless labelled VA. Retail image:
`inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe`.

| RVA | size | old row | identity |
|---|---|---|---|
| 0x0061E8E0 | 25 | `?dup_0061e8e0@@YAXXZ` (gen-alias of GameInfo.obj's `?getConstSlot@GameInfo@@QBEPBVGameSlot@@H@Z`) | `?getSlot@GameInfo@@QBEPBVGameSlot@@H@Z` (`const GameSlot *GameInfo::getSlot(Int) const`) |

## Native bodies

GameInfo.cpp's slot getters sit back to back:

- 0x0061E8B0, 32 bytes: `?getSlot@GameInfo@@QAEPAVGameSlot@@H@Z` (matched; BFME's
  array null check and `&&` guard).
- 0x0061E8E0, 25 bytes, then CC padding:
  `8b44240485c07c0c83f8087d078b448114c2040033c0c20400`
- 0x0061E900, 25 bytes, then CC padding: the same 25 bytes,
  `?getConstSlot@GameInfo@@QBEPBVGameSlot@@H@Z` (matched).

`mov eax,[esp+4]; test eax,eax; jl; cmp eax,8; jge; mov eax,[ecx+eax*4+14h];
ret 4` / `xor eax,eax; ret 4`: the Zero Hour `getConstSlot` guard and return.
Retail was linked without identical-code folding, so 0x0061E8E0 and
0x0061E900 are two functions with one body.

## Identity

- ILT 0x000170BC is `e9 1f786000`, a jump to 0x0061E8E0 (row
  `?j_000170bc@@YAXXZ`, target FUN_00a1e8e0).
- `python3 tools/ilt_oracle.py check '?getSlot@GameInfo@@QBEPBVGameSlot@@H@Z' 0x61E8E0`:
  `CONFIRMED  p_false=6.52e-04  (exact)`.
- The same check for `?getConstSlot@GameInfo@@QBEPBVGameSlot@@H@Z` at 0x61E8E0:
  `CONTRADICTED`; at 0x61E900: `CONFIRMED  p_false=1.17e-03  (exact)`, so the
  existing getConstSlot row stays.
- The other spellings tried at 0x61E8E0 are contradicted:
  `?getSlot@GameInfo@@QBEPAVGameSlot@@H@Z` (non-const result) and
  `?getConstSlot@GameInfo@@QAEPBVGameSlot@@H@Z` (non-const `this`).
- `python3 tools/callers_of.py 0x0061E8E0`: three matched callers reach it through
  ILT 0x000170BC, 0x0050FE50 `?bfmeProvide@Rva0050FE50Host@@QAEXHPAD_N@Z`,
  0x005104C0 `??0BfmeAptScreenMapTransfer@@QAE@PAX@Z` and 0x00518150
  `?Rva00518150LanLobbyTooltip@@YAXPAVGameWindow@@PAVWinInstanceData@@I@Z`.
  All three spelled getConstSlot and byte-matched only through the pin
  described below. (Inference, not target evidence: in EA's source the
  object expression was presumably const, which is where overload resolution
  picks the const getSlot; the TU views here declare only that overload.)

So BFME 1's GameInfo declares a const overload of getSlot next to the non-const
one, with the same body as getConstSlot. Zero Hour, Open-BFME-2 (e2e999599,
`Code/GameEngine/Include/GameNetwork/GameInfo.h`) and BFME2-Rebuild (2d1a75fbb,
`include/GameNetwork/GameInfo.h`) declare only `getSlot` and `getConstSlot`:
there is no donor for this overload.

## What was built and verified

`0061e8e0-gameinfo-getslot-const.patch.txt` (beside this note; `git apply --check` passes at 9cdb507f9) holds the source half:

- `inputs/reference/shims/gameinfo/GameNetwork/GameInfo.h` declares
  `const GameSlot* getSlot( Int slotNum ) const;` after the non-const getSlot
  (header_dependents: 104 ledger sources, a scoped gate, not the full one).
- `game/GameEngine/Source/GameNetwork/GameInfo.cpp` defines it between getSlot
  and getConstSlot with getConstSlot's body.
- The three callers' TU views (AptFileTransferPopup.cpp,
  Rva0050FE50SlotColorProvide.cpp, LanLobbyGamesTooltip.cpp) declare and call
  the const getSlot; LanLobbyGamesTooltip.cpp drops its `j_000170bc`
  member-pointer cast.

The row half was `python3 tools/add_match.py '?getSlot@GameInfo@@QBEPBVGameSlot@@H@Z'
0x0061E8E0 25 game/GameEngine/Source/GameNetwork/GameInfo.cpp --replace-rva 0x0061E8E0
--correct-identity '?dup_0061e8e0@@YAXXZ' --identity-evidence <this evidence as an
identity_evidence/ file> --model ...` (it retires the object_symbol hatch at
0x0061E8E0: `Verifier-Change:` trailer).

Measured with all of it applied: ./build.sh on the four units Functions OK
49/49, DIR32 OK (45 refs); pin_consistency --check OK; the scoped 104-source
gate passed its byte checks; link_check moved AptFileTransferPopup.cpp's
`comdat`/`selected` entries for the constructor and bfmeProvide out and
Rva0050FE50SlotColorProvide.cpp from "does not link" to LINKED PREVIEW
UNKNOWN (census e646f34103).

## The blocker

The pre-commit pin delta refused the row:

    Pin delta: FAIL 1 pin(s)/row(s) name a body that already carries a different identity, or that retail's ILT contradicts
        [row-on-other-identity] ?getSlot@GameInfo@@QBEPBVGameSlot@@H@Z 0x0061E8E0
            the body already carries ?getConstSlot@GameInfo@@QBEPBVGameSlot@@H@Z

`symbols.csv` pins `?getConstSlot@GameInfo@@QBEPBVGameSlot@@H@Z` at ILT
0x000170BC ("Target 0x0050FE50 calls the incremental-link thunk for the matched
GameInfo::getConstSlot body"). The oracle CONTRADICTS that name at 0x000170BC
and CONFIRMS the const getSlot there (p_false 6.52e-04), but a row is refused
whenever any real name stands on its body. Ways forward, none taken here:

- the name lane corrects that pin (it is a name: ilt_repair.py, whose `pin`
  kind refuses it today because sources mention `getConstSlot`, the real
  0x0061E900 function; `ilt_oracle.py repair` proposes no rename for it);
- or an `Identity-Override:` with a `pin-identity-override:` line, which
  `verify_override` accepts only for a matched hand-written caller whose
  retail bytes E8/E9 straight to 0x0061E8E0. All three callers reach it
  through ILT 0x000170BC, and the ILT row `?j_000170bc@@YAXXZ` is generated
  (gen_small), so no current caller qualifies.

Once the pin is corrected, apply the patch, rerun the add_match line above,
build the four units and commit with the Verifier-Change trailer.
