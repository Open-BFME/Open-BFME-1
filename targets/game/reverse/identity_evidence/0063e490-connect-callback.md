# BuddyThreadClass::connectCallback at RVA 0x0063E490

`?connectCallback@BuddyThreadClass@@QAEXPAPAXPAUGPConnectResponseArg@@@Z` in
`game/GameEngine/Source/GameNetwork/GameSpy/Thread/BuddyThreadConnectCallback.cpp`, 1188 bytes, byte-exact.

## Identity (BFME 1 evidence)

- The matched `callbackWrapper` (`0x0063EA60`) calls ILT `0x000314AD` for its CONNECT case; the ILT jumps here.
- `tools/ilt_oracle.py check` confirms the decorated name exactly (p_false 7.8e-4) with `GPConnection` as `void *`,
  the spelling of the matched `errorCallback`. `class GPConnection` is contradicted.
- Members `+0x50..+0x52`, `+0x54`, `+0x58` and the strings at `+0x60`, `+0x6C`, `+0x78` agree with the matched
  `Thread_Function` and `errorCallback`.
- Body order and enum values follow Zero Hour's `BuddyThread.cpp`.

## Extent

`0x0063E490..0x0063E934`: code to the last `jmp` at `+0x47E`, one `nop`, then the eight-entry switch table that the
`jmp` at `+0x27B` reads. `int3` follows. Earlier notes calling the body vendored GameSpy code are wrong: it is game code.

## Differences from Zero Hour

- `updateBuddyStatus( BUDDY_ONLINE )` runs first on success, with the default arguments.
- On `GP_LOGIN_BAD_NICK` or `GP_LOGIN_BAD_EMAIL` it queues a new-account request carrying the registry value `\ergc`.
- After the peer disconnect it also queues a buddy `DISCONNECT` response with `GP_LOGIN_CONNECTION_FAILED`.
- It maintains `m_isConnected` and `m_isConnecting`.

The queue records are partial views: sizes come from the matched queue bodies (`BuddyRequest` 0x2B8, `BuddyResponse`
0x864, `PeerRequest` 0x194) and from the frame (`PeerResponse` 0x330). Unread members keep address-style names.

## The older spelling

The matched ILT row at `0x000314AD` spells the connection as `class GPConnection`, which the ILT order contradicts.
That row keeps its name because `callbackWrapper` still uses it. Its source now calls this body by the confirmed
name, which replaces the invented `BuddyThreadClassConnectCallbackShim::run` pin.

pin-identity-override: ?connectCallback@BuddyThreadClass@@QAEXPAPAXPAUGPConnectResponseArg@@@Z 0x0063E490 caller=0x000314AD ILT-confirmed spelling of the same method; the thunk row jumps here
