# Gen_ctor_004b02a0 / Gen_dtor_004b05d0 are one class

The placeholder classes `Gen_ctor_004b02a0` (constructor `??0Gen_ctor_004b02a0@@QAE@XZ`, 0x004B02A0, Gen_ctor_004b02a0.cpp) and `Gen_dtor_004b05d0` (destructor `??1Gen_dtor_004b05d0@@UAE@XZ`, 0x004B0350; scalar deleting destructor `??_GGen_dtor_004b05d0@@UAEPAXI@Z`, 0x004B05D0) name the same retail class.

Evidence: the retail constructor stores vftable 0x010FD1CC at +0x2A (`mov dword ptr [esi], 0x10fd1cc`), and `dir32_addresses.csv` records both `??_7Gen_ctor_004b02a0@@6B@` and `??_7Gen_dtor_004b05d0@@6B@` at that VA. Slot 0 of 0x010FD1CC is ILT 0x0000FADD, the deleting destructor row 0x004B05D0. Both sources give the same layout (base with vfptr and an int at +0x04, AsciiString at +0x08) and the same button-flash role (constructor calls Create/ShowButtonFlash on the Flash%d name, destructor calls DeleteButtonFlash on it).

Repair: the destructor rows take the constructor's class name, so the constructor TU's vftable (`??_GGen_ctor_004b02a0` -> `??1Gen_ctor_004b02a0@@UAE@XZ`) resolves to the matched destructor body (link queue #200, previously unresolved). Both names are placeholders; no descriptive name is lost.

Refutation: a second retail vftable for either row, or a constructor at a different address storing 0x010FD1CC under another class.
