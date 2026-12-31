# Names of the string, ini and file libraries: what the binaries still tell

Searched on 2026-12-31, so that nobody has to repeat it while the inputs stay the same:

- every use of a `Libraries\Source\file`, `ini` or `string` path in BFME 1's worldbuilder.exe
  (workshop-vanilla-1.03) and BFME 2's (workshop-vanilla-1.06, SHA-256 af1d464083e45f65...), with
  the texts pushed within 120 bytes of it. BFME 2's build also has the functions' own names there;
- the donors open-bfme-2 e2e999599 and bfme2-rebuild d4b755ce6, and Zero Hour's GeneralsMD;
- retail's direct callers of the open functions and every table entry that points to them.

## MemoryWriteFile's members

BFME 2's worldbuilder.exe asserts in MemoryWriteFile::write (file_memoryfile.cpp, lines 196 and 206):

- `!(m_curPos > m_numBytes)`, text at file offset 28809966;
- `!(m_data == 0)`, text at file offset 28809950.

BFME 1's write (0x009CB240) moves the position at +0x1C forward and raises the size at +0x18 when
the position passes it, which is what the first text compares. So +0x1C is m_curPos and +0x18 is
m_numBytes; m_data at +0x14 had its name already. That BFME 1 used the same spelling is an inference
from BFME 2. MemoryReadFile's members keep their names: no text shows them.

## Still open

134 rows have an address in their name. 38 are compiler-made funclets (uw_), which have no name.
None of the sources above names any of the other 96:

| Rows | What | Note |
| --- | --- | --- |
| 32 | Rva009CBFA0Elem, TextFile's line | declared in TextFile.h |
| 21 | Rva009CCAC0Order, the order of .big files | not rts::less_than_nocase: two names that start with `_` sort in reverse |
| 8 | dup_ pair and tree constructors | most belong in another file |
| 35 | single functions | StringBase.cpp, INI.cpp, TextFile.cpp and others |

Leads that do not prove a name:

- 0x008522A0 parses the field `BeginScript` (table entry 0x00EBB6A4). BFME 2's parser for it,
  worldbuilder.exe 0x006D1AB0, has no text with its name. Its neighbours are called iniParseByte,
  iniParseShort and so on.
- 0x009CBC90 returns a line's number; INI::getLineNum and INI::initFromINIMulti call it.
- 0x009CB5F0 is the counterpart of MemoryReadFile::Open and has no text of its own.
