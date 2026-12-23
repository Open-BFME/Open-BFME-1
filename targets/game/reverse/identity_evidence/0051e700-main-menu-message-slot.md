# 0x0051E700: the main menu's message handler has no recorded member name

The bank draft `targets/game/reverse/attempts/0x0051e700.cpp` called the body
`?input@AptMainMenu@@UAEHIII@Z`. The landed row is
`?rva0051E700@BfmeAptScreenMainMenu@@UAEHHHH@Z`.

- The class: the body is slot 1 of the vtable 0x011061C4 through ILT
  0x000060A0. The matched constructor `??0BfmeAptScreenMainMenu@@QAE@PAX@Z`
  (0x0051F3A0) installs that vtable, and the matched slots 5 and 6
  (`?rva0051D700@BfmeAptScreenMainMenu@@QAEHXZ`, 0x0051D700) use the same class
  name. The draft's `AptMainMenu` stays in the landed file as the ledgered
  receiver of `?BattleSchool@AptMainMenu@@QAEXPAX@Z` (0x0051DE00).
- The member: `python3 tools/ilt_oracle.py check '?input@AptMainMenu@@UAEHIII@Z'
  0x0051E700` answers CONTRADICTED (p_false 2.61e-04), so retail's incremental
  link table order refutes `input`. No export, string or matched caller names
  the member, and Open-BFME-2 keeps its counterpart at an address name too
  (`AptMainMenu::rva00514950`). The address name is therefore the honest one.
