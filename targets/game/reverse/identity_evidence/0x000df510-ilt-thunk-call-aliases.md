# 0x000DF510: three Player getters are called through retail's ILT

`?unidentified_000df510@PlayerList@@QAEH_N@Z` (107 B, row 0x000DF510) was
recorded `matched` but its object had gone stale. Forcing a rebuild showed why
it had never really been compared: the two stand-in names its calls went through
— `?get@Rva000C9D00@@QAEEXZ` and `?get@Rva000C9D40@@QAEHXZ` — have no row in
`symbols.csv`, so both rel32s compiled to zero:

    target   ... e8 cc cf f3 ff ... e8 a8 39 f3 ff ...
    compiled ... e8 00 00 00 00 ... e8 00 00 00 00 ...

Retail does not call those getters directly. All three call sites are
`this`-in-ecx calls into the packed 5-byte `jmp rel32` ILT stubs, resolved with
`python3 tools/dis_retail.py`:

    0x0001C503  e9 38 d8 0a 00  jmp 0x004C9D40  ?isPlayableSide@Player@@QBE_NXZ
    0x00012EEA  e9 11 6e 0b 00  jmp 0x004C9D00  ?isPlayerDead@Player@@QBE_NXZ
    0x00020D01  e9 ea 8f 0a 00  jmp 0x004C9CF0  ?isPlayerObserver@Player@@QBE_NXZ

`isPlayerObserver` already worked because its name is pinned at the stub address
`0x00020D01`. The other two are pinned at their bodies, and no ledger row gives
the stub an identity of its own — so the body has to reach them the way the
ledger already models every other incremental-link thunk.

## Why a route= row and not a second name

`build.load_symbol_map` resolves a called name to a *candidate list*: the body,
the thunks `build_call_thunks()` discovers, and every address `symbols.csv`
pins that name at, in append order; the comparison then picks whichever
displacement reproduces retail. Adding one `route=` row per stub therefore makes
the call site encode the stub, with no new name:

    ?isPlayableSide@Player@@QBE_NXZ,0x0001C503,route=0x000C9D40
    ?isPlayerDead@Player@@QBE_NXZ,0x00012EEA,route=0x000C9D00

Inventing an address-derived name at the stub instead was refused by
`pin_consistency.py --delta` as `pin-on-other-identity`: the stub walks to a body
that already carries `?isPlayableSide@Player@@QBE_NXZ`, and a fresh name there
would be a second identity for one body. `route=` is admissible only because
`route_verdict` recomputes the jump from the image *and* requires the name to be
an identity the body already owns — both hold here. A route row asserts nothing
about where a function lives; it only says this address is an encode site.

The two Player body pins do not move: other matched callers (`Object.cpp`,
`ObjectTeamAndPlayer.cpp`) call the bodies directly, so both addresses have to
stay candidates for those rows.

Gate: `./build.sh
game/GameEngine/Source/Common/RTS/PlayerListUnidentified000DF510.cpp` ->
`Functions: OK 1/1 matched`, body guard OK, source claims OK.
`pin_consistency.py --check`: 356 route= rows re-derived from the image (354
before this change), 0 new, 0 stale.
