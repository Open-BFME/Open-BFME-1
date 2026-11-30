# 0x01306978 owns zero bytes: the .data virtual tail, and a ruling

Measured 2026-12-02 by squad9, working the array-shaped data-row lane.

## The measurement every data row near the top of .data depends on

`lotrbfme.exe`'s sections are not raw-size == virtual-size:

| section | VA | virtual size | raw size | raw extent ends |
| --- | --- | --- | --- | --- |
| .rdata | 0x00C73000 | 0x00232000 | 0x00232000 | 0x00EA5000 |
| .data | 0x00EA5000 | 0x000B3000 | 0x00049000 | **0x00EEE000** |

`.data` therefore has a **434 KB virtual-only tail, 0x00EEE000..0x00F58000**.
The loader zero-fills it; no source can put non-zero bytes there. Every retail
`float`/`int` datum whose VA is above 0x00EEE000 reads as zero, and a data row
for one must be zero-initialised.

`tools/reloc_ledger.py`'s `Image.read()` gets this right ("the virtual-only tail
of a section reads as zero": it copies `min(va+size, raw_end) - va` bytes and
leaves the rest zero). **A hand-rolled reader that does `data[rva:rva+n]`
instead silently reads the NEXT section's raw file bytes** - for `.data` that is
`.idata` (raw pointer 0x00EEE000), so the fabricated content looks like
plausible structured data.

## What that fabricated content cost

`game/GameEngine/Source/Common/Rva00783070ColorTransform.cpp` defined
`?g_bfmeColorAdjust_00783070@@3UBfmeColorAdjust_00783070@@A` with nine
"exact float32 bit patterns from the image" - `0x3b423b30`, `0.011000636`,
`0.012404505`, ... `0.050595421`. Every one of them is the file dword at that
address **under the wrong RVA==file-offset mapping**, and they read as a
monotonically increasing run of 16-bit halves (`0x3b30 0x3b42 0x3c03 0x3c34
...`), i.e. the tail of a `.idata` blob, not a color table.

`reloc_ledger.Image().read(0x01306978, 36)` returns 36 zero bytes. The
initialiser is now empty and `./build.sh Rva00783070ColorTransform.cpp` still
reports `Functions: OK 1/1` for `?bfmeHelpWI@@YAHH@Z` - the body's bytes never
depended on the constants, only its relocations did.

## The ownership ruling for VA 0x01306978

Three names resolved to 0x01306978 in `dir32_addresses.csv`. Retail evidence:

* `0x00C6C570` (the static initialiser) does `lea eax,[esp+3]; push eax;
  mov ecx, 0x1306978; call ILT 0x00003427`. ILT 0x00003427 jumps to
  `0x007864A0` = `??0?$list@HV?$allocator@H@_STL@@@_STL@@QAE@ABV?$allocator@H@1@@Z`
  - the `_STL::list<int>` constructor taking an allocator.
* `0x007874F0` uses that object as a list: `mov eax,[0x1306978]; cmp [eax],eax`
  (empty check), plus `push_back` (ILT 0x0002D0D8 -> 0x00786F10) and `remove`
  (ILT 0x00040BC4 -> 0x007864E0) with `ecx = 0x1306978`.
* `0x00783070` reads float32s at 0x0130697C..0x01306998, i.e. starting four
  bytes into the same object.

So the address holds one zero-filled `_STL::list<int>` object. **The 12-byte
`?g_rva01306978Object@@3VRvaList@@A` row already in `data_rows.csv` is the
correct owner** (it passed the zero-filled "alone at its address" path, which
is the right test here); `?g_rva00785FD0Queue@@3PAURva00785FD0Node@@A`
(`symbols.csv`) and `?TheBfmeObject_00C70AB0@@3VGen_00C70AB0Target@@A` are two
further address-derived names on the same object, and only one identity can
stand - leaving that to the identity lane is why this note records the object's
shape rather than promoting a name.

A 36-byte `?g_bfmeColorAdjust_00783070@@3UBfmeColorAdjust_00783070@@A` row is
refused twice over and must not be attempted again:

1. `data_rows.check` refuses the overlap with the 12-byte owner at the same
   address ("one owner per address").
2. Even without it, the row would be refused on bytes: retail holds zero and
   the previous initialiser held nine non-zero dwords.

`?g_BFMEFontCharsList@@3VBFMEFontCharsList@@A` at 0x01306C6C is the same trap
from the other side: it names a `SimpleDynVecClass<Vector4>` object
(`push 0; mov ecx, 0x1306C6C; call ILT 0x000463F3` ->
`??0?$SimpleDynVecClass@VVector4@@@@QAE@H@Z` at 0x0078CAD0) in the virtual
tail, so its bytes are also zero and its name claims a font-chars list the
constructor does not build.

## Rule for the array/table lane

Before believing any table-shaped content, check the section's raw extent:

```python
import sys; sys.path.insert(0, 'tools')
import reloc_ledger
img = reloc_ledger.Image()          # zero-pads the virtual tail
img.read(va, size)
```

A "table" you can read with a naive `data[rva:]` slice but not through `Image`
is a later section's raw bytes and does not exist in retail's address space.
