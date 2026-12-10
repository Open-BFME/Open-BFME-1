# 0x0057EDB0 BfmeAptScreenSkirmish slot 5 (`rva0057EDB0`)

Row: `?d_0057edb0@@YAXXZ` (gen dump, 514 B) ->
`?rva0057EDB0@BfmeAptScreenSkirmish@@UAEHXZ` in
`game/GameEngine/Source/GameClient/GUI/GUICallbacks/Apt/AptSkirmish.cpp`.

## BFME 1 target evidence (retail 1.03 image)

- Vtable VA 0x0110B030, slot 5 (+0x14) = 0x00423533, an ILT `jmp` to
  0x0057EDB0. The only `.text` references to that table are the matched
  BfmeAptScreenSkirmish constructor 0x0057DA50 (+0x58) and destructor
  0x00579480 (+0x21), so the body is that class's slot-5 virtual.
- The body re-dispatches through its own slot: `jmp dword ptr [reg+0x14]`
  after storing mode 5 (+0xF3) and mode 6 (+0x12A), i.e. `return
  this->slot5();`.
- Extent: last `ret` at +0x201, then two pad bytes and a 10-entry jump table
  at +0x204 (VA 0x0097EFB4) for modes 1..10, so 514 B of code as in the
  ledger. Mode 1 -> +0x33, 5 -> +0xF6, 6 -> +0x12D, 8 -> +0x1DE,
  10 -> +0x159, 2/3/4/7/9 -> +0x1EF.
- Returns int: every exit is `mov eax,1` or the slot-5 tail call.
- Fields read: +0x250 (movie handle passed to the Apt dispatcher), +0x25C
  (setup panel; +0x26C byte set when +0x409 is set), +0x3AC (preferences
  predicate ILT 0x00017AF8), +0x400 (mode), +0x409 (pending flag), +0x42C
  (text entry passed to slot 44 of TheWindowManager and to
  GadgetTextEntrySetText). +0x42C is +0x08 of the 16-byte member the
  constructor builds at +0x424 with the argument 10 (`field424(10)` in
  AptSkirmishConstructor.cpp).
- Callees, all through ILT thunks; the source calls each body by its
  functions.csv name so the unit still links (the ILT pins
  `unidentified_00017AF8@SkirmishPreferences` and
  `unidentified_00015235@WindowManager` satisfy the byte gate but nothing
  defines them): ILT 0x00017AF8 -> 0x0009ED10 (`m@Gen_0009ed10`, bool,
  on +0x3AC), 0x00030643 -> 0x0057A470 (`_bfme_updateProfileDisplay`),
  0x0000C874 -> 0x0047E5B0 (GadgetTextEntrySetText), 0x00888400
  (StringBase<unsigned short> copy for the by-value TheEmptyString
  argument), 0x00015235 -> 0x004675F0 (`bfmeBuildAN@BfmeLevelAN`, the eight
  dword Apt dispatcher on 0x012F19E8), 0x0000AD21 -> 0x0052AD00
  (`flushPendingUpdates@SkirmishScreenState`), 0x00025F2C -> 0x0057BE50
  (`rva0057BE50@BfmeAptScreenSkirmish`, called directly; it is in no
  vtable), 0x00040E7B -> 0x005792A0 (`_bfme_refresh`, bool), 0x00031327 ->
  0x00527930 (`rva00527930@MpGameSetup`, bool, one argument), 0x00049251 ->
  0x0057ED70 (`bfmeForward@Gen_0057ED70`).
- Strings pushed: "PopUpPersona" 0x0110B34C, "OpenDefault" 0x0110B548,
  "CloseMain" 0x0110B53C, "ButtonReset" 0x0110B52C.

## Donor evidence (lead, not proof)

`inputs/reference/bfme2-rebuild` @ 2d1a75fbbfef,
`src/Code/GameEngine/Source/GameClient/Gui/GUICallbacks/Apt/AptSkirmish.cpp:387`,
`?OnUpdateData@AptSkirmish@@UAEHXZ` (BFME 2 0x00522290, 327 B, printed body):
same pending-flag prologue, `switch (m_state)` over the same mode numbers,
the CloseMain/ButtonReset split on `m_setup.OnHostStartGame(false)`, the
self re-dispatch (`return invokeCallback();`, GameWindow slot 5) and the
trailing `m_setup.OnUpdate(); return 1;`. BFME 1 adds the mode-1 profile
check (BFME 2 moved it to mode 5) and the mode-8 call. The donor's
`AptWindowLink` (target at +0x08) matches the +0x424 member above.
`ea_evidence.csv` also labels 0x0057EDB0 `AptSkirmish::OnUpdateData`
(direct WB2 route). Both are BFME 2 names, so the method keeps the
address-derived name; the class name is the ledger's existing one.

## Compiler note

The four dispatcher calls and the two slot-5 tail calls only take retail's
scratch registers when the text entry reaches GadgetTextEntrySetText through
an inline accessor (one rotation step, docs/shape_levers.md "Scratch
registers rotate"); a direct member read leaves 39 bytes (the 2026-10-29
bank). The accessor is inlined at both call sites; the object still
carries its unreferenced 4-byte COMDAT
`?getTarget@Rva0057EDB0WindowLink@@QBEPAVGameWindow@@XZ`
(`mov eax,[ecx+8]` / `ret`, referenced only by its own `.debug$F` record),
which no row and no call uses. Measured with probe.py in the file's
own flags: 514/514 exact modulo relocations, and
RankProgress00579990::write in the same TU stays exact.
