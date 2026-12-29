# Window callbacks moved to the unit of their private variables

The bodies below read variables that are private (`static`) to another unit, so
the link could not resolve them. Each moved into the unit that defines them,
with its symbol, address and size unchanged, and still matches retail.

| function | RVA | size | unit now |
|---|---|---|---|
| UpdateRemoteIPList | 0x004D2D80 | 1291 | NetworkDirectConnect.cpp |
| HostDirectConnectGame | 0x004D33D0 | 512 | NetworkDirectConnect.cpp |
| JoinDirectConnectGame | 0x004D3650 | 636 | NetworkDirectConnect.cpp |
| NetworkDirectConnectSystem | 0x004D3970 | 542 | NetworkDirectConnect.cpp |
| WOLBuddyOverlayInit | 0x004EC6E0 | 1263 | WOLBuddyOverlay.cpp |
| refreshIgnoreList | 0x004EF6D0 | 539 | WOLBuddyOverlay.cpp |
| reallyLoadReplay | 0x004E08D0 | 323 | ReplayMenuInit.cpp |
| ReplayMenuSystem | 0x004E0A70 | 1248 | ReplayMenuInit.cpp |
| KeyboardOptionsMenuSystem | 0x004C9C60 | 991 | KeyboardOptionsMenu.cpp |
| WOLLobbyMenuShutdown | 0x004FAF70 | 299 | WOLLobbyMenuUpdate.cpp |

## False pairs in name_regression.py

The check compares the whole text of the old unit with the whole text of the
new one. Two pairs it reports are not renames:

- `ASCIISTRING_H` -> `BFME_ASCIISTRING_CSTR_CTOR_NOINLINE`. The first was the
  old unit's include guard override, which is not needed in the new unit. The
  second is a switch read by AsciiString.h, which NetworkDirectConnect.cpp
  already defined before the move.
- `UnicodeString` -> `BfmeVirtualHideLayout`. The first was an inline definition
  in the old unit; WOLBuddyOverlay.cpp takes `UnicodeString` from its headers.
  The second is a class both units already declared before the move.
