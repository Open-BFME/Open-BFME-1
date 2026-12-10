# 0x002B53E0 is DeployStyleAIUpdate's protected destructor

`game/GameEngine/Source/GameLogic/Object/Update/AIUpdate/DeployStyleAIUpdateDestructorRva002B53E0.cpp`
matched retail 0x002B53E0 (113 B) as a private Open-BFME5 view named
`DeployStyleAIUpdateRva002B53E0`, an address-derived placeholder. Retail
evidence says the class is `DeployStyleAIUpdate`, and the ledger row name is
corrected accordingly.

## BFME 1 target evidence

1. The body stores five vftable addresses into `this`. Those five virtual
   addresses are the ones `targets/game/reverse/dir32_addresses.csv` records for
   `DeployStyleAIUpdate`, and for no other class:

   | store | VA | recorded name |
   |-------|----|---------------|
   | +0x00 | 0x010C64B0 | `??_7DeployStyleAIUpdate@@6BDeployStyleAIUpdateBase@@@` |
   | +0x0C | 0x010C63E8 | `??_7DeployStyleAIUpdate@@6BDeployStyleAIUpdateIface1@@@` |
   | +0x10 | 0x010C63DC | `??_7DeployStyleAIUpdate@@6BDeployStyleAIUpdateIface2@@@` |
   | +0x20 | 0x010C63D8 | `??_7DeployStyleAIUpdate@@6BDeployStyleAIUpdateIface3@@@` |
   | +0x24 | 0x010C63BC | `??_7DeployStyleAIUpdate@@6BDeployStyleAIUpdateIface4@@@` |

   The record's primary-table spelling (0x010C64B0) also names the intermediate
   level `DeployStyleAIUpdateBase`, which is why this unit now reaches
   `AIUpdateInterface` through that empty level: the level changes no member
   offset and no call, only the emitted table name.
2. The rest of the class is already matched in this tree from the same EA
   subsystem: `??0DeployStyleAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z` at
   0x002B5510, `?getClassMemoryPool@DeployStyleAIUpdate@@CAPAVMemoryPool@@XZ` at
   0x002B5470, `?update@DeployStyleAIUpdate@@UAE?AW4UpdateSleepTime@@XZ` at
   0x002B5CC0, `?aiDoCommand@DeployStyleAIUpdate@@UAEXPBUAICommandParms@@@Z` at
   0x002B5600 and `?setMyState@DeployStyleAIUpdate@@AAEXW4DeployStateTypes@@@Z`
   at 0x002B5800. 0x002B53E0 sits between the class's memory-pool glue and its
   constructor in `.text`, which is where a virtual destructor body is emitted.
3. The base-destructor call routes through ILT 0x0001C774 to
   `??1AIUpdateInterface@@UAE@XZ` (0x0027EF60, already matched), so
   `AIUpdateInterface` is the destructing base.

## Decoration

`tools/ilt_oracle.py check` gives exactly one decoration for this address:

    python3 tools/ilt_oracle.py check '??1DeployStyleAIUpdate@@MAE@XZ' 0x002B53E0
    CONFIRMED  p_false=2.61e-04  (exact)

while `??1DeployStyleAIUpdate@@QAE@XZ`, `??1DeployStyleAIUpdate@@UAE@XZ`,
`??_GDeployStyleAIUpdate@@UAEPAXI@Z` and `??_EDeployStyleAIUpdate@@UAEPAXI@Z`
are all CONTRADICTED. The destructor is protected and virtual.

## What is not claimed

No member, offset, bracing family or vtable slot changes: the 113 bytes and
their extent are unchanged, and only the class spelling and the destructor's
access in the COFF symbol table follow retail's identity. The four interface
bases keep their single pure virtual each: they exist to give the derived class
one secondary table per base, and pure slots fill with `_purecall`, so no
symbol is referenced. The `0x340` member keeps its own destructor.
