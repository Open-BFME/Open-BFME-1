# Win32BIGFileSystem unit

Path: BFME 1's WorldBuilder (workshop-vanilla-1.03) holds the string
Z:\LOTR\Code\Libraries\Source\file\Win32BIGFileSystem.cpp. Retail keeps the unit in one
block, 0x009CC290..0x009CDD5B, with the table at VA 0x01143B40.

## The constructor

0x009CC350 (old name ??0Rva009CC350@@QAE@XZ) runs ArchiveFileSystem's constructor
(0x009CA9E0) and stores the table at VA 0x01143B40, whose slot 0 is the matched
??_GWin32BIGFileSystem (0x009CC440). FileSystem::init (0x009C87A0) runs it on the object it
stores in TheArchiveFileSystem.

## The sort's helpers

loadBigFilesFromDirectory (0x009CDB90) collects names in a std::vector<AsciiString> and
sorts it with one std::sort. Compiling that line with this unit's STLport emits every
helper that had a stand-in name (Q3SortElem4, bfme...VOU, Gen009C..., Rva009C...).

Each helper's name follows from retail's calls, not from its bytes alone: starting at the
nine matched member functions, every call in retail was followed next to the same call in
the compiled unit. 24 helpers were reached that way with no contradiction. 7 that nothing
calls were settled by the functions they call themselves.

0x009CCAC0 is the sort's comparison: without case, except that two names which both start
with '_' go in reverse. Its class name is unproven, so it keeps the address:
Rva009CCAC0Order.

0x009CC290, 0x009CC2C0, 0x009CC2F0, 0x009CC320 and 0x009CC330 read one record of a .big
file's table: two numbers, high byte first, then a name. openArchiveFile parses the same
layout inline. Their names are unproven and keep their addresses.

## First left under their old names

0x009CC570, 0x009CC6C0, 0x009CC6F0, 0x009CCAA0, 0x009CD0B0 and 0x009CD370 are identical
twins (an STLport function and its wrapper, same code and same callee); retail does not say
which is which. 0x009CCA50 and 0x009CCB10 were not identified.

Donors reviewed: Zero Hour GeneralsMD Win32BIGFileSystem.cpp; bfme2-rebuild d4b755ce6.

## The twins, settled by order

This compiler writes a function after the functions it calls: all 37 calls between proven
functions of this unit obey that. BFME 1's WorldBuilder (workshop-vanilla-1.03) holds the
same block in the same order at RVA 0x007ACD70..0x007AE80A, so the order is the unit's
own. An inner function and its wrapper with the same code are therefore told apart by
address:

| RVA | Function | Why |
| --- | --- | --- |
| 0x009CC6C0 | __copy_aux over the set iterator | first of the two that call 0x009CC4C0 |
| 0x009CCAA0 | copy over the set iterator | second; it wraps __copy_aux |
| 0x009CCA50 | _Rb_tree::erase(iterator) | first of the two erase bodies |
| 0x009CCB10 | map::erase(iterator) | second; it wraps the tree's |
| 0x009CD0B0 | _Rb_tree::find | first of the two that call 0x009C9B70 |
| 0x009CD370 | map::find | second; it wraps the tree's |

Both erase bodies call the element's destructor, the node allocator's deallocate and
_Rebalance_for_erase, as the compiled functions do.

0x003C4FB0, 0x009CC570 and 0x009CC6F0 are the image's only three backward copies that
call 0x003C4EA0, and the library has exactly three such functions: __copy_backward_ptrs,
__copy_backward_aux around it and copy_backward around that. The linker keeps the first
unit's copy. A unit that emits any of the three emits the innermost, so the one kept from
the earlier unit, 0x003C4FB0, is __copy_backward_ptrs. The other two follow in calling
order: 0x009CC570 is __copy_backward_aux and 0x009CC6F0 is copy_backward.

The entry's four members keep the words their old rows had (swap, field, end); the two swaps stand in one
class now, so they carry their address:

- 0x009CC2C0: old name `?swap@Rva009CC2C0Box@@QBEIXZ`, new name `?swap009CC2C0@Rva009CC2C0Entry@@QBEIXZ`
- 0x009CC2F0: old name `?swap@Rva009CC2F0Box@@QBEIXZ`, new name `?swap009CC2F0@Rva009CC2C0Entry@@QBEIXZ`
- 0x009CC320: old name `?field@Rva009CC320FieldAddress@@QAEPAHXZ`, new name `?field@Rva009CC2C0Entry@@QAEPADXZ`
- 0x009CC330: old name `?end@Rva009CC330Box@@QAEPADXZ`, new name `?end@Rva009CC2C0Entry@@QAEPADXZ`

## Archive signature pointers

WorldBuilder names this unit under Libraries/Source/file. Its four-byte
header comparisons load pointers from VA 0x013C5B00 and 0x013C5B04
(operands at RVAs 0x007AD412 and 0x007AD432), referencing the strings
BIGF and BIG4 at VA 0x011FCEF4 and 0x011FCEEC respectively.

In retail the matched openArchiveFile (RVA 0x009CC710) loads VA
0x012D9030 and 0x012D9034 at RVAs 0x009CC818 and 0x009CC835. These
are separate four-byte pointers to VA 0x0113CB5C and 0x0113CB54,
respectively. Another pair at 0x012D719C/0x012D71A0 refers to the same
strings and is not the pair used here. Keep the two existing symbol names.

Open-BFME-2 e2e999599 Code/GameEngine/Source/GameClient/Win32BIGFileSystemRva006046B0.cpp
uses a two-element array. BFME2-Rebuild d4b755ce6 has a draft file in
src/Code/Libraries/Source/file. GeneralsMD GameEngineDevice/Source/Win32Device/Common/Win32BIGFileSystem.cpp
has only the BIGF pointer. The two BFME 1 operands and pointees establish
the definitions here independently.
