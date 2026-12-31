# DirtySDK protossl.c identities (0x0080AD00..0x0080DC8F)

Names come from EA's DirtySDK source, public as DirtySDKEAWebKit 7.5.3 in
achellies/DuiBrowser at `03db25634fe8696ee060e1c01bff8fa0911fcba8`
(`local/core/source/proto/protossl.c`, `local/core/include/protossl.h`). 7.5.3
is the donor release; BFME 1's release is older and not established. Target:
retail 1.03 unpacked `lotrbfme.exe`.

The donor file was compiled privately (`/Od /GZ /GS /MD /DNDEBUG`) and each
body searched in retail `.text` with relocation fields masked ("placement"),
then compared against the rows of this range ("similarity").

| Function | RVA | Bytes | Basis |
| --- | --- | ---: | --- |
| `_GenerateRandom` | `0x0080AD00` | 223 | donor bytes, one placement |
| `_ResetState` | `0x0080ADE0` | 542 | (state, secure); closes the socket, clears the state, reseeds through `_GenerateRandom`; called by Reset, Destroy, Connect and Disconnect as in the donor |
| `ProtoSSLCreate` | `0x0080B000` | 69 | no arguments; allocates and zeroes the state, returns it |
| `ProtoSSLReset` | `0x0080B050` | 26 | donor bytes (similarity 1.00): calls `_ResetState(state, 0)` |
| `ProtoSSLDestroy` | `0x0080B070` | 38 | `_ResetState` then frees the state |
| `ProtoSSLAccept` | `0x0080B0A0` | 161 | similarity 0.98; `SocketAccept`, creates a new state |
| `ProtoSSLBind` | `0x0080B150` | 90 | similarity 0.89; `SocketOpen` if needed, `SocketBind` |
| `ProtoSSLConnect` | `0x0080B1B0` | 678 | (state, secure, address text, address, port); `_ResetState`, `SocketOpen`, `SocketLookup`; donor 670 B |
| `ProtoSSLListen` | `0x0080B460` | 30 | `SocketListen` |
| `ProtoSSLDisconnect` | `0x0080B480` | 42 | `_ResetState` |
| `ProtoSSLUpdate` | `0x0080B4B0` | 3803 | the handshake state machine; literals `not server hello message`, `not x509 certificate`; calls the RSA, MD5 and ARC4 units and `_SendPacket`, `_RecvPacket`, `_ParseCertificate` |
| `_SendPacket` | `0x0080C390` | 860 | builds the MAC with MD5 and encrypts with ARC4 into the send buffer |
| `_RecvPacket` | `0x0080C6F0` | 615 | decrypts with ARC4, recomputes the MD5 MAC and `memcmp`s it |
| `_ParseCertificate` | `0x0080C960` | 3109 | walks the ASN.1 of an X.509 certificate through `_ParseHeader`, `_ParseObject`, `_ParseString`; literals `ProtoSSL: unsupported signature algorithm`, `ProtoSSL: subject mismatch %s != %s` |
| `_ParseHeader` | `0x0080D7A0` | 234 | donor bytes, one placement |
| `_ParseObject` | `0x0080D890` | 154 | donor bytes, one placement |
| `_ParseString` | `0x0080D930` | 79 | donor bytes, one placement |
| `ProtoSSLSend` | `0x0080D980` | 199 | (state, buffer, length); negative length means `strlen`; `_SendPacket` when secure, else `SocketSendto` |
| `ProtoSSLRecv` | `0x0080DA50` | 410 | (state, buffer, length); `_RecvPacket` when secure, else `SocketRecvfrom` |
| `ProtoSSLStat` | `0x0080DBF0` | 146 | (state, selector, buffer, length); forwards to `SocketInfo`; callers pass `'stat'`, `'peer'`, `'bind'` |

Order: the eight public entries from `ProtoSSLCreate` to `ProtoSSLUpdate` are
contiguous in retail in the donor's order, with the two near-identical bodies
(`ProtoSSLReset`, `ProtoSSLAccept`) fixing the alignment.

## BFME 1 facts that differ from 7.5.3

- The public entries precede the private helpers (the donor defines the helpers
  first), as in this release's `cryptrsa.c`.
- The handshake steps the donor splits into `_ProtoSSLUpdateSend*` /
  `_ProtoSSLUpdateRecv*` are inline in `ProtoSSLUpdate`.
- Certificate verification is inside `_ParseCertificate` (it holds the
  `modulus size mismatch` and `signature hash mismatch` messages the donor
  prints from `_VerifyCertificate`), and it takes the state as a first
  argument.
- Three small helpers have no donor counterpart and keep address-derived
  names: one-shot MD5 (`0x0080D590`), one-shot SHA-1 (`0x0080D620`) and the
  RSA signature operation (`0x0080D6C0`).
- No body in the range matches `ProtoSSLControl`, `ProtoSSLSetCACert` or
  `ProtoSSLClrCACerts`.

Not established: the file name and directory in EA's tree for this release,
and the state structure's field names (the sources keep address-derived
views).
