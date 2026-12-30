# TextFile

Path: BFME 1's WorldBuilder (workshop-vanilla-1.03) holds
Z:\LOTR\Code\Libraries\Source\file\TextFile.cpp and
z:\lotr\code\libraries\source\file\TextFile.h.

Class: WorldBuilder's text "Invalid chr index in TextFile::classifyChar()" names the class
and that member. ea_evidence.csv maps 0x009CC020 to TextFile::ParseFile and to TextFile.cpp.

One class in retail: both constructors (0x009CBDC0, 0x009CC220) and the destructor
(0x009CBFE0) store the same one-slot table, VA 0x01143B3C, whose slot 0 is 0x009CC200. The
layout is one buffer at +4 and one vector of eight-byte records at +8. INI builds it at
+0x834 (0x00851230), destroys it there (0x008512E0) and calls the members on that address.

| RVA | Name | Old name | Name's basis |
| --- | --- | --- | --- |
| 0x009CB970 | rva009CB970 | ?bfmeInit1182@@YAXXZ | name unproven; fills the class table once, both constructors call it |
| 0x009CBB70 | classifyChar | ?rva009CBB70Class@@YAHH@Z | WorldBuilder text; returns the class table entry of a character |
| 0x009CBC60 | getText | ?getText@INILineBuffer@@QBEPBDH@Z | kept |
| 0x009CBC90 | rva009CBC90 | ?bfmeAt@Gen_009CBC90@@QBEHH@Z | name unproven; INI::getLineNum returns it |
| 0x009CBDC0 | TextFile() | ?bfmeInitTK@BfmeThingTK@@QAEPAV1@XZ | constructor |
| 0x009CBF50 | clear | ?clear@INILineBuffer@@QAEXXZ | kept |
| 0x009CBFE0 | ~TextFile | ??1INIMemberA@@QAE@XZ | destructor |
| 0x009CC020 | ParseFile | ?bfmeApplyVTU@BfmeOwnVTU@@QAE_NPAVFile@@@Z | WorldBuilder |
| 0x009CC200 | deleting destructor | ??_GINIMemberA@@QAEPAXI@Z | slot 0 |
| 0x009CC220 | TextFile(File *) | ??0BfmeOwnVTU@@QAE@H@Z | constructor; passes its argument to ParseFile |

Donors reviewed: open-bfme-2 e2e999599 (Code/Libraries/Source/file/TextFile.cpp, which
also records TextFile::ParseFile), bfme2-rebuild d4b755ce6.

## The table, the constructors and the destructors

The one-slot table at VA 0x01143B3C is stored by both constructors and the destructor. Its slot is
0x009CC200, the deleting destructor, which calls the destructor 0x009CBFE0. With that row in place the
table is a data row under the class's own name, ??_7TextFile@@6B@.

## getText and the vector helpers

Retail has both operator[] bodies of the line vector (0x009CBB80, 0x009CBB90). INI::getLineNum is const
and calls 0x009CBC90, so that function is const, and getText is the one that uses the other. The rest
are STLport's vector members in the order in which the compiler emits them; 0x009CBE10 fits with
_STLP_NO_EXCEPTIONS, as in INI.cpp. begin and operator[] come non-const first, as in STLport's class.

