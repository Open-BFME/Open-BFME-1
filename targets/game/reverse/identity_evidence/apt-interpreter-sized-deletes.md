# Sized deletes in AptActionInterpreter::_createObject

WorldBuilder establishes the parent at 0x008D0080 in
Libraries/Source/Apt/AptActionInterpreter.cpp. The original names
for the individual classes are unknown. The class spellings here are
the ones the BFME 1 source and the pinned exception cleanups use.

## Caller and ownership

The 2,566-byte parent sets an unwind state around each allocation and
constructor. Its handler at 0x00C5A611 leads to the 17 states of the
retail FuncInfo at 0x00E49638. Each cleanup below pushes the allocation
size and the saved pointer, calls one specific target at offset 6,
pops eight argument bytes and returns. Its REL32 operand at +7 binds
the corresponding operator in the compiler-generated cleanup. This
distinguishes otherwise identical bodies. The old free functions
treated the byte count as a second char pointer.

The state, cleanup RVA, allocation size and jump destination come from
the BFME 1 image. The operator names are from the verified parent,
the compiler's state map and the existing pins. See the earlier
[cleanup audit](../attempt_support/20261225-eh-funclet-sweep/index.md).

| Target | Former symbol | Sized delete | State | Cleanup | Bytes |
| --- | --- | --- | --- | --- | --- |
| 0x008C4620 | `?Rva008C4620@@YAXPAD0@Z` | `??3Rva8CB8C0Bounds@@SAXPAXI@Z` | 5 | 0x00C5A564 | 100 |
| 0x008C4680 | `?Rva008C4680@@YAXPAD0@Z` | `??3Rva008B5880@@SAXPAXI@Z` | 0 | 0x00C5A520 | 44 |
| 0x008C46E0 | `?Rva008C46E0@@YAXPAD0@Z` | `??3Rva008B4630@@SAXPAXI@Z` | 7 | 0x00C5A582 | 36 |
| 0x008C4740 | `?Rva008C4740@@YAXPAD0@Z` | `??3BfmeThingTB@@SAXPAXI@Z` | 8 | 0x00C5A591 | 32 |
| 0x008C47A0 | `?Rva008C47A0@@YAXPAD0@Z` | `??3Rva008B38D0@@SAXPAXI@Z` | 9 | 0x00C5A5A0 | 40 |
| 0x008C47A0 | `?Rva008C47A0@@YAXPAD0@Z` | `??3Rva008B38D0@@SAXPAXI@Z` | 10 | 0x00C5A5AF | 40 |
| 0x008C4800 | `?Rva008C4800@@YAXPAD0@Z` | `??3BfmeThingTG@@SAXPAXI@Z` | 11 | 0x00C5A5BE | 36 |
| 0x008C4860 | `?Rva008C4860@@YAXPAD0@Z` | `??3Rva8CBB80Derived@@SAXPAXI@Z` | 13 | 0x00C5A5D5 | 40 |
| 0x008C4860 | `?Rva008C4860@@YAXPAD0@Z` | `??3Rva8CBB80Derived@@SAXPAXI@Z` | 14 | 0x00C5A5E4 | 40 |

The two XML and two Error construction paths each share their own
delete. State 15 at 0x00C5A5F3 releases 32 bytes via 0x008A3160,
the same provider state 4 at 0x00C5A555 uses for 36 bytes. Both
allocate through 0x008A3130. The fallback class uses that existing
inherited delete just as the string class does.

## Extents and layout

All seven targets have INT3 before the first instruction and after
the RET at +21h. Each 34-byte body calls bfmeRemove at 0x00897330
on the user pointer and calls TheBfmeFree through VA 0x01337830 with
the address minus eight and the byte count plus eight. The helper
and allocator establish the eight-byte header independently of
the class names. The seven compiler bodies match the original
Q2IndirectPairDispatch.cpp bodies and both relocations in each.
The user sizes in the table come from the parent and its cleanups.
They do not prove the individual member layouts.

Open-BFME-2 e2e9995995 Code/Libraries/Source/Apt/AptActionInterpreter.cpp
shows the corresponding class-specific allocation and sized cleanup
pattern. BFME2-Rebuild d4b755ce67 src/Code/Libraries/Source/Apt/AptActionInterpreter.cpp
identifies the related _createObject at 0x00706A40. Neither donor supplies
the BFME 1 callback, header size, state numbers or operator names.

## Distinct callback types

All nine 34-byte bodies previously grouped in Q2IndirectPairDispatch.cpp
have the same DIR32 operand at +19h. It resolves to TheBfmeFree at VA
0x01337830. This includes 0x008B2B10 and 0x008B2B70, now defined in
AptObject/Rva008B2F50PropertyLookup.cpp. That source still passes
the adjusted pointer and byte count to TheBfmeFree. Rva008C5D70Alloc
is the allocation callback at VA 0x01337828.

The former Q2PairDispatchFn cast interpreted a byte count as a second
char pointer. The direct typed call in AptActionInterpreter.cpp
eliminates that cast. Rva008CCED0BytecodeRunnerOpcode is the type of
g_bfmeR1226Opcodes entries and takes a runner and an execution context.
Neither of the automatic name pairings describes a rename.
