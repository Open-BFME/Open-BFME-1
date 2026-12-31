# DirtySDK crypt and NetTick identities (0x0080F3D0..0x00810020, 0x00811180..0x008118B8, 0x007FEA00)

## Source of the names

EA's own DirtySDK source, public as DirtySDKEAWebKit 7.5.3
(`DIRTYVERS 0x07050300`) in achellies/DuiBrowser at commit
`03db25634fe8696ee060e1c01bff8fa0911fcba8`, paths under
`Duibrowser/src/EAWebkit/EAWebKitSupportPackages/DirtySDKEAWebKit/local/`.
Open-BFME-2 `e2e99959` already carries `cryptsha1.c` and `cryptrsa.c` from that
commit (`Code/Libraries/Source/DirtySock/`, record
`docs/reconstruction/dirtysdk-crypto.md`); its packaged copies are what
`game/Libraries/Source/DirtySock/cryptsha1.c` and `cryptrsa.c` start from.

7.5.3 is the donor release. The release BFME 1 shipped is older and is not
established; the differences found are listed below.

## BFME 1 target evidence (retail 1.03 unpacked `lotrbfme.exe`)

Each donor unit was compiled privately with BFME 1's toolchain and the flags the
existing rows in this range already use (`/Od /GZ /GS /MD /DNDEBUG`), and every
function body was searched in retail `.text` with its relocation fields masked.
Each of these has exactly one placement, at the full ledger extent:

| Function | RVA | Bytes | Body |
| --- | --- | ---: | --- |
| `CryptRSAInit` | `0x0080F3D0` | 86 | donor with its two size clamps removed |
| `CryptRSAInitMaster` | `0x0080F430` | 255 | donor, unchanged |
| `CryptRSAInitSignature` | `0x0080F530` | 32 | donor, unchanged |
| `CryptRSAEncrypt` | `0x0080F550` | 68 | donor, unchanged |
| `_Exponentiate` | `0x0080F5A0` | 1427 | donor, unchanged |
| `_Multiply` | `0x0080FB40` | 481 | donor, unchanged |
| `_Addition` | `0x0080FD30` | 146 | donor, unchanged |
| `_Subtract` | `0x0080FDD0` | 149 | donor, unchanged |
| `_BitTest` | `0x0080FE70` | 94 | donor, unchanged |
| `_ToWords` | `0x0080FED0` | 211 | donor, unchanged |
| `_FromWords` | `0x0080FFB0` | 101 | donor, unchanged |
| `CryptSha1Init` | `0x00811180` | 74 | donor, unchanged |
| `CryptSha1Update` | `0x008111D0` | 317 | donor, unchanged |
| `_CryptSha1ProcessBlock` | `0x00811310` | 913 | donor, unchanged |
| `CryptSha1Final` | `0x008116B0` | 388 | donor, unchanged |
| `_CryptSha1CopyHash` | `0x00811840` | 120 | donor, unchanged |
| `NetTick` | `0x007FEA00` | 29 | donor `dirtylibwin.c`, places uniquely; the existing body is kept |

Placement is discovery; the ledger rows are verified by the normal build with
full relocation checking.

Independent of the bytes:

- The call graph inside retail is the donor's: `CryptRSAEncrypt` calls
  `_Exponentiate`; that calls `_ToWords`, `_Multiply` and `_FromWords`;
  `_Multiply` calls `_Addition`, `_Subtract` and `_BitTest`; `CryptSha1Update`
  and `CryptSha1Final` call `_CryptSha1ProcessBlock`; `CryptSha1Final` calls
  `_CryptSha1CopyHash`; `CryptRSAInitMaster` calls the body at `0x007FEA00`,
  which the donor names `NetTick` and which forwards to `GetTickCount`.
- `/GZ` frame descriptors in retail name the locals: `Modulus`, `Powerof` and
  `Accumul` in `0x0080F5A0`, the donor's local names in `_Exponentiate`.
- The SHA-1 initial values and round constants and the RSA fast paths for
  exponents 3, 17 and 65537 are in the retail bodies.

## Differences from the donor release (BFME 1 facts)

- `CryptRSAInit` has no size-clamping branches in retail.
- `CryptRSAT` is laid out differently: `EncryptBlock` at `+0`, `iKeyModSize`
  at `+0x400`, `KeyModData` at `+0x404`, `iKeyExpSize` at `+0x488`,
  `KeyExpData` at `+0x48C` (from the stores in `0x0080F3D0` and the reads in
  `0x0080F550`). The donor puts both sizes first. Field names are the donor's;
  the array bounds are only what those offsets and the 0x518-byte frame of the
  caller at `0x0080D6C0` allow, and are not established.
- Retail emits the unit as the four public entries followed by
  `_Exponentiate`, `_Multiply`, `_Addition`, `_Subtract`, `_BitTest`,
  `_ToWords`, `_FromWords`. The donor defines the helpers first and in another
  order. The file here follows retail and declares the helpers ahead of use.

## Not established

- The file names and directory. WorldBuilder's and retail's strings carry no
  DirtySock source path; `cryptrsa.c` and `cryptsha1.c` are the donor's file
  names, kept in the library's existing directory.
- The other donor units (`cryptmd5.c`, `cryptarc4.c`, `protossl.c`,
  `protohttp.c`, `dirtynetwin.c`, `plat-str.c`) do not place as compiled from
  7.5.3 apart from the few bodies recorded in their own notes.