- 0x009CBC60: old name `?getText@TextFile@@QBEPBDH@Z`, new name `?getText@TextFile@@QAEPBDH@Z`
- 0x009CC200: old name `??_GINIMemberA@@QAEPAXI@Z`, new name `??_GTextFile@@UAEPAXI@Z`
- 0x009CBDC0: old name `?bfmeInitTK@BfmeThingTK@@QAEPAV1@XZ`, new name `??0TextFile@@QAE@XZ`
- 0x009CBFE0: old name `??1INIMemberA@@QAE@XZ`, new name `??1TextFile@@UAE@XZ`
- 0x009CC220: old name `??0BfmeOwnVTU@@QAE@H@Z`, new name `??0TextFile@@QAE@PAVFile@@@Z`
- 0x009CB9E0: old name `?self@Rva009CB9E0Self@@QAEPAV1@XZ`, new name `??0?$allocator@URva009CBFA0Elem@@@_STL@@QAE@XZ`
- 0x009CB9F0: old name `?Rva009CB9F0Noop@@YAXXZ`, new name `??1?$allocator@URva009CBFA0Elem@@@_STL@@QAE@XZ`
- 0x009CBA00: old name `?get@Rva009CBA00DwordField@@QBEHXZ`, new name `?begin@?$vector@URva009CBFA0Elem@@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QAEPAURva009CBFA0Elem@@XZ`
- 0x009CBA10: old name `?get@Rva009CBA10DwordField@@QBEHXZ`, new name `?begin@?$vector@URva009CBFA0Elem@@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QBEPBURva009CBFA0Elem@@XZ`
- 0x009CBA30: old name `?Rva009CBA30Noop@@YAXXZ`, new name `??1?$_STLP_alloc_proxy@PAURva009CBFA0Elem@@U1@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QAE@XZ`
- 0x009CBA90: old name `?Rva009CBA90ReturnThis@Rva009CBA90Owner@@QAEPAXPAX@Z`, new name `??0?$allocator@URva009CBFA0Elem@@@_STL@@QAE@ABV01@@Z`
- 0x009CBB80: old name `?dup_009cbb80@@YAXXZ`, new name `??A?$vector@URva009CBFA0Elem@@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QAEAAURva009CBFA0Elem@@I@Z`
- 0x009CBB90: old name `?dup_009cbb90@@YAXXZ`, new name `??A?$vector@URva009CBFA0Elem@@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QBEABURva009CBFA0Elem@@I@Z`
- 0x009CBBA0: old name `??1?$vector@URva009CBBA0Elem@@V?$allocator@URva009CBBA0Elem@@@_STL@@@_STL@@QAE@XZ`, new name `??1?$_Vector_base@URva009CBFA0Elem@@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QAE@XZ`
- 0x009CBC00: old name `?dup_009cbc00@@YAXXZ`, new name `??0?$_STLP_alloc_proxy@PAURva009CBFA0Elem@@U1@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QAE@ABV?$allocator@URva009CBFA0Elem@@@1@PAURva009CBFA0Elem@@@Z`
- 0x009CBCC0: old name `??0Rva009CBCC0Owner@@QAE@PBX@Z`, new name `??0?$_Vector_base@URva009CBFA0Elem@@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QAE@ABV?$allocator@URva009CBFA0Elem@@@1@@Z`
- 0x009CBD00: old name `?dup_009cbd00@@YAXXZ`, new name `??0?$vector@URva009CBFA0Elem@@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QAE@ABV?$allocator@URva009CBFA0Elem@@@1@@Z`
- 0x009CBD20: old name `tg_009cbd20`, new name `??1?$vector@URva009CBFA0Elem@@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QAE@XZ`
- 0x009CBE10: old name `?dup_009cbe10@@YAXXZ`, new name `?_M_insert_overflow@?$vector@URva009CBFA0Elem@@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@IAEXPAURva009CBFA0Elem@@ABU3@ABU__false_type@2@I_N@Z`

## Pins for INI's calls

INI's constructor and destructor call the default constructor and the destructor. Their rows keep
placeholder names until the table can be recorded (issue #425), so the calls are pinned:

pin-identity-override: ??0TextFile@@QAE@XZ 0x009CBDC0 caller=0x00851230 INI::INI builds its TextFile member at +0x834 with it
pin-identity-override: ??1TextFile@@UAE@XZ 0x009CBFE0 caller=0x008512E0 INI::~INI destroys the same member with it

## Callers that prove the names

These names replace older pins on the same bodies; each caller's object spells the new one.

pin-identity-override: ??0?$_STLP_alloc_proxy@PAURva009CBFA0Elem@@U1@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QAE@ABV?$allocator@URva009CBFA0Elem@@@1@PAURva009CBFA0Elem@@@Z 0x009CBC00 caller=0x009CBCC0 the line vector's base constructor calls it
pin-identity-override: ?clear@TextFile@@QAEXXZ 0x009CBF50 caller=0x00850E30 INI::unPrepFile empties its lines with it
pin-identity-override: ?getText@TextFile@@QAEPBDH@Z 0x009CBC60 caller=0x008514C0 INI::readLine copies each line from it
