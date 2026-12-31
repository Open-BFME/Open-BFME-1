# Apt globals named by BFME 1 WorldBuilder's own assert strings

BFME 1's `worldbuilder.exe` (workshop 1.03) is an internal build of the same
engine. Its Apt library keeps EA's asserts: each failing branch pushes the
line, the source path (`Z:\LOTR\Code\Libraries\Source\Apt\...`) and the
asserted expression as text. There are 852 such sites in Apt, 510 distinct
(file, line, expression) triples. The expression is EA's own source text, so it
carries EA's identifiers; the instruction just before the branch shows which
address or member that identifier is.

This is BFME 1 evidence about BFME 1 code. It names things an assert mentions,
not the function the assert sits in.

## How a global is read off a site

`Apt.cpp` line 177, WorldBuilder `0x00D84349`:

    mov  eax, dword ptr [0x0147BF88]
    test eax, eax
    jne  +0x22
    push 0xB1                      ; line 177
    push "Z:\LOTR\Code\Libraries\Source\Apt\Apt.cpp"
    push "gAptFuncs.pfnMemAlloc"

So WorldBuilder's `gAptFuncs.pfnMemAlloc` is at `0x0147BF88`.

## gAptFuncs

WorldBuilder addresses, as offsets from `pfnMemAlloc` (`0x0147BF88`):

| Offset | Member | Asserted at |
| ---: | --- | --- |
| +0x00 | `pfnMemAlloc` | Apt.cpp 177 |
| +0x04 | `pfnMemFree` | Apt.cpp 178 |
| +0x08 | `pfnMemFreeSize` | _AptBasePtrStack.h, _AptValuePtrStack.h, _AptValuePtrArray.h |
| +0x0C | `pfnAssertFail` | Apt.cpp 176 |
| +0x10 | `pfnSetBackgroundColour` | Apt.cpp 183 |
| +0x14 | `pfnDebugPrint` | Apt.cpp 184 |
| +0x18 | `pfnDebugAddSavedInput` | Apt.cpp 185 |
| +0x1C | `pfnDebugSetScreenGrabPending` | Apt.cpp 186 |
| +0x20 | `pfnLoadAnimation` | Apt.cpp 187 |
| +0x24 | `pfnFreeAnimation` | Apt.cpp 189 |
| +0x28 | `pfnFreeConstantTable` | Apt.cpp 188 |
| +0x30 | `pfnCommand` | Apt.cpp 190 |
| +0x34 | `pfnLoadVariables` | Apt.cpp 191 |
| +0x38 | `pfnLoadVariablesNULL` | AptActionInterpreter.cpp 755 |
| +0x3C | `pfnSetExternVariable` | Apt.cpp 192 |
| +0x40 | `pfnGetExternVariable` | Apt.cpp 193 |
| +0x44 | `pfnSendVariables` | AptMiscObjects.cpp 1144, 1176 |
| +0x48 | `pfnAllocateString` | Apt.cpp 194 |
| +0x4C | `pfnDeallocateString` | Apt.cpp 195 |
| +0x50 | `pfnDrawString` | Apt.cpp 196 |
| +0x54 | `pfnLoadSound` | Apt.cpp 197 |
| +0x58 | `pfnFreeSound` | Apt.cpp 198 |
| +0x5C | `pfnStartSound` | Apt.cpp 199 |
| +0x60 | `pfnStartSoundStream` | Apt.cpp 200 |
| +0x64 | `pfnLoadTexture` | Apt.cpp 201 |
| +0x68 | `pfnFreeTexture` | Apt.cpp 202 |
| +0x6C | `pfnBindTexture` | Apt.cpp 203 |
| +0x70 | `pfnLoadRenderingUnit` | Apt.cpp 206 |
| +0x74 | `pfnFreeRenderingUnit` | Apt.cpp 207 |
| +0x78 | `pfnSetVertexMatrix` | Apt.cpp 204 |
| +0x7C | `pfnSetColourTransform` | Apt.cpp 205 |
| +0x80 | `pfnDrawRenderingUnit` | Apt.cpp 208 |
| +0x84 | `pfnCustomControlRender` | Apt.cpp 209 |
| +0x88 | `pfnPointHitTest` | AptCharacter.cpp 2339 |
| +0x90 | `pfnGetBytesTotal` | AptCharacter.cpp 2510, AptMiscObjects.cpp 1205 |
| +0x94 | `pfnGetBytesLoaded` | AptCharacter.cpp 2531, AptMiscObjects.cpp 1211 |
| +0xA0 | `pfnGetStageHeight` | Apt.cpp 210, AptMiscObjects.cpp 1376 |
| +0xA4 | `pfnGetStageWidth` | Apt.cpp 211, AptMiscObjects.cpp 1381 |

Offsets +0x2C, +0x8C, +0x98 and +0x9C are not asserted anywhere; their names
are unknown.

**In retail** the table is at VA `0x01337828`. Basis: the Apt functions
(`0x00892000`..`0x008D7000`) make indirect calls through absolute addresses in
exactly one block outside the import table, `0x01337828`..`0x013378CC`. Its
first three slots take 281, 30 and 156 calls (allocate, free, free-with-size),
`+0x0C` (`pfnAssertFail`) takes none in the release build, and the last slot
called is `+0xA4`, the last member above.

## Neighbouring Apt.cpp globals

| Identifier | WorldBuilder VA | Relative to gAptFuncs | Retail VA |
| --- | --- | ---: | --- |
| `gpPool` | `0x0147BF38` | -0x50 | `0x013377D8` |
| `bInitialized` | `0x0147BF60` | -0x28 | `0x01337800` |
| `gpAptXmlImpl` | `0x0147BF80` | -0x08 | `0x01337820` |

`bInitialized` asserts: Apt.cpp 157 (`!bInitialized`, the branch passes on
zero) and 243, 349, 384, 588, 648, 1094 (`bInitialized`, passes on non-zero),
each a dword load of `0x0147BF60`. Retail `0x01337800` is confirmed as the same
variable by offset and by use: besides plain loads, both images contain exactly
one `add eax, <address>` and one `cmp eax, <address>` naming it, and retail
`Apt.cpp` stores 1 to it at the end of initialisation and 0 at shutdown.

`gpAptXmlImpl` is asserted in `AptObject/AptXml.cpp` on a load of
`0x0147BF80`. Retail `0x01337820` is the same variable by offset and by use:
each image has one function that stores its argument there
(WorldBuilder `0x00D82128`, retail `0x008921E0`), and retail's other use is in
the functions EA's file evidence places in `AptXml.cpp`.

`gpPool` asserts: Apt.cpp 228 (`gpPool == 0`), 245 and 267 (`gpPool`), AptActionInterpreter.cpp
1180 (`gpPool->nIntervalTimers > 0`), AptAnimation.cpp 718.

Retail `0x013377D8` is confirmed as `gpPool` two ways. It sits 0x50 below the
callback table, as in WorldBuilder. And retail code uses it as the
`AptAnimationPoolData` instance: `0x008C3F10` passes it as `this` to
`AptAnimationPoolData::removeFromBIL` (`0x008A0BA0`), and the asserts
dereference `gpPool` for that class's members (`nIntervalTimers`,
`aButtonInstanceList`, `nNewInsts`, `GetMaxIntervalTimers()`).

The pointee type is not settled here. The sources reach `gpPool` through
several address-named views; this note supports the identifier only.

Reproduce: scan `worldbuilder.exe` for the Apt source-path strings, take every
`push imm32` of one in `.text`, and read the two neighbouring pushes (line,
expression) and the absolute operand of the preceding load.
