# 0x003492A0: which ScriptEngine member types the ledger names, and which three it cannot

`game/GameEngine/Source/GameLogic/ScriptEngine/ScriptEngineDtor.cpp` lands
`??1ScriptEngine@@UAE@XZ` (retail 0x003492A0, 928/928 byte-exact, DIR32 23/23,
body guard 1 row). Its twelve callees were first spelled with the Zero Hour
`ScriptEngine.h` member types, because the destruction order and the member
offsets agree with ZH. Six of those spellings are measured, and four of the six
resolve to the retail instantiation the ledger already knows.

## Four member types are real chains, and the ZH names pointed at them

Retail's thunk table confirms the retail instantiation's decorated name at the
slot, and the ledger's matched body carries the same name
(`python3 tools/ilt_oracle.py check <name> <slot RVA>`):

| slot | ledger identity the body carries | member |
|---|---|---|
| 0x00005277 | `??1?$vector@W4ScienceType@@V?$allocator@W4ScienceType@@@_STL@@@_STL@@QAE@XZ` CONFIRMED (exact) | `_STL::vector<ScienceType> m_acquiredSciences[0x20]` (+0x17474) |
| 0x0004772B | `??1?$vector@UNamedReveal@@V?$allocator@UNamedReveal@@@_STL@@@_STL@@QAE@XZ` CONFIRMED (exact) | `_STL::vector<NamedReveal> m_namedReveals` (+0x175F8) |
| 0x00014047 | `??1?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@_N@_STL@@...@@QAE@XZ` CONFIRMED (exact) | `_STL::map<AsciiString, bool> m_16070` (+0x16070) |
| 0x000183BD | `??1?$list@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@...@@QAE@XZ` CONFIRMED (exact) | the four `_STL::list<_STL::pair<AsciiString, ObjectID> >` special-power/upgrade lists |

So the ZH vocabulary was right about the shapes (`ScienceVec`,
`VecNamedReveal`) and those three stand-ins are *retired* here in favour of the
real STL instantiations, which reproduce the same bytes (all three are 12-byte
`_STL` containers, and `NamedReveal` is the 16-byte record
`NamedRevealVectorDestructor.cpp` already owns). The ZH spellings themselves
(`??1ScienceVec@@QAE@XZ`, `??1VecNamedReveal@@QAE@XZ`, `??1ObjectTypeCount@@QAE@XZ`)
are CONTRADICTED by the same oracle at the same slots (p_false 2.6e-4..7.8e-4):
ZH's `typedef vector<ScienceType> ScienceVec` is not how retail's mangler spells
it, so a pin carrying the typedef name was wrong even though the type was right.

## Three types stay address-derived

| slot | ZH spelling | verdict |
|---|---|---|
| 0x0002240D | `?clear@?$_List_base@UAsciiStringCoord3D...@@QAEXXZ` | CONTRADICTED p_false 2.61e-04 (slots 27240:17411-17414) |
| 0x000191AF | `?clear@?$_List_base@UAsciiStringUINT...@@QAEXXZ` | CONTRADICTED p_false 2.61e-04 (slots 19746:13469-13472) |
| 0x0001AF00 | `??1ObjectTypeCount@@QAE@XZ` | CONTRADICTED p_false 2.61e-04 (slots 21247:14244-14247) |

These three bodies carry no ledger identity of their own, so there is nothing to
adopt: the pair types at +0x17264/+0x17268/+0x175F4 and the 0x20-element record
array at +0x170E0 keep address-derived names (`Rva003492A0NameValue`,
`Rva003492A0NameCoord`, `Rva003492A0Member170E0`), exactly the floor
`docs/naming_evidence.md` asks for when identity is unproven. The ZH spellings
are retired rather than carried as plausible-looking wrong names.

The three substitutions are recorded in `name_corrections.json` with this file
as their evidence.
