# ??1RefHandle008958D0@@QAE@XZ: a COMDAT loser the source cannot fix alone

Queue row #24 (census bae96e9c26), 552 B in 2 files, t=25min,
model=deepseek-v4-1-flash, lane=link-queue. Status: blocked, not partial.

Census blocker: `losers` for
`game/GameEngine/Source/Common/Rva00893030ManagerFind.cpp` and
`game/Libraries/Source/Apt/Rva00895A00CreateHandle.cpp` -- both emit a
`??1RefHandle008958D0@@QAE@XZ` COMDAT copy that is not retail's body.

## Measured facts

* Retail body 0x00784A70, 35 B (`tools/dis_retail.py 0x00784A70`):
  `push esi / mov esi,ecx / mov eax,[esi] / test / je` then
  `push eax; call ?decrement@Rva00894D90Accessor@@SAIPAI@Z (RVA 0x894D90)`,
  `test eax` and `call ?bfmeDropA@@YAXPAX@Z (RVA 0x895320)`. Both callees are
  **opaque** (declared, not defined, in the TU).
* Our Apt TU's emitted copy is **0x20 = 32 B** (`objdump -h` on
  `build/match/game_^libraries_^source_^apt_^rva00895^a00^create^handle.obj`,
  section 24 `.text`, COMDAT `??1RefHandle008958D0@@QAE@XZ 70`): it inlines
  `BfmeDropObjectA::decreaseCount()` as load/dec/store/cmp and then calls
  `??1BfmeDropObjectA` + `TheBfmeFree`.
* Both parents need that inlined form: retail 0x00895A00 +0x00DD is
  `mov ecx,[esi]; dec ecx; mov eax,ecx; mov [esi],ecx; cmp eax,ebx; jne` --
  the inlined `decreaseCount()` -- and 0x00895950 +0x0077 is a bare
  `dec dword [esi]; jne`. Both parent rows are matched (115 / 163 / 274 B).
* Retail's funclets 0x00C570B8 / 0x00C570E8 call the dtor through ILT
  0x000463AD, which lands on the 0x00784A70 body, so retail's link kept the
  **opaque** copy while its callers kept the **inlined** drop. COMDAT
  resolution makes every funclet reference bind to that one kept copy.

## Why it cannot be closed from these two TUs

Within one MSVC TU the drop sites' inlined expansion and the emitted COMDAT
copy come from the *same* dtor body. Opaque callees give the 35 B copy but
un-inline the parents' scope-exit drops (they become `call ??1RefHandle...`,
which breaks three matched parents); visible callees give the 32 B copy.
Retail's two shapes therefore came from two different class views in different
TUs, and only link order decides which copy survives. `functions.csv` row order
must not be touched for COMDAT selection (AGENTS.md), so making
`Rva00784A70Cleanup.cpp`'s copy first is not available.

Ruled out, each measured or by construction: dtor body -> opaque-helper form
(COMDAT right, parents break); dtor -> declared-only (no copy, parents' drops
become calls, funclet relocations unchanged but three parents fail);
`/alternatename` (an alias does not change which COMDAT a funclet binds to);
renaming the placeholder class in these TUs (emits a second dtor body retail
does not have).

## Next action

Close it at the *link-order* level or by ledger work, not by editing these
TUs: either accept and baseline the two loser rows with the reason recorded
(the kept copy is decision-only, retail's bytes are already reconstructed in
`Rva00784A70Cleanup.cpp`), or find a co-located owner that emits the retail
copy before both Apt TUs in link order without reordering rows. The parents'
inlined drops and the funclets are correct as they stand; nothing in
`game/` was left changed by this attempt.
