# EAStringC members found under other class names

Ten bodies in or next to the EAStringC address range were rows of private
placeholder classes. Each is a `__thiscall` member whose `this` holds one
pointer to the EAStringC block proved by `string/EAString.cpp`: a 16-bit
reference count at +0, size at +2, capacity at +4, hash at +6 and the text
at +8, allocated through the pair at VA 0x01337A30 with the shared empty
block at VA 0x012D5298. Compiled as members of the class in
`string/EAStringC.h` with the flags of `EAString.cpp` they reproduce retail
exactly.

| RVA | bytes | what the body does | evidence it is this class |
|---|---|---|---|
| 0x0089E030 | 133 | constructor: block of `count` copies of one byte, or the shared empty block | allocates `(count + 12) & ~3` through VA 0x01337A30, writes count 1, capacity, size, hash 0; else takes VA 0x012D5298 and bumps its count |
| 0x0089DC60 | 46 | allocates a block for a length | same size formula, count 1 and capacity stored |
| 0x0089C7B0 | 56 | equality: same block, or equal hash and `_strcmpi` of the text at +8 | reads +6 and +8 of both blocks |
| 0x0089E1E0 | 16 | `value < capacity` | reads the word at +4 of the block |
| 0x0089E4B0 | 56 | replaces one character by another with `strchr` from +8 | text at +8 |
| 0x0089E4F0 | 59 | the text starts with the argument | size at +2, text at +8 |
| 0x0089E530 | 60 | the text ends with the argument | size at +2, text at +8 |
| 0x0089E700 | 72 | stores a case-folded FNV-1 hash of the text at +6 | text at +8, hash word at +6 |
| 0x0089EFE0 | 35 | calls RVA 0x0089E2B0 (an EAStringC member) on `this` with a one-character pattern | forwards `this` unchanged |
| 0x0089F3D0 | 75 | reverses the text in place, clears the hash | calls `EAStringC::ChangeBuffer` (RVA 0x0089E570) on `this` |

The row at 0x0089E530 was named `AsciiString::endsWith`. The engine's
AsciiString keeps an int length and a different block; this body reads the
16-bit size at +2 of the Apt block, so it is not that class.

The member names `allocate`, `equalsHashed`, `cmp`, `replaceChar`,
`equalsChars` and `endsWith` are the descriptive names the rows already had
under their placeholder classes; the others are address-derived. What EA
called any of them is not known. The
constructor is named as a constructor because it initialises the object
without reading it; its first parameter is passed to `memset` and is
declared `int`, which the bytes do not distinguish from `char`.

## Names dropped

- 0x0089EFE0 was `Rva0089EFE0::method`. The class was an emission view and
  `method` says nothing about the body, which builds a one-character
  pattern and calls RVA 0x0089E2B0 on the same `this`. It is now
  `EAStringC::rva0089EFE0`.
- 0x0089E030 was the constructor of `RepeatedByteString0089E030`, a view of
  the same one-pointer object; it is now a constructor of `EAStringC`. The
  name checker pairs the deleted `BfmeConv1420.cpp` with unrelated classes
  that `EAString.cpp` already contained (`BfmeStrVKI`, `bfmeSetVKI`,
  `bfmeTruncVKK` in `BfmeConv1404.cpp`); none of those replaced anything.
