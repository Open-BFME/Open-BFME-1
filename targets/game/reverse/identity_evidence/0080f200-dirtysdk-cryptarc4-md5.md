# DirtySDK ARC4 and MD5 identities (0x0080F200, 0x0080F300, 0x00810020..0x0081117F)

Names come from EA's DirtySDK source, public as DirtySDKEAWebKit 7.5.3 in
achellies/DuiBrowser at `03db25634fe8696ee060e1c01bff8fa0911fcba8`
(`local/core/source/crypt/cryptarc4.c`, `cryptmd5.c`). 7.5.3 is the donor
release; BFME 1's release is older and not established. Target: retail 1.03
unpacked `lotrbfme.exe`. See also `0080f5a0-dirtysdk-crypt.md` (RSA, SHA-1).

## ARC4

| Function | RVA | Bytes | Basis |
| --- | --- | ---: | --- |
| `CryptArc4Init` | `0x0080F200` | 244 | donor body unchanged, compiled `/Od /GZ /GS /MD /DNDEBUG` with `CryptArc4T` reordered; one masked placement in retail `.text` |
| `CryptArc4Apply` | `0x0080F300` | 207 | retail body; same algorithm, arguments and state as the donor's; one placement |

BFME 1 facts that differ from the donor: `CryptArc4T` has `walk` at `+0`,
`swap` at `+1` and `state` at `+2` (donor: `state` first); `CryptArc4Apply`
keeps its indices and swap temporaries in bytes; there is no
`CryptArc4Advance` body between `0x0080F300` and `CryptRSAInit` at
`0x0080F3D0`. The two bodies sit directly ahead of the RSA unit, the order the
donor's `crypt/` directory has alphabetically (arc4, md5 excepted, rsa).

## MD5

| Function | RVA | Bytes |
| --- | --- | ---: |
| `CryptMD5Init` | `0x00810020` | 54 |
| `CryptMD5Update` | `0x00810060` | 179 |
| `_CryptMD5Transform` | `0x00810120` | 3791 |
| `CryptMD5Final` | `0x00810FF0` | 399 |

These are identities by role, not donor bytes. The 7.5.3 bodies do not place:
the nearest is `CryptMD5Init`, 55 donor bytes against 54 with 0.90 similarity,
the difference being the context layout. What establishes the roles in retail:

- `0x00810020` stores 0 and the four RFC 1321 initial values.
- `0x00810120` carries the 64 RFC 1321 round constants in order with the
  7/12/17/22, 5/9/14/20, 4/11/16/23 and 6/10/15/21 rotations, and the donor's
  byte-reversing load loop (`b = *--p; b = (b << 8) + *--p; ...`).
- `0x00810060` treats a negative length as "measure the C string", as the
  donor's `CryptMD5Update` does, and calls the transform on each full block.
- `0x00810FF0` takes (context, buffer, length), pads with 0x80 and the bit
  count, and writes either 16 binary bytes or, for a length of 33 or more, 32
  hex digits and a terminator: the donor's `MD5_BINARY_OUT` (16) and
  `MD5_STRING_OUT` (33) convention.
- Call graph: update and final call the transform; the one-shot wrapper at
  `0x0080D590` calls init, update, final with 16, and its `/GZ` frame
  descriptor names the local `MD5`.

Layout (BFME 1 fact): `uCount` at `+0`, `uRegs[4]` at `+4`, `strData[64]` at
`+0x14`; the donor orders them `strData[72]`, `uCount`, `uRegs`. The donor's
transform takes a block pointer; retail's takes only the context.

Not established: whether the transform was `static` in EA's older file (the
donor's is; the leading underscore is EA's convention for private functions),
and the file name, which is the donor's.
