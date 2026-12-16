# 0x0009F7A0 is SkirmishPreferences::~SkirmishPreferences

Facts from BFME 1 retail evidence:

- symbols.csv pins `??1SkirmishPreferences@@UAE@XZ` to ILT 0x00046B82, the
  call target the Skirmish start callback uses to destroy its
  SkirmishPreferences; the ILT's `jmp` lands on 0x0009F7A0. A second pin on
  the body itself records the vtable evidence.
- The body stores vtable 0x010806B0 first. The constructor 0x0009F850 (matched
  `??0SkirmishPreferences@@`, the Zero Hour ctor that loads "Skirmish.ini"
  plus BFME's "UserNames" parser) installs the same table, and slot 0 of the
  table is ILT 0x000481EE -> 0x0009FA30, the matched
  `??_GSkirmishPreferences@@UAEPAXI@Z`. dir32_addresses.csv already records
  `??_7SkirmishPreferences@@6B@` at 0x010806B0.
- It then destroys the list at +0x14 (BFME's user-name list) and runs the base
  destructor through ILT 0x0003F25B (UserPreferences).

Retired placeholder: `??1Gen_0009F7A0@@UAE@XZ` (Bfme5ListMemberDtors.cpp).
SkirmishGameOptionsMenu.cpp's Zero Hour empty destructor (present-unmatched),
the wrong copy link queue row ??1SkirmishPreferences@@UAE@XZ named, is
removed.
