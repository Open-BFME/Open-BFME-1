# DirtySock functions named by their own retail log lines

EA's DirtySock prefixes a debug message with the name of the function that
prints it (`CommUDPConnect: bind to %d failed with %d`, `ProtoMangleCreate:
buffer=%d bytes`), and that is how the already-landed `_CommSRPResolve`,
`_CommUDPConnect`, `_ProtoMangleCreate` and their neighbours were named. The
rows below take the same evidence. Target: retail 1.03 unpacked `lotrbfme.exe`.
Each literal is pushed by the listed body and by no other.

| Function | RVA | Bytes | Literal the body references |
| --- | --- | ---: | --- |
| `_CommSRPSendImmediate` | `0x00815680` | 173 | `_CommSRPSendImmediate: SocketSendto returned %d` |
| `_CommSRPProcessRecvQueue` | `0x00815DA0` | 500 | `_CommSRPProcessRecvQueue: Error %d - closing connection` |
| `_CommSRPProcessSetup` | `0x00816020` | 317 | `_CommSRPProcessSetup: Unrecognized control packet type %d` |
| `_CommSRPProcessData` | `0x00816280` | 526 | `_CommSRPProcessData: Reliable packet discarded due to input buffer overrun` |
| `NetConnMAC` | `0x007EB520` | 298 | `NetConnMAC: The NCBRESET return code is: 0x%x`, `NetConnMAC: Could not find any valid network addapters!` |
| `_ProtoPingCallback` (identity only, row not renamed: see re_attempts.log) | `0x00807CF0` | 496 | `_ProtoPingCallback: Unhandled ICMP type %d`; installed as the socket callback by `0x00807BA0` |

Call relations agree with the names: `0x00815DA0` (receive queue) calls
`0x00816020` (setup packets) and `0x00816280` (data packets); `_CommSRPSend`
calls `0x00815680`.

Two further bodies, `0x00807EE0` and `0x00807FB0`, also print
`_ProtoPingCallback:` lines (`ICMP_TIMEEXCEEDED`, `ICMP_ECHOREPLY`). They are
helpers called from `0x00807CF0`, which is the one that dispatches on the ICMP
type and is the installed callback; they keep address-derived names.

The leading underscore is EA's convention for a file-private function. The
`NetConnMAC` and `_ProtoPingCallback` rows stay C++-decorated because their
bodies are still in C++-compiled fragments; that decoration is this
repository's, not EA's.

Not from this evidence: the units' file names (`commsrp`, `netconn`,
`protoping` are the names EA's messages and API prefixes use).
