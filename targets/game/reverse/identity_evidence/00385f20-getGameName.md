# Identity swap: 0x00385F20 and 0x004CE820

Corrected: `?getGameName@GameSpyStagingRoom@@QBE?AVUnicodeString@@XZ` owns the
35-byte body at RVA **0x00385F20**, not 0x004CE820. The body at 0x004CE820 loses
that name (nothing proves which object it belongs to) and keeps the address.

## The two bodies

Both are 35-byte by-value string accessors that encode the same return-slot
protocol and call the wide-string copy constructor at 0x00888400
(`??0?$StringBase@G@@AAE@ABV0@@Z`); they differ in one displacement only.

| RVA | bytes | member offset |
|---|---|---|
| 0x00385F20 | `51 56 8b 74 24 0c 81 c1 18 04 00 00 51 8b ce ... e8 c4 24 50 00 8b c6 5e 59 c2 04 00` | `add ecx,0x418` |
| 0x004CE820 | `51 56 8b 74 24 0c 81 c1 a0 03 00 00 51 8b ce ... e8 c4 9b 3b 00 8b c6 5e 59 c2 04 00` | `add ecx,0x3a0` |

## Retail thunk table decides between them

`tools/ilt_oracle.py` reconstructs link.exe 7.10's incremental-link hash order,
so a thunk's slot fixes the bucket window its decorated name must hash into
(P_FALSE ~2e-4 measured, 6.2e-4 on 39,000 wrong names).

```
check ?getGameName@GameSpyStagingRoom@@QBE?AVUnicodeString@@XZ 0x004CE820
  CONTRADICTED  p_false=8.48e-04  (outside every window of the target's slots 55672:32659-32671)
check ?getGameName@GameSpyStagingRoom@@QAE?AVUnicodeString@@XZ 0x004CE820
  CONTRADICTED  p_false=8.48e-04  (outside every window of the target's slots 55672:32659-32671)
check ?getGameName@GameSpyStagingRoom@@QAE?AVUnicodeString@@XZ 0x00385F20
  CONTRADICTED  p_false=1.96e-04  (outside every window of the target's slots 35619:21897-21899)
check ?rva00385F20@BfmeWolGameNameView@@QAE?AVUnicodeString@@XZ 0x00385F20
  CONTRADICTED  p_false=1.96e-04
check ?copyStringAt418@Rva00385F20Host@@QAE?AV?$StringBase@G@@XZ 0x00385F20
  CONTRADICTED  p_false=1.96e-04
check ?getGameName@GameSpyStagingRoom@@QBE?AVUnicodeString@@XZ 0x00385F20
  CONFIRMED  p_false=1.96e-04  (exact)
```

`tools/ilt_oracle.py repair` prints the same repair independently (method
`T1-access`, expected false fits 9.78e-04, evidence `slot [35619]`), and
`tools/ilt_repair.py plan` would apply it if the row still carried the
`@@QAE?AVUnicodeString@@XZ` spelling.

## Who calls 0x00385F20

ILT slot RVA 0x0002C7B4 holds `e9 67 97 35 00` = `jmp 0x00385F20`, and eight
lobby TUs call that slot from matched bodies (example: `e8 f8 52 b5 ff` at RVA
0x004D74B7 inside the matched `?PopupJoinGameInit@@YAXPAVWindowLayout@@PAX@Z` at
0x004D7300). Each declares the callee `UnicodeString getGameName()` in a local
`class GameSpyStagingRoom`; `LobbyUtilsInsertGame.cpp` also gives that class
`Int getID() const { ... this+0x41C ... }` and `Bool getHasPassword() const`
at +0x428, so the four-byte wide-string member sits at +0x418 -- the offset this
body reads. The callers need the const spelling (slot 35619 is the const
mangling's bucket), which `tools/ilt_repair.py apply --kind tu-access` performs
by toggling `const` in each declaring TU and byte-verifying them.

## The retired 0x004CE820 name, and what that body really is

`?getGameName@GameSpyStagingRoom@@QBE?AVUnicodeString@@XZ` was rowed at
0x004CE820 by `GameSpyStagingRoom_getGameName_Thunk.cpp`, an Open-BFME5
reconstruction, on the strength of the body's shape alone. The shape is real;
the identity is not -- the thunk table contradicts the name there and its
callers never reach that body.

The same table names the body instead. Slot RVA 0x00041FC9 is
`e9 67 a8 04 00` = `jmp 0x004CE820`, and the ledger's name for that slot is
`?getName@LANGameInfo@@QAE?AVUnicodeString@@XZ`; LANGameInfo's other out-of-line
bodies sit in the same run (`?getPlayerName@LANGameInfo@@QAE?AVUnicodeString@@H@Z`
at 0x004C8800), and the body copies a wide string out of this+0x3a0, exactly the
member a game-info name getter reads. So 0x004CE820 is LANGameInfo's name
getter, and `game/GameEngine/Source/GameNetwork/LANGameInfoGetName.cpp` now
defines it under that name -- the one `LANAPIRequestGameLeave.cpp` calls
(`game->getName()`, 341 bytes matched) and the one its pin already owned.

Caveat, recorded honestly: the slot's *name* is inherited (Open-BFME5 read it
off a call displacement) and `tools/ilt_oracle.py check` contradicts every
mangling tried at 0x004CE820, this one included, because it can only judge a
body through a slot window and this slot's window is context 32659-32671. What
is proven byte-wise is the slot -> body edge (0x00041FC9 -> 0x004CE820); the
repair uses the name the ledger already carried there rather than inventing a
second identity for the same body, which is what the getGameName row was.

## The +0x418 slot's own pin

`targets/game/reverse/symbols.csv` also pinned the slot itself
(`?getGameName@GameSpyStagingRoom@@QAE?AVUnicodeString@@XZ,0x0002C7B4`), the
non-const spelling. `e9 67 97 35 00` at 0x0002C7B4 is `jmp 0x00385F20`, and the
oracle confirms the *const* mangling on that slot exactly (slot 35619). The
non-const spelling was an over-claim on the same slot, nothing in the tree
references it (the only object that did, a NonConst twin TU, was retired), and
an over-claim is what a duplicate identity is here: two names, one body, one
slot. The pin is now the const spelling, so the slot and the body agree.

## Refutation

A retail site that reads a LANGameInfo wide string at +0x3a0 *not* through
0x004CE820, a thunk other than 0x00041FC9 targeting 0x004CE820, or any object
that needs the non-const getGameName spelling, would refute this.
