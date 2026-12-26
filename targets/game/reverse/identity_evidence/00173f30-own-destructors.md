# `0x00173F30` and six more: each class owns its destructor

Seven destructors were filed under address-derived or wrongly qualified names
while each class's deleting destructor was already matched under the real name.
Each table is the one the class's matched constructor stores; slot 0 is the
deleting destructor, whose only call reaches the destructor through an ILT
thunk. `tools/ilt_oracle.py` confirms every name at its address.

| Destructor | Address | Deleting destructor | Thunk |
|---|---|---|---|
| `AIBackAwayAndCowerState` | `0x00173F30` | `0x0017F540` | `0x000061CC` |
| `ScoreKeeper` | `0x000E9A40` | `0x000E9FE0` | `0x0002CD7C` |
| `AODCrushCollideModuleData` | `0x00215DF0` | `0x00215DC0` | `0x0000FC31` |
| `EvacuateDamageModuleData` | `0x00250DF0` | `0x00250DC0` | `0x00004BD8` |
| `CloudBreakSpecialPowerModuleData` | `0x00259320` | `0x002592F0` | `0x0001F76C` |
| `TaintSpecialPowerModuleData` | `0x0026B8E0` | `0x0026B8B0` | `0x0000A187` |
| `WorkerAIUpdate` (protected, not public) | `0x002C7A80` | `0x002C8340` | `0x0003EFBD` |

The four `ModuleData` destructors store no table of their own. That is what an
implicit destructor does, so they are implicit again and compile exactly from
their base class and one string or handle member.

`0x0097A512` was pinned as `PredictiveLODOptimizerClass::Add_Object`. It is a
branch inside the function at `0x0097A360`, not a function start, and no
matched body refers to the pin.
