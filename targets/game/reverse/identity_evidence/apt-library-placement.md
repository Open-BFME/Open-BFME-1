# Apt library placement

BFME 1 WorldBuilder contains 27 distinct .cpp paths under
`Z:\LOTR\Code\Libraries\Source\Apt\`. None of its source paths use
`Libraries\Source\EA\Apt\`. See also the wb1 file record at retail
RVA 00893410 for Apt.cpp. The directory evidence supports consolidating
the split library. It does not identify the original translation unit of
every fragment. Keep each basename and its compiler flags. Only relative
include paths change in the sources.

## Additional dispatch evidence

Applying the paired table comparison in apt-interpreter-placement.md to
the remaining EA/Apt files identifies 69 more handler entries in 57 files.
Their hexadecimal indices are

    04 05 06 07 12 14 15 1C 1D 20 21 22 23 25 26 28 33 34
    3A 3B 3C 3D 40 41 42 43 46 47 48 4B 4C 52 53 54 55 56
    58 59 5A 5B 5D 67 70 71 72 73 74 75 76 83 88 8B 8E 94
    99 9A 9B A1 A2 A3 A4 A5 A6 A7 AE B4 B5 B6 B7

## Subdirectory evidence

- The remaining 14 AptString fragments implement EAString and UTF-8
  operations. They follow the editor's string/EAString.cpp and
  string/StringPool.cpp paths and the family in apt-string-placement.md.
  The two normalization files retain their sibling include.
- The six Boolean, integer and float constructors and factories follow
  AptValue/AptValueVector.cpp and the editor's AptValue/AptBoolean.inl,
  AptInteger.inl and AptFloat.inl references. BFME2-Rebuild d4b755ce
  also groups these three implementations in
  src/Code/Libraries/Source/Apt/AptValue. This placement is inferred
  from the concrete types. The editor places AptValue.cpp itself at
  the library root.
- WorldBuilder places AptXml.cpp, AptScriptColour.cpp and
  AptScriptFunction.cpp under AptObject. The eleven fragments grouped
  there follow the XML node lookup at 008B2F50 and its associated native
  property accessors, the packed channel operations at 008B4370,
  008B4420, 008B4480 and 008B4700, and the kind 0xA constructor at
  008D60C0 used by two derived constructors. These are family-level
  inferences. Address-derived names stay intact.
- Other flat fragments stay at the Apt root. The move imports no donor
  code, layout, symbol or address. Each data definition follows its owner.

## Verification

Run the scoped build before and after the moves. Compare the output of
tools/reloc_ledger.py with the corresponding object lists, accounting
for object names in origins and local symbols. For the last 257 files,
all 2,873 compiler relocations and 1,376 call sites agree. Four scanned
.rdata candidates at VAs 0123D718, 012401C0, 012493F0 and 0124941C
change label presentation or classification after repinning. All four
retain their target VAs.

The same eight stale labels were present on both sides of those moves.
After tools/eh_state_pins.py --fix, the unwind maps prove all 182
cleanup labels in that group, including 162 with byte-identical twins.
