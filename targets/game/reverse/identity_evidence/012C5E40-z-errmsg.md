# `_z_errmsg` at 0x012C5E40 and the two empty-string copies of this image

Measured 2026-12-02 (squad 29) on the census image (2026-11-29, bae96e9c26)
with `reloc_ledger.Image().read()`.

## What the bytes are

Retail `.rdata` VA 0x012C5E40 holds ten `char *` slots (40 B) and nothing else
before the next owner:

| slot | pointer | string | zlib error |
|---|---|---|---|
| 0 | 0x0112D3B4 | `need dictionary` | Z_NEED_DICT 2 |
| 1 | 0x0112DEC4 | `stream end` | Z_STREAM_END 1 |
| 2 | **0x0107301C** | `` (empty) | Z_OK 0 |
| 3 | 0x0112DEB8 | `file error` | Z_ERRNO -1 |
| 4 | 0x0112DEA8 | `stream error` | Z_STREAM_ERROR -2 |
| 5 | 0x0112DE9C | `data error` | Z_DATA_ERROR -3 |
| 6 | 0x0112DE88 | `insufficient memory` | Z_MEM_ERROR -4 |
| 7 | 0x0112DE78 | `buffer error` | Z_BUF_ERROR -5 |
| 8 | 0x0112DE60 | `incompatible version` | Z_VERSION_ERROR -6 |
| 9 | **0x0107301C** | `` (empty) | sentinel |

That is pristine zlib 1.1.4 `zutil.c:22-32` exactly, in upstream's order, which
is why the identity is not in doubt; only the spelling of the two empty slots
was ever in question. The TU already reconstructed four zlib functions from that
file (`_zError`, `_zcalloc`, `_zcfree`, `_zlibVersion`, rows tagged
`vendored=zlib-1.1.4`).

## The refusal, restated as a rule

`""` occurs at **two** sites in this image, and our compiler emits **one**
COMDAT (`??_C@_00CNPNBAHC@?$AA@`) for it, which symbols.csv pins at one address:

* 0x0107388B — the copy the char* comparison helpers reach
  (`StringBase<char>::compare` 0x005F548, `AsciiString::compare` 0x005FECD and
  0x005FEE7, `UnicodeString::str` 0x005F27B, `operator<<` 0x005F5B6,
  `parseMod` 0x006254F ...). This is the existing pin (RVA 0x00C7388B).
* 0x0107301C — the copy a hundred other call sites reach (`Player::init`
  0x00DAB5D, `??0PlayerTemplate`, `parseOptionGroup` 0x009465F, ...).

Writing `""` therefore *always* spells 0x0107388B, so a table whose retail slot
is the other copy can never verify. Adding a second pin for the same literal at
0x0107301C does make `add_data_match` verify the row, but
`pin_consistency.py --check` then refuses the pair as a **non-text-pin**: every
pin is resolved to a code body, two pins of one name must land on two
structurally equal `.text` bodies, and a `.rdata` address is not one. That
refusal is correct for the model — a literal is not a function, and the pin
ledger is not the place to record that the linker kept two copies.

**The ownership rule that does work:** 0x0107301C is itself a ledger row —
`?g_Rva0107301CEmptyString@@3QBDB`, 1 B, `matched`, defined in
`game/GameEngine/Source/Common/Rva00770E70Ctor.cpp` (which declares
`extern const char g_Rva0107301CEmptyString[] = "";`). A slot that retail points
at that copy is spelled with **that owner's name**, not with `""`. No new pin
is needed, no address gains a second identity, and the row verifies because the
relocation resolves to the ledger's own address for that byte.

The same convention is already used widely for this copy: 106 files spell
`extern const char n[];` for the empty string their retail body references.

## Where the definition lives

`game/Libraries/Source/Compression/ZLib/z_errmsg.cpp` (C++, `/MD /DNDEBUG`),
with the definition removed from `zutil.c` and replaced by a comment:

* C cannot spell a C++ mangled name, so the empty slots cannot be written in
  `zutil.c`; the C++ TU references `g_Rva0107301CEmptyString` directly and the
  declaration mangles to exactly the row's name.
* `extern "C"` keeps the symbol `_z_errmsg`, which is how dir32 spells it, so
  the DIR32 operand in `_zError` (and every `dir32_addresses.csv` reference)
  still resolves.
* `zutil.h` keeps `extern const char *z_errmsg[10];`, so `zutil.c`'s `ERR_MSG`
  sees the same declaration it always did; only the definition moved. The four
  zlib function rows still verify (`Functions: OK 4/4`).

`add_data_match` result: `40 B at 0x012C5E40 equal to retail, 10 relocation(s)
on target`, and `./build.sh game/Libraries/Source/Compression/ZLib/z_errmsg.cpp`
reports `Data rows: OK (1 row(s) byte-verified)`. `pin_consistency.py --check`
stays `OK` — this landing adds no pin.

## What would refute it

A different slot order, a different string pointer, a third empty slot, or a
retail table longer than ten entries refutes the initializer. If a later reader
proves that 0x0107388B and 0x0107301C are *one* literal in retail (they are two
distinct addresses here, each with its own callers), the named-owner spelling is
redundant but still correct.

## The second copy: `_d3dx_z_errmsg` at 0x012E4E94

The same ten pointers, in the same order, appear a second time at VA
0x012E4E94 — dir32's name for it is `_d3dx_z_errmsg` (the D3DX family's own
statically linked zlib). Two facts separate the copies and both are in the
image, not in the source:

* **The second copy is writable.** 0x012E4E94 is in `.data`, while 0x012C5E40 is
  in `.rdata`. So `_z_errmsg`'s array is `const` and the D3DX copy's is not —
  the spellings in `z_errmsg.cpp` are `const char * const z_errmsg[10]` and
  `const char * d3dx_z_errmsg[10]`, and swapping either one moves the symbol into
  the wrong section and the row is refused on its section.
* **Nothing references the second copy.** Neither its VA (0x012E4E94) nor its
  RVA (0x00EE4E94) occurs anywhere in the mapped image as a 32-bit operand, so no
  matched body constrains it: the bytes plus dir32's name are the whole evidence,
  and the extent is 40 B (`+0x28` begins unrelated scalars 0, 9, 5, 0x760 ...).

`add_data_match`: `40 B at 0x012E4E94 equal to retail, 10 relocation(s) on
target`; `./build.sh game/Libraries/Source/Compression/ZLib/z_errmsg.cpp`
reports `Data rows: OK (2 row(s) byte-verified)`.
