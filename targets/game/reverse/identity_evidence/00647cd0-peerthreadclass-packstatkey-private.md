# PeerThreadClass::packStatKey is private

Retail was linked `/INCREMENTAL`, so an external function's 5-byte thunk slot
fixes the hash bucket of its decorated name (`window/B ~ 2.5e-4`, measured
6.2e-4; `tools/ilt_oracle.py check NAME RVA`):

  ?packStatKey@PeerThreadClass@@AAE?AV?$basic_string@...@Z @0x00647CD0  CONFIRMED p=4.57e-04
  ?packStatKey@PeerThreadClass@@QAE?AV?$basic_string@...@Z @0x00647CD0  CONTRADICTED (slot 4175:4470-4476)

The standalone TU `game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadPackStatKey.cpp`
declared the member under `public:`; it moves to `private:`. The 205-byte body
is unchanged; `./build.sh` reports `Functions: OK 4/4` across the wrapper's
three calling TUs and `Functions: OK 55/55` for PeerThread.cpp.

Three other TUs carry the same class view and call the member, so their
declaration moves with it (access never changes emitted bytes, only the name a
call relocates to): `PeerThreadLookupStatForPlayer.cpp` (row
`?lookupStatForPlayer@PeerThreadClass@@QAEHW4RoomType@@PBD1@Z` 0x00647DD0),
`PeerThreadTrackStatsForPlayer.cpp` (row
`?trackStatsForPlayer@PeerThreadClass@@QAEXW4RoomType@@PBD11@Z` 0x0064E7B0) and
`PeerThread.cpp`, whose `#ifdef USE_BROADCAST_KEYS` view declares and defines
it (`present-unmatched`; 55/55 rows still match). `symbols.csv` already pinned
the corrected spelling at its ILT thunk (0x00006190), so the body needs nothing
else.

Two ledger details follow the rename, both mechanical:

- the row's own name is rewritten in place (`ilt_repair.rewrite_ledger`), and
  its tombstone records the retired spelling;
- the cleanup funclet row `?Rva00C42038Cleanup@@YAXXZ` at 0x00C42038 carries
  `parent=<this row>` and `object-symbol=$L7699`. The parent name follows the
  rename, and the edit renumbers the funclets: the body is `$L7880` in the
  object built now (`$L` labels are `tools/eh_state_pins.py`'s to write, so
  `eh_state_pins.py --fix --source <file>` repointed it, byte-verified).
