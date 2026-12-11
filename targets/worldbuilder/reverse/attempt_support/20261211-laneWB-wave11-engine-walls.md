# Lane WB engine (wave 11) — Xfer.cpp and game_client_random_variable.cpp are exhausted

Date: 2026-12-11. Model: deepseek-v4-1-flash-1017.
Families: `game/GameEngine/Source/Common/System/Xfer.cpp`,
`game/GameEngine/Source/Common/System/game_client_random_variable.cpp`.
WorldBuilder ledger: **253 rows before and after this lane; no row landed.**

The lane was dispatched as "Xfer is the fattest engine family, work it to
exhaustion". It is exhausted. Every remaining body in the two files is walled by
one of five *measured* causes, none of which a lane body can fix. This note is
the bank; `tools/worldbuilder.py record` (the sanctioned banking path) cannot
bank these bodies because `targets/worldbuilder/reverse/candidates.json` holds
only the 104 MFC editor candidates and the one `assertion_candidate` — engine
exports are in its separate `exports` list and `record` selects from
`candidates` only, so it answers "no WorldBuilder row matches".

## The complete open set (20 exports: 18 functions, 2 data; 6 code bodies with a provable extent)

Found by following every ILT thunk of the family's exports
(`targets.py: Target.follow_ilt`) and taking the first end whose last
instruction is `ret`/`jmp`, whose inner branch targets are all decoded starts,
and which is followed by `0xCC`. Twelve of the 18 functions fail that test.

| export | body RVA | size | blocker |
| --- | --- | --- | --- |
| `??1Xfer@@UAE@XZ` | 0x01541F | 7 | adjacent COMDAT, no boundary |
| `?IsLoading@Xfer@@UBE_NXZ` | 0x015426 | 3 | adjacent COMDAT, no boundary |
| `?IsStoring@Xfer@@UBE_NXZ` | 0x015429 | 3 | adjacent COMDAT, no boundary |
| `?IsCRC@Xfer@@UBE_NXZ` | 0x01542C | 3 | adjacent COMDAT, no boundary |
| `?IsLightCRC@Xfer@@UBE_NXZ` | 0x01542F | 3 | adjacent COMDAT, no boundary |
| `?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z` | 0x015432 | 3 | adjacent COMDAT, no boundary |
| `?Version1@Xfer@@QAEXXZ` | 0x015435 | 61 | unexported `__EH_prolog` + EH handler + dtor |
| `?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z` | 0x7B9B40 | 130 | unexported 0x0012E0E0 |
| `??8Xfer@@UAEAAV0@AAVVersion@0@@Z` | 0x7B9BF0 | 60 | adjacent COMDAT *and* unexported 0x7B9AD0 |
| `?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z` | 0x7B9F70 | 407 | unexported 0x0012E0E0 and 0x7BA660 |
| `??8Xfer@@UAEAAV0@AAVAsciiString@@@Z` | 0x7BA130 | 297 | WorldBuilder StringBase layout differs from the shared header |
| `??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z` | 0x7BA260 | 529 | four unexported CRT allocator bodies + 0xE797D |
| `??0GameClientRandomVariable@@QAE@XZ` | 0x0249C2 | 16 | inline in the header; emitted only by the refused bulk TU |
| `?getMinimumValue@GameClientRandomVariable@@QBEMXZ` | 0x0249D6 | 4 | adjacent COMDAT, no boundary |
| `?getMaximumValue@GameClientRandomVariable@@QBEMXZ` | 0x0249DA | 4 | adjacent COMDAT, no boundary |
| `?getDistributionType@GameClientRandomVariable@@QBE?AW4DistributionType@1@XZ` | 0x0249DE | 3 | adjacent COMDAT, no boundary |
| `??_7Xfer@@6B@` | 0x0CDC460 | vtable | data; `worldbuilder.py` has no `data` subcommand |
| `?DistributionTypeNames@GameClientRandomVariable@@2PAPBDA` | 0x0FB11D4 | data | data; same gap |
| `?getValue@GameClientRandomVariable@@QBEMXZ` | 0x0384557 |  | not this lane's source (`random_value.cpp`), and unexported 0x0012E0E0 |
| `?setRange@GameClientRandomVariable@@QAEXMMW4DistributionType@1@@Z` | 0x03844D2 |  | not this lane's source (`random_value.cpp`), and unexported 0x0012E0E0 |

