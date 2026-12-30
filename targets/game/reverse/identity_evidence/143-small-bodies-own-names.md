# Small bodies that carried a second copy's symbol get their own names

Established from the BFME 1 target and ledger:

- Retail was linked without identical-COMDAT folding, so each address below is a
  separate body. Each was claimed as an opaque row whose object symbol belongs to
  a look-alike body at another address, so no caller could link to it.
- Each new name is the one the matched callers already use, and symbols.csv
  already pins it to this address, directly or through its ILT entry.
- The bodies are now written as C++ under that name and compared byte for byte.

| RVA | Size | Retired row | Name used by the callers |
|---|---|---|---|
| 0x003AD260 | 32 | `?dup_003ad260@@YAXXZ` | `?rva003AD260@Rec003AD8B0@@QBE?AVAsciiString@@XZ` |
| 0x003AD290 | 32 | `dup_3ad290` | `?rva003AD290@Rec003AD8B0@@QBE?AVAsciiString@@XZ` |
| 0x003AD2C0 | 32 | `?dup_003ad2c0@@YAXXZ` | `?rva003AD2C0@Rec003AD8B0@@QBE?AVAsciiString@@XZ` |
| 0x003AD2F0 | 32 | `?dup_003ad2f0@@YAXXZ` | `?rva003AD2F0@Rec003AD8B0@@QBE?AVAsciiString@@XZ` |
| 0x003AD320 | 32 | `?dup_003ad320@@YAXXZ` | `?rva003AD320@Rec003AD8B0@@QBE?AVAsciiString@@XZ` |
| 0x003AD350 | 32 | `?dup_003ad350@@YAXXZ` | `?rva003AD350@Rec003AD8B0@@QBE?AVAsciiString@@XZ` |
| 0x003AC9F0 | 18 | `?dup_003ac9f0@@YAXXZ` | `?rva003AC9F0@Rec003AD8B0@@QBE?AURva003C1C50Coord@@XZ` |
| 0x003AD3B0 | 32 | `?dup_003ad3b0@@YAXXZ` | `?rva003AD3B0@Glo012F1024Item32@@QBE?AVAsciiString@@XZ` |
| 0x003AD3E0 | 32 | `?dup_003ad3e0@@YAXXZ` | `?rva003AD3E0@Glo012F1024Item32@@QBE?AVAsciiString@@XZ` |
| 0x003AD410 | 32 | `?dup_003ad410@@YAXXZ` | `?rva003AD410@Glo012F1024Item32@@QBE?AVAsciiString@@XZ` |
| 0x006196C0 | 32 | `?dup_006196c0@@YAXXZ` | `?rva006196C0@Rva00619C40Entry@@QAE?AVAsciiString@@XZ` |
| 0x006196F0 | 32 | `?dup_006196f0@@YAXXZ` | `?rva006196F0@Rva00619C40Entry@@QAE?AVAsciiString@@XZ` |
| 0x009A2FC0 | 27 | `?dup_009a2fc0@@YAXXZ` | `?bfmeAccept@BfmeSinkC@@QAEXPAVBfmeFlagTarget@@@Z` |
| 0x004C5790 | 26 | `?dup_004c5790@@YAXXZ` | `??1Rva00522E00RefPtr3C@@QAE@XZ` |
| 0x0051E6E0 | 26 | `?dup_0051e6e0@@YAXXZ` | `??1Rva00522E00RefPtr40@@QAE@XZ` |
| 0x00569D80 | 68 | `?dup_00569d80@@YAXXZ` | `?rva00569D80@@YAXXZ` |
| 0x002855E0 | 13 | `?dup_002855e0@@YAXXZ` | `?getActiveBattlePlan@Rva002855E0PlanUpdate@@QBE?AW4BattlePlanStatus@@XZ` |
| 0x00256C60 | 25 | `?dup_00256c60@@YAXXZ` | `??1ObjectHelper@@MAE@XZ` |
| 0x001C0E70 | 30 | `??_GObjectHelper@@UAEPAXI@Z` | `??_GObjectHelper@@MAEPAXI@Z` |

Inference: names holding an address stay address-derived, because nothing proves
the owning class. `ObjectHelper` is supported
by its constructor at 0x001C0DB0 and by the scalar deleting destructor at
0x001C0E70, which calls 0x00256C60. The body installs the UpdateModule tables and
tail calls the ObjectModule destructor, as an empty destructor of a class derived
from UpdateModule does.

Its access is protected, not public: `tools/ilt_oracle.py check` contradicts
`??1ObjectHelper@@UAE@XZ` and `??_GObjectHelper@@UAEPAXI@Z` at these addresses and
confirms the `MAE` spelling of both (p_false 7.2e-04 and 2.7e-03).
