# 0x0068BAC0 LANAPI::handleRequestGameLeave: donor pass (2026-12-10)

Follows `0068bac0-handlerequestgameleave-20261104.md`; read that first.

Donor: `inputs/reference/bfme2-rebuild` @ 2d1a75fbbfef,
`src/Code/GameEngine/Source/GameNetwork/LANAPIhandlers.cpp:366`
(`?handleRequestGameLeave@LANAPI@@IAEXPAULANMessage@@PBUBfmeNetAddress@@_N@Z`,
BFME 2 0x00582498, 740 B, printed body). First time this body was read
against the BFME 1 bank.

## Fact the donor exposed (checked on the BFME 1 bytes)

- Lobby branch: retail tests the Bool at +0x395 and `je` goes to +0x3C1,
  the `OnGameList(m_games)` call (vtable +0x6C). So the list callback runs
  whether or not the game is removed, as in the donor. The 11-04 bank put
  the call inside `if (removeLobbyGame)` and jumped to +0x3CC (the epilogue).
  Fixed in the new bank: 999/999 B, 623 differences (was 624).
- The else branch zeroes one `GameSlotConnectInfo` local field by field
  (dword + word at [esp+0x10]/[esp+0x14]) before each `setState`, twice, as
  the donor writes `info.m_ip = 0; info.m_port = 0;`. With a POD struct and
  explicit stores the bytes are the same as the bank's ctor/default-argument
  form.

## Unchanged residue

1. Entry zero register (`xor ebp,ebp` at +0x20; `cmp reg,ebp` for the three
   null tests and the host-left stores) where retail uses `test` and
   materialises zero in EBX only in the host-left block (+0x89).
2. Lobby loop rotation (retail `jmp +0x2F0`, reload of EBX from [esp+0x18]).

Inert this session: donor-style declarations at function scope
(`LANPlayer *lanPlayer; LANGameInfo *game;`), POD info with explicit
zeroing, `requestSerializedGameInfo` taking a pointer (`const IPAddr *` or
`const_cast<IPAddr *>(&sender)`), an inline `IPAddr::isEqual(const IPAddr *)`
compare, `/Ob1`, `/Ob2`, dropping `__forceinline` with `/Ob2` (880 B).

## Leads

- `rotation_sweep.py`: copying the `senderIP` argument of
  `requestSerializedGameInfo` removes the entry zero register (623 -> 304
  differences, but 1015 B: the copy adds an 8-byte temporary). The
  allocator decision is tied to how the sender pointer is used after the
  loop, not to the null tests themselves.
- With `/GX` in place of `/EHsc` (base flags carry `-EHsc-`), the body
  matches through +0x68 with no entry zero, but EH states 5/-1 appear
  around the lobby `getName()` temporary: 1018 B, 245 differences. The
  sibling TU `game/GameEngine/Source/GameNetwork/LANAPIhandlers.cpp` uses
  `/EHsc`. Declaring `wcslen` `throw()` under `/GX` removes those EH states
  and brings the entry zero back (623): retail has neither, so the two are
  coupled in our model and something else in the original breaks the
  coupling. `/EHs` behaves as `/GX` (1018 B / 245).