## Wall 1, measured: retail packs these COMDATs with no padding, the verifier requires it

`target_verify._extent` ends with

    _require(target.read_rva(rva + len(code), 1) == b"\xcc", ...)

Every one of the 253 ledgered rows satisfies it (checked: 253 of 253). The
`-O1` copy of `Xfer.cpp` does not pad: 0x15414 ctor (9 B) → 0x1541F dtor (7 B) →
0x15426 `xor al,al; ret` → 0x15429 → 0x1542C → 0x1542F → 0x15432 `ret 8` →
0x15435 `Version1`. Each body starts on the previous body's last byte, so every
member of the chain except the last is unrowable however exactly it is spelled.
The same packing holds for the three `GameClientRandomVariable` getters
(0x249D6/0x249DA/0x249DE) and for the string layer's exported `peek`,
`releaseBuffer` and `getBufferForRead`, which lose on Wall 2's callee as well.
Direct measurement:

    $ python3 tools/worldbuilder.py probe --name '?IsCRC@Xfer@@UBE_NXZ' \
        --rva 0x1542C --size 3 --source game/.../Xfer.cpp --profile engine-size
    worldbuilder: RVA 0x1542c: extent lacks following INT3 boundary evidence

The body itself is right: the compile produced exactly 3 bytes and relocated
cleanly; only the neighbour's first byte fails the check. 12 of my 18 rows die
here, and the same rule is why the assert families' zero-sized getters cannot be
rowed either.

## Wall 2, measured: the assertion helper 0x0012E0E0 has no identity

`XferRawBytes` (130 B) and `XferEnum` (407 B) in this image keep the editor's
assertion paths, so they call 0x0012E0E0 — the two-argument body that forwards
to `Debug` slot 0x5C, `push 0; call 0x12E0E0`. It has no export at that address
and no route from any export (`follow_ilt` over the whole export table returns
nothing for it), and it is not an `ff 25` import stub, so `_relocate` refuses the
call whatever the body says. The same address also fronts `peek` (0x1E687),
`releaseBuffer` (0x12C400) and `getBufferForRead` (0x12C750), i.e. the whole
string layer of this image is in the assert family.

`?getValue` (0x384557) and `?setRange` (0x3844D2) open with `push 0; call
0x12E0E0` as well, so they are walled even before their source-file question.

The `??0GameClientRandomVariable@@QAE@XZ` extent is clean (0x249C2, 16 B, `0xCC`
after it at 0x249D2), and it is the only body in the family that fails on
emission rather than on bytes:

    $ python3 tools/worldbuilder.py probe --name '??0GameClientRandomVariable@@QAE@XZ' \
        --rva 0x249C2 --size 16 --source game/.../game_client_random_variable.cpp
    worldbuilder: symbol not found in object: ??0GameClientRandomVariable@@QAE@XZ

The constructor is inline in `game_client_random_variable.h`, so the family's own
TU never emits it; the editor's copy comes out of the `fx_particle_system_bulk.cpp`
member (`ParticleSystemInfo`), which wave 10 measured as refused whole
("contains a naked or emitted-byte body"). A dedicated WorldBuilder TU cannot
help: a TU that constructs the class emits the constructor *and* the enclosing
function, and `_check_definitions` requires the authored PROC set to equal the
claimed set exactly.

## Wall 3, measured: `Version1` needs the EH prolog, which is also unexported

Retail 0x15435 (61 B) is `mov eax, 0x01070308; call 0x7E1FF8` — the absolute
`__ehhandler$?Version1@Xfer@@QAEXXZ` (RVA 0x00C70308, `.text`, an EH trampoline
`mov eax,0x12D85BC; jmp 0x7E1FF2`) and `__EH_prolog` at 0x7E1FF8. The cleanup
funclet at 0x00C70300 (`lea ecx,[ebp-0x14]; jmp 0x21EE`) then destroys the
2-byte local through `0x21EE -> 0x14F51`, both unexported. Three kinds of
unresolvable reference in one body (`mov eax, imm` is a HIGHLOW relocation to an
unexported address; the two calls are kind 20 to non-stub bodies).

