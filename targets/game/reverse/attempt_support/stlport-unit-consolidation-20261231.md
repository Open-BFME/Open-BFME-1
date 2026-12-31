# STLport unit consolidation: what is left and why (2026-12-31)

State on master at 53ae597f2e: 18 upstream STLport 4.6 sources under
`game/Libraries/Source/STLport/src/` own about 1,260 rows of the library block
0x0082AD50..0x00850600. Flags, donor revision and per-unit evidence are in the
source headers and `targets/game/reverse/identity_evidence/*-stlport-*-unit.md`.
This note lists the bodies that did not move, by cause, for whoever continues.

## Facts from BFME 1 evidence

- Retail built the library with `_STLP_NO_EXCEPTIONS` (`ios_base::iword` writes
  "ios failure" where upstream throws). All 18 units compile with it.
- A body in the block is assigned to a unit symbol only when its bytes equal the
  compiled body outside relocations and its address is fixed by emission order
  between already verified neighbours.
- A unit row verifies only when every callee name resolves. Most remaining
  `dll_main.cpp` bodies fail on a callee, not on their own bytes: the failures
  are chains that end in the roots below.

## Roots that stop the remaining bodies

1. **Private static data (false-reject data_rows private-static).**
   `add_data_match.py` refuses a private static data member ("cannot be named
   from its TU"), so the references cannot be recorded:
   `__node_alloc<>::_S_start_free/_S_end_free/_S_heap_size/_S_free_list`
   (0x0130B1B4..), `ctype<char>::_S_upper/_S_lower`, `ios_base::_S_index`.
   Stops `_M_allocate`, `_M_deallocate`, `_S_refill`, `_S_chunk_alloc`,
   `_Node_Alloc_Lock` in dll_main (and everything that allocates through them),
   seven ctype bodies and `ios_base::xalloc`. Not worked around.
2. **Names three fragments use from inline assembly.** 0x000A30D0 is
   `char_traits<char>::length` (reproduces from dll_main.cpp) and 0x000A34E0 is
   `_String_base<char>::_M_throw_length_error` (one `ret`; 151 game objects emit
   it so, dll_main.cpp's own copy is 24 bytes). Both keep their old names
   because `BfmeConv1462.cpp`, `BfmeConv1495.cpp` and `BfmeConv1499.cpp` do
   `call stringLength` / `?m@Gen_000a34e0` in `__asm`, which cannot spell the
   real symbols. Those three are themselves `basic_string::insert/replace`
   bodies (0x00831230, 0x00831CE0, 0x00831EA0); moving them to dll_main.cpp
   removes the obstacle, but they wait on `??$insert@PBD@...` (0x00830410) and
   `??$replace@PBD@...` (0x008314E0), which wait on root 1 or 3.
3. **Helpers that do not reproduce.** `uninitialized_copy<char*,char*>` at
   0x000A3FF0 (reached through thunk 0x00038EAB, 16 call sites) differs from the
   dll_main.cpp body. `vector<void*>::_M_clear` at 0x00066D50 is a generated
   `tg_` row that `add_match.py --correct-identity` does not accept and plain
   `--replace-rva` does not verify.
4. **Existing pins that spell another name.** 0x0082DA10 and 0x0082AD50 are
   `_STLP_mutex_base::_M_acquire_lock/_M_release_lock` in the object, but pins
   name them `NodeAllocMutex::...`; `pin_consistency.py --delta` reports
   row-on-other-identity. 0x00836F50, 0x00840780 and 0x00833FF0 are the same
   kind. The pins have to be retired by their owner first.
5. **Rows deleted on purpose (2026-10-15).** 0x0082D470, 0x0082DFA0 and
   0x0082E350 are `/Od` string-search bodies; `check_csv.py` refuses them
   coming back. Part of 0x0082D000..0x0082F000 holds `/Od /Ob1` instances from
   other EA units (notes `0082d470-*`, `0082e070-*`), so not every body there
   is dll_main's.
6. **Public data under placeholder names.** `_Stl_loc_global_impl`,
   `_Stl_loc_classic_locale`, `locale::id::_S_max`, the money_get ids and
   `_Stl_loc_global_locale_lock` are recorded as `_Bfme_classic_locale`,
   `TheBfmeTarget_00C70C90`, `g_classicFacetCount012C7428`, `g_bfmeSlotNNVA`.
   Eight locale_impl bodies wait on those data rows being renamed through
   `add_data_match.py`; the old names are used by many fragments and one
   generated dump.
7. **Identical small COMDATs.** About 80 tiny bodies across the units (slot
   forwarders, `self`, `value`, `__insert_grouping`) have two or more object
   symbols with the same bytes and no neighbour that fixes the order.
   `build/stltrial/gap.py` style order assignment leaves them open.

## Also open

- Two funclets, 0x00C55C20 and 0x00C55C80 (parents: the `basic_fstream`
  destructors), fail verification against `fstream.cpp` and stay in
  `U2VirtualBaseDeletingDtors2.cpp`. Not investigated.
- `Rva008486E0Append.cpp`, `LocaleComparison.cpp` and
  `BfmeChannelPair847EF0.cpp` keep bodies whose rows moved, because rows that
  stayed are emitted by them.
- WorldBuilder names the header directory `Libraries\Include\stlport`; the
  headers are still at `inputs/vendor/stlport`.

## Carried from the donor

Source text and compiler flags: BFME2-Rebuild `vendor/stlport-4.6/src` and
`include/upstream/stlport-4.6/shims/windows.h` at d4b755ce. No address, size or
name comes from the donor ledger.
