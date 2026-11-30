# `??_C@` literal pins unlock the StaticNameKey family (43 rows measured)

squad20, 2026-12-02. Follow-up to `20261202-staticnamekey-family.md`, whose
"what unblocks it" section asked for a verifier change. It does not need one:
the family lands today with a `symbols.csv` literal pin, which is already
established practice (2,042 `??_C@` rows in `symbols.csv`, 1,275 in
`dir32_addresses.csv`).

## The unlock

`tools/data_rows.py` requires every `DIR32` target of a row to resolve to a
retail address through `Resolver`, i.e. through one of `functions.csv`,
`data_rows.csv`, `dir32_addresses.csv`, `symbols.csv`. A `??_C@` name literal is
in none of them, which is where the earlier note stopped.

Append the literal to `symbols.csv` at the retail address the pointer points at:

    ??_C@_08OGFKLPMO@teamHome?$AA@,0x0107C854,retail literal: 0x0107C854 holds "teamHome" + NUL, ...

and the row verifies:

    add_data_match: ?TheKey_teamHome@@3VStaticNameKey@@B ->
      game/.../TeamTemplateInfoConstructor.cpp: 8 B at 0x012A75D0 equal to
      retail, 1 relocation(s) on target (allocation extent 8)

## Why the pin is honest, not a guess

Two independent facts, both read from the target image and from the object we
compile, never from a name list:

1. **The retail address holds the literal.** Read the bytes at the pinned VA:
   they are exactly `<literal>` + NUL (`0x0107C854` = `teamHome\0`). All 43 pins
   in this batch were checked this way before pinning.
2. **Our compiler emits that exact `??_C@` spelling for that literal.** The
   mangled name (length class, hash, and the 32-character truncation above which
   MSVC cuts the tail) is read out of the COFF symbol table of the object the
   scoped build just produced — `??_C@_0CG@HIKKFIMH@...` style names cannot be
   typed by hand, they are harvested.

`dir32_addresses.csv` does not carry these literals: it records the DIR32
references retail's *code* makes, and these literals are referenced only from
the `.data` initializers of the rows themselves. That is why a pin is needed at
all and why the neighbouring `teamName`/`teamOwner` literals are already listed
there while `teamHome` is not.

## What landed

43 rows, 43 pins, one TU. `game/GameEngine/Source/Common/RTS/TeamTemplateInfoConstructor.cpp`
now spells StaticNameKey at retail's 8-byte width

    class StaticNameKey {
    public:
        NameKeyType key() const; operator NameKeyType() const { return key(); }
        NameKeyType m_key; const char *m_name;
    };
    extern const StaticNameKey TheKey_teamHome = { (NameKeyType)0, "teamHome" };

(`extern` is required: a namespace-scope const without it has internal linkage
and the object then defines no external symbol.) The TU's three bodies still
byte-match (`Functions: OK 3/3`, `Body guard: OK`).

## The remaining 23

    8  Player.cpp              teamOnCreateScript .. teamAllClearScript
    5  GameLogic.cpp           originalOwner, playerColor, playerNightColor,
                               multiplayerIsLocal (@@A, non-const), InitialCameraPosition
    5  WorldHeightMap.cpp      lightHeightAboveTerrain, waypointName, scorchType,
                               uniqueID, weather
    3  AIPlayer.cpp            objectName, objectInitialHealth, objectUnsellable
    1  SidesListWriteTeams.cpp teamLibraryMapName
    1  ParseObjectDataChunk_Thunk.cpp  waypointID

Same recipe, one TU at a time: add the 8-byte class spelling to that unit,
replace its one `extern const StaticNameKey X;` with the literal initializer,
scoped-build the TU, harvest the `??_C@` names from its object, pin them at the
literal VAs in the family note's table, then `add_data_match` each name at its
VA with `--size 8`.

Two traps measured here:

* the same mangled literal name can appear in two units (each TU emits its own
  COMDAT), so pin once and it serves every unit that spells the literal;
* `?TheKey_waypointName@@3VStaticNameKey@@B` (0x012A77A8) shares its VA with
  `?g_theWaypointNameDict@@3VDict@@A` — one spelling is wrong, resolve from a
  matched caller before touching that one. `?TheKey_multiplayerIsLocal@@3VStaticNameKey@@A`
  is the non-const (`@@A`) spelling and needs `StaticNameKey` declared without
  `const` in GameLogic.cpp.

Do not generalize this to a bulk `symbols.csv` edit; pin only literals whose
retail bytes you have read.

blocker=none; landed; t=50; model=deepseek-v4-1-flash
