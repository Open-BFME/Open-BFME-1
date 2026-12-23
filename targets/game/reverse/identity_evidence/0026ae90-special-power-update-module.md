# SpecialPowerUpdateModule's constructor at RVA 0x0026AE90

The body had three names: a `DefectorSpecialPowerModuleData` destructor on its byte dump, and two stand-in base constructors, `SiegeDeploySpecialPowerBase` and `WeaponModeSpecialPowerUpdateBase`, on the pins of its thunk at 0x0001DD40.

- It is a constructor. It returns with `ret 8`, passes both arguments to the ObjectModule constructor through ILT 0x000170E4, installs five vtables, clears the timer members and returns `this`.
- `DeflectSpecialPower` (0x0025A1B0), `SiegeDeployHordeSpecialPower` (0x00265B20), `SiegeDeploySpecialPower` (0x00266240) and `WeaponModeSpecialPowerUpdate` (0x002B2BD0) all call it first, as a base constructor.
- Zero Hour's `SpecialPowerUpdateModule` derives from `UpdateModule` and `SpecialPowerUpdateInterface`. This body runs UpdateModule's inline constructor and installs both interfaces, plus the special power module interface at +0x24.
- `tools/ilt_oracle.py check` answers CONFIRMED for `SpecialPowerUpdateModule` (p_false 3.26e-04, exact) and CONTRADICTED for `WeaponModeSpecialPowerUpdateBase`. It also confirms `SpecialPowerUpdateModule::startPowerRecharge` at 0x0026AE00, which this constructor calls.

pin-identity-override: ??0SpecialPowerUpdateModule@@QAE@PAVThing@@PBVModuleData@@@Z 0x0001DD40 caller=0x0025A1B0 DeflectSpecialPower's constructor calls it as its base constructor; the thunk table confirms the name and contradicts the stand-ins
