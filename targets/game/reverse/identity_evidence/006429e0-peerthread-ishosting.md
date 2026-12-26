# 0x006429E0 is PeerThreadClass::isHosting

Three seven-byte getters carried this one object symbol as generated aliases:
`0x001E1030` and `0x006429E0` read the byte at `+0xAC`, `0x00427400` reads
`+0xB0`.

- `python3 tools/ilt_oracle.py check '?isHosting@PeerThreadClass@@QAE_NXZ'`
  answers CONFIRMED for `0x006429E0` and CONTRADICTED for `0x001E1030` and
  `0x00427400`.
- The matched `QRTeamKeyCallback` (`0x0064E570`) inlines the getter and reads
  `+0xAC`.
- `0x006429E0` sits among PeerThread.cpp's own rows (`0x00642970` to
  `0x00642F70`).

`PeerThread.cpp` reconstructs the flag at `+0xB0`, so its copy is not this
function. It keeps the copy under a local-view name, as
`PeerThreadQRPlayerKeyCallback.cpp` already does.
