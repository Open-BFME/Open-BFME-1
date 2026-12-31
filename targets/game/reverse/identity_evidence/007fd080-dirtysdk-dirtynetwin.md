# DirtySDK dirtynetwin.c / dirtylibwin.c identities (0x007FD080..0x007FE7FF)

Names come from EA's DirtySDK source, public as DirtySDKEAWebKit 7.5.3 in
achellies/DuiBrowser at `03db25634fe8696ee060e1c01bff8fa0911fcba8`
(`local/core/include/dirtynet.h`, `dirtylib.h`,
`local/core/source/dirtysock/pc/dirtynetwin.c`, `dirtylibwin.c`). 7.5.3 is the
donor release; BFME 1's release is older and not established. Target: retail
1.03 unpacked `lotrbfme.exe`.

The 7.5.3 `dirtynetwin.c` needs a Winsock 2 SDK this repository does not
carry, so it was not compiled; nothing below rests on donor bytes. The
identities are by retail evidence against the donor's declared API.

## File name (retail string)

`0x007FD660` references the literal `dirtynetwin: addr remap %s`. The donor's
`_MapAddress` in `dirtynetwin.c` prints the same message. That names the source
file from retail itself.

## Functions

| Function | RVA | Retail evidence |
| --- | --- | --- |
| `SocketCreate` | `0x007FD080` | takes a thread priority, calls `WSAStartup`, starts the library thread, registers the idle callback |
| `SocketDestroy` | `0x007FD270` | unregisters the idle callback, closes every socket, stops the library thread, `WSACleanup` |
| `SocketOpen` | `0x007FD2D0` | (family, type, protocol); `socket`, `ioctlsocket`, allocates the 0x50-byte socket record |
| `SocketClose` | `0x007FD3F0` | `shutdown` + `closesocket`, unlinks the record |
| `SocketShutdown` | `0x007FD4E0` | (socket, how); `shutdown` |
| `SocketBind` | `0x007FD510` | `bind`, result through `0x007FD540` |
| `_XlatError` | `0x007FD540` | maps a negative result through `WSAGetLastError` (10035/10054 to 0, 10051/10065 to -5, 10057 to -2, 10061 to -6, else -7); every wrapper returns through it, as in the donor |
| `SocketConnect` | `0x007FD5C0` | `connect`, address through `0x007FD660` |
| `_MapAddress` | `0x007FD660` | (temp, address) remap helper; prints `dirtynetwin: addr remap %s` |
| `SocketListen` | `0x007FD7A0` | (socket, backlog); `listen` |
| `SocketAccept` | `0x007FD7D0` | `accept`, allocates a new socket record |
| `SocketSendto` | `0x007FD920` | `send` / `sendto` |
| `SocketRecvfrom` | `0x007FDA50` | `recv` / `recvfrom` |
| `SocketInfo` | `0x007FDB60` | (socket, selector, ...); `getsockname`, `getpeername`, `select` |
| `SocketCallback` | `0x007FDE80` | stores (flags, timeout, ref, proc) in the socket record, the donor's argument order |
| `SocketControl` | `0x007FDEB0` | dispatches on `'xmap'` and `'xdns'`, the two selectors the donor's `SocketControl` handles at lines 654 and 659 |
| `SocketGetLocalAddr` | `0x007FDEE0` | no arguments; asks `0x007FE310` for the host address facing 192.168.1.1:79 and returns it |
| `SocketLookup` | `0x007FDFF0` | (text, timeout); numeric dotted address handled in place, otherwise `CreateThread` on `0x007FE250`; returns the request record |
| `SocketLookupDone` | `0x007FE200` | the record's first callback: returns its status word |
| `SocketLookupFree` | `0x007FE210` | the record's second callback: releases it |
| `SocketLookupThread` | `0x007FE250` | thread entry; resolves the name (`gethostbyname` import) and stores the result |
| `SocketHost` | `0x007FE310` | (host, hostlen, dest, destlen); opens a datagram socket, `connect`, `getsockname` |
| `NetPrintfCode` | `0x007FE780` | varargs; `%s` shortcut, else `vsprintf` into a 4096-byte `strText`, then `OutputDebugStringA`: the donor body minus its debug hook, with the donor's local names in the `/GZ` descriptor order |

The three lookup helpers are `static` in the donor, where one build variant
spells them `SocketLookupDone/Free/Thread` and the other `_SocketLookupDone/
_SocketLookupFree`; the unprefixed set is used because it is the one with a
thread function, which retail has.

## BFME 1 facts that differ from 7.5.3

`SocketDestroy` takes no argument; `SocketControl` takes (option, data1,
data2) without a socket; `SocketLookup` was previously recorded as a C++
function (`?Rva007FDFF0Connect@@YAPAXPBDH@Z`) and verifies as C in this unit.

## Not named

The rest of the range keeps address-derived names: the socket idle pass at
`0x007FD170`, and the library thread, critical-section and idle-list functions
from `0x007FE520` on. The public 7.5.3 headers declare none of them.
`NetTick` (`0x007FEA00`) is covered by `0080f5a0-dirtysdk-crypt.md`.