The repo's `Xfer::Version1` compiles to **23 B** at `engine-size`, so the current
definition does not reproduce the editor's shape at all — it is the game's
NDEBUG shape (the game row is 0x000429C9, 21 B, `engine-...`, and stays valid).
Nobody should row 0x15435 until the EH-carrying source shape and the local
class are settled; the retail frame proves the local at `[ebp-0x14]` has a
destructor, which `struct Version { unsigned char data[2]; }` does not.

## Wall 4, measured: unexported engine/CRT callees in the remaining big bodies

- `??8Xfer@@UAEAAV0@AAVVersion@0@@Z` (0x7B9BF0) is **60 bytes**, not the 237 a
  naive first-`0xCC` sweep reports: 0x7B9BF0+60 = 0x7B9C2C is a `ret 4`
  immediately followed by the next body's first byte (`0x8a`), and the 237-byte
  reading only works because it swallows that neighbour and then stops at the
  landed `operator==(Coord3DBase&)` row at 0x7B9CB0 — an overlap a `land` would
  refuse. Recompute candidate extents against the ledger, not just against
  `0xCC`. It transfers the `0x766572` tag and calls 0x7B9AD0 (112-byte body, no
  export, no ledger row, sits immediately before XferRawBytes). So it is walled
  twice: adjacency (Wall 1) and an unexported callee.
- `?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z` (0x7B9F70, 407 B, jump table at
  0x0BBA088, four case tags `0x656e7531`..`0x656e7534`) calls 0x0012E0E0 and
  0x7BA660 twice; its other two callees 0x7E2298 are `ff 25` stubs and do
  resolve. It also loads two `.rdata` operands (0x0DFDAE0, 0x0EE7A10) that would
  need data rows.
- `?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z` (0x7B9B40, 130 B) calls 0x0012E0E0 and
  loads 0x0DFDA60 and 0x0DFDA34, assert message/file literals with no data row.
- `??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z` (0x7BA260) calls `peek<char16>`
  (0x4A11, exported), `getBufferForRead<char16>` (0x12CF90, exported),
  `releaseBuffer<char16>` (0x12CC20, exported), but also 0x127BD0, 0x11D800,
  0x127B50, 0x11D8B0 — the `cmp eax,0x80 / jbe` allocator pair, i.e. static-CRT
  `operator new[]`/`delete[]`-shaped bodies with no export — and 0x0E797D behind
  the 0x3B57 thunk (`StringBase<char16>` temporary assignment).

## Wall 5, measured: the WorldBuilder StringBase has a *different* header layout

This is the one finding that is new and that a body cannot work around. The
shared `game/Libraries/Source/WWVegas/WWLib/string_base.h` matches the **game**
image; the **editor** image's `StringBase<T>::Header` is four bytes longer:

| field | game header | WorldBuilder retail |
| --- | --- | --- |
| `ref_count` | +0 | **+4** (`dec dword [eax+4]`, releaseBuffer 0x12C400) |
| `length` | +4 (word) | **+8** (word) — getBufferForRead 0x12C750, and inlined in `getLength`) |
| `capacity` | +6 (word) | **+0xA** (word) |
| `data` | +8 | **+0xC** (`mov byte [eax+edi+0xc],0`) |

and `peek()`/`getLength()` are *out of line* in the editor copy (0x5CDB thunk →
0x1E687, protected, exporting `?peek@?$StringBase@D@@ABEPADXZ`) instead of
inlined as they are in the game header.

`??8Xfer@@UAEAAV0@AAVAsciiString@@@Z` is the only body in the family whose every
callee resolves, so it was reconstructed and probed. Body: `if
(receiver->isStoring())` (vtable +8), `getLength()`, the `0x61737472` marker with
the `>= 255` → `0xFF` + 4-byte-length escape, `transfer(0, as.str(), length)`;
load path `transfer(tag, &length, 1)`, `== 255` → 4-byte length,
`getBufferForRead(length)` + transfer + `buffer[length] = 0`, else `clear()`. The
compile of that body against the shared headers — the same text that is a
verified 294-byte **game** row at 0x009D6940 — gives exactly

    worldbuilder: ??8Xfer@@UAEAAV0@AAVAsciiString@@@Z: object extent 294
                  differs from target extent 297

