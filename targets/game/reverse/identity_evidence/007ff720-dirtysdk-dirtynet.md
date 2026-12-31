# DirtySDK dirtynet.c identities (0x007FF720..0x007FFF8A)

Names come from EA's DirtySDK source, public as DirtySDKEAWebKit 7.5.3 in
achellies/DuiBrowser at `03db25634fe8696ee060e1c01bff8fa0911fcba8`
(`local/core/source/dirtysock/dirtynet.c`). 7.5.3 is the donor release; BFME 1's
release is older and not established. Target: retail 1.03 unpacked
`lotrbfme.exe`.

The donor file was compiled privately with `/Od /GZ /GS /MD /DNDEBUG` and each
body searched in retail `.text` with relocation fields masked.

| Donor order | Function | RVA | Bytes | Basis |
| ---: | --- | --- | ---: | --- |
| 1 | `SockaddrCompare` | `0x007FF720` | 108 | donor bytes, one placement |
| 2 | `SockaddrInSetAddrText` | `0x007FF790` | 205 | role and position; donor 195 B, 0.86 similar |
| 3 | `SockaddrInGetAddrText` | `0x007FF860` | 303 | donor bytes, one placement |
| 4 | `SocketHtons` | `0x007FF990` | 91 | role and position |
| 5 | `SocketHtonl` | `0x007FF9F0` | 107 | role and position |
| 6 | `SocketNtohs` | `0x007FFA60` | 98 | role and position |
| 7 | `SocketNtohl` | `0x007FFAD0` | 124 | role and position |
| 8 | `SocketInAddrGetText` | `0x007FFB50` | 186 | donor bytes, one placement |
| 10 | `SocketInTextGetAddr` | `0x007FFC10` | 158 | role and position; donor 175 B, 0.82 similar |
| 11 | `SockaddrInParse` | `0x007FFCB0` | 282 | donor bytes, one placement |
| 12 | `SockaddrInParse2` | `0x007FFDD0` | 442 | donor bytes, one placement |

"Role and position" means: the eleven retail bodies are contiguous, the five
byte-identical ones fix the file and its order, and each body between them
does what the donor function in the same slot does:

- `0x007FF790` parses a dotted quad into bytes 4..7 of a sockaddr and returns
  -1 after zeroing them on a bad separator (retail also rejects trailing text
  after the fourth field, which 7.5.3 does not).
- `0x007FF990`/`0x007FF9F0` copy the argument into a byte array and return it
  most-significant-first (host to network, 16 and 32 bit); `0x007FFA60`/
  `0x007FFAD0` store the argument most-significant-first into a byte array and
  return the array (network to host). Retail uses a direct store where 7.5.3
  calls `memcpy`.
- `0x007FFC10` calls `0x007FF790` on a stack sockaddr and returns its address
  field, as the donor's `SocketInTextGetAddr` calls `SockaddrInSetAddrText`.
- `SocketInAddrGetText` formats into a 20-byte static (`_addrtext[20]` in the
  donor; retail storage at VA `0x0130ACC8`, capacity argument 20).

The donor's ninth function, `SocketInAddrGetText2`, has no body in this range.

`SocketNtohl` was previously a C++ row (`?Rva007FFAD0@@YAII@Z`, compiled
`/Od /RTC1`) in `GameNetwork/Rva007FFAD0ByteSwap.cpp`. It is one of this C
file's functions by position; `/GZ` and `/RTC1` are the same checks, and the
body verifies as C here.

Not established: the file name and directory in EA's tree for this release
(WorldBuilder and retail carry no DirtySock source path), and the original
text of the six bodies that differ from 7.5.3.
