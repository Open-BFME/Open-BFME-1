# 0x0086B810 is piChannelUserChangedNickA, not _piUserChangedNickCallback

Fact established from BFME 1 target evidence, not donor source.

## The address has one recorded name

`targets/game/reverse/dir32_addresses.csv` records

    _piChannelUserChangedNickA,0x00C6B810

(VA; RVA 0x0086B810). `targets/game/reverse/symbols.csv` pins the same name at
the same RVA 0x0086B810 with the note "upstream peerGlobalCallbacks.c
userChangedNick callback assigned by piSetChannelCallbacks".

The DIR32 gate states the same thing operationally: a reference to 0x00C6B810
from `_piSetChannelCallbacks` (0x0086BA10, +0x35) must name
`_piChannelUserChangedNickA`, because that is the recorded name at that
address ("retail 0x00C6B810 is already recorded as _piChannelUserChangedNickA;
reference that name, not a new one").

## The body at that address is the channel-level callback

The matched 68-byte body at RVA 0x0086B810 (row source
`game/GameEngine/Source/GameNetwork/GameSpy/peer/peerUserChangedNickCallback.c`)
takes the five-argument chat-channel callback shape
`(CHAT chat, const char *channel, const char *oldNick, const char *newNick,
void *param)` and forwards to `piRoomToType`, `piPlayerChangedNick` and
`piAddPlayerChangedNickCallback`. That is GameSpy Peer's channel callback
(`userChangedNick` slot of `chatChannelCallbacks`, filled by
`piSetChannelCallbacks`), i.e. `piChannelUserChangedNickA`.

## Why the old row name is wrong

`_piUserChangedNickCallback` names the *player*-level callback, a different
GameSpy Peer function; no other source or ledger row uses that spelling, and
the consumer could not reference it without failing the DIR32 gate. The name
was therefore an unproven spelling on this address, and the dir32 record
resolves it.

## Repair

Rename the C definition in `peerUserChangedNickCallback.c` and repoint the
ledger row to `_piChannelUserChangedNickA` at the same RVA and extent. Only the
symbol name changes; the emitted bytes are unaffected (C symbol names are not
part of the body).