i.e. the game's `movzx word [eax+4]` / `add eax,8` shape instead of the editor's
`movzx word [eax+8]` / `call 0x5CDB`. The 297-byte row is blocked on a
WorldBuilder `StringBase`/`AsciiString` view, not on the body: it needs either a
target-specific header or a class-contract decision. That is a header/edit
decision plus a full gate, out of scope for a lane (COMMON.md hard constraint),
so it was skipped and recorded rather than attempted.

Useful side effect: this explains why the landed `worldbuilder/.../StringBase.cpp`
rows (`debugIgnoreLeaks`, `concat(char)`, `set(char)`, `isNotNone`, `swap`, the
`operator==`/`!=`/`<` free functions) all verify — none of them touches a Header
field.

## Leads, in leverage order

1. **`0x0012E0E0` identity is the single biggest lever in the whole target.**
   Wave 10 measured it as the assert preamble of 99 open bodies in the
   coord/region/color set; it also walls my two biggest Xfer bodies and the
   entire editor string layer. It cannot be rowed today: `_identity` accepts only
   `export` (same-name export routing to the RVA) or `mfc:`, and there is no
   export at that address. Something sanctioned has to let an unexported
   static-library body be named (an inventory-witnessed identity, or a
   `data.csv`-style witness row for code). Until then no assert-carrying
   editor body anywhere is landable.
2. **The WorldBuilder `StringBase` view** (Wall 5). A `worldbuilder/` header
   variant with `ref_count` at +4, `length` at +8, `capacity` at +0xA, `data` at
   +0xC and out-of-line `peek`/`getLength` unblocks my 297-byte row and every
   editor body that inlines the string layout; the game header must not change.
   `tools/class_contract.py` is the right instrument, and the two images can be
   reconciled field by field from 0x12C400 (releaseBuffer), 0x12C750
   (getBufferForRead) and 0x1E687 (peek).
3. **The `0xCC` boundary rule versus retail COMDAT packing** (Wall 1). Nine
   bodies in my two files alone are packed end to end. `_extent` should accept an
   end that is the first byte of another exported (or already verified) body
   instead of demanding `0xCC`; without that, whole families of 3-to-7-byte
   getters, virtual flags and blocks are permanently unrowable. Re-measure before
   declaring any small-body family empty.
4. **`worldbuilder.py` has no `data` subcommand**, so
   `targets/worldbuilder/reverse/data.csv` (11 rows) cannot grow through a
   sanctioned tool. My family's two data symbols are `??_7Xfer@@6B@`
   (0x0CDC460, witnessed by the `mov dword ptr [ecx], 0x10DC460` store in both
   the ctor at 0x15414 and the dtor at 0x1541F of the `-O1` copy) and
   `?DistributionTypeNames@GameClientRandomVariable@@2PAPBDA` (0x0FB11D4). A
   `dir32_record.py`-shaped witness path for this ledger is the gap.
5. **The `-O2`/`engine-speed` vein is mined out for Xfer.** Wave 10 round 4 took
   the twelve aggregate `operator==` rows from it; the five bodies left in that
   region are exactly the ones listed above, all walled. Do not re-sweep it.
6. `game_client_random_variable.cpp` is complete on the game side (`build.sh`
   31/31 for `Xfer.cpp`, all gcrc rows matched) and nothing in it is landable on
   the editor side for the reasons above; `?getValue`/`?setRange` belong to
   `random_value.cpp`, which no lane owns in this wave.
7. Fleet context measured while checking that the sweep was sound: of 1524 open
   WorldBuilder exports with a code body, 300 have a first-`0xCC`-bounded extent.
   My two families contribute 6 of those 300 and all 6 are walled above, so this
   lane needs re-laning rather than more time: the same model on another family
   serves the queue better.
