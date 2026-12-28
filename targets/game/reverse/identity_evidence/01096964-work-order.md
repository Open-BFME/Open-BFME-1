# 0x01096964 is WorkOrder's table, and its six bodies are WorkOrder's

Baseline: `inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe`,
image base 0x00400000. Investigator: claude-opus-5-6, 2026-12-28.

## Old claims

All six were opaque placeholders that name no real class:

| Body | Old row | New row |
| --- | --- | --- |
| 0x001611A0 | `??0Rva001611A0@@QAE@XZ` | `??0WorkOrder@@QAE@XZ` |
| 0x00161070 | `?m@Gen_00161070@@QAEXXZ` | `??1WorkOrder@@UAE@XZ` |
| 0x001611F0 | `??_GGen_dtor_001611f0@@UAEPAXI@Z` | `??_GWorkOrder@@UAEPAXI@Z` |
| 0x001611D0 | `?noop@Rva001611D0@@QAEXXZ` | `?LoadPostProcess@WorkOrder@@MAEXXZ` |
| 0x001611E0 | `?name@Rva001611E0Named@@QBEPBDXZ` | `?GetSnapshotName@WorkOrder@@MAEPBDXZ` |
| 0x00161080 | `?bfmeSeed@Gen_00161080@@QAEXPAVBfmeSeedTarget@@@Z` | `?DoXfer@WorkOrder@@MAEXAAVXfer@@@Z` |

## Table

The constructor 0x001611A0 stores VA 0x01096964. Read from the retail image, that table
has four entries, followed by the string "WorkOrder":

| Slot | ILT entry | Body | `tools/ilt_oracle.py check` |
| --- | --- | --- | --- |
| 0 | 0x0002AA72 | 0x001611F0 | CONFIRMED `??_GWorkOrder@@UAEPAXI@Z` |
| 1 | 0x0002D8E4 | 0x001611D0 | CONFIRMED `?LoadPostProcess@WorkOrder@@MAEXXZ` |
| 2 | 0x00021152 | 0x001611E0 | CONFIRMED `?GetSnapshotName@WorkOrder@@MAEPBDXZ` |
| 3 | 0x00035D41 | 0x00161080 | CONFIRMED `?DoXfer@WorkOrder@@MAEXAAVXfer@@@Z` |

The public (`UAE`) spellings of slots 1 to 3 are all CONTRADICTED, so the access is retail's
too. The oracle also confirms `??0WorkOrder@@QAE@XZ` at 0x001611A0 and
`??1WorkOrder@@UAE@XZ` at 0x0004A9C1, the entry through which 0x001611F0 reaches 0x00161070.

## Bodies

GetSnapshotName returns the literal "WorkOrder". The constructor writes the fields of Zero
Hour's `WorkOrder` (AIPlayer.h): thing, factory, next and completed count zero, required
count one, and the resource-gatherer flag at +0x19 false, leaving the flag at +0x18 unset
as Zero Hour does. The destructor stores 0x01073744, Snapshot's table. DoXfer transfers
version 1, the template name, the factory id, both counts and both flags, the order of Zero
Hour's `WorkOrder::xfer`.

`game/GameEngine/Source/GameLogic/AI/WorkOrder.cpp` states the class once and compiles to
all six bodies byte for byte.
