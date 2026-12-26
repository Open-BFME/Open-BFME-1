# 0x00347A50 and 0x003491E0 are ScriptEngine's vector<NamedReveal> bodies

Facts from BFME 1 retail:

- ILT slot 0x0002EC58 (5-byte jmp) reaches body 0x00347A50 (270 B). symbols.csv
  pins that slot as ?_M_insert_overflow@?$vector@UNamedReveal@@... ("Open-BFME5
  ILT; the grow path of the same push_back").
- The slot's live callers: 0x349215 inside the push_back body 0x003491E0 (62 B),
  0x34A8EF inside the matched ScriptEngine::DoXfer (0x00349B80), and 0x34F0B1
  inside the matched ScriptEngine::createNamedMapReveal (0x0034EF80).
  createNamedMapReveal appends a NamedReveal to m_namedReveals, the
  vector<NamedReveal> at ScriptEngine+0x175F8 (layout proven in
  ScriptEngineNamedMapReveal.cpp); DoXfer xfers the same member.
- The element stride is 0x10, equal to sizeof(NamedReveal) (three AsciiString
  plus float at +0x00/+0x04/+0x08/+0x0C).
- ea_evidence.csv places 0x00347A50 in
  GameEngine/Source/GameLogic/ScriptEngine/ScriptEngine.cpp (retail-run).
- The element copy these bodies call goes through ILT 0x000350A3, whose body
  0x0033B980 is an SEH forwarder into ILT 0x00040930, pinned as
  ??0NamedReveal@@QAE@ABU0@@Z (NamedReveal's copy constructor, body 0x0033A640).
  ilt_oracle CONFIRMS ??$_Construct@UNamedReveal@@U1@@_STL@@YAXPAUNamedReveal@@ABU1@@Z
  at 0x000350A3 (exact, p_false=7.83e-04). The slot's only other callers are two
  unreferenced walk bodies (0x0033BAB0/0x0033BAF0, no call sites in .text).
- The clear call goes through ILT 0x00013043, reaching the clear body 0x00344240
  (81 B). ilt_oracle CONFIRMS ?_M_clear@?$vector@UNamedReveal@@... at 0x00013043
  (exact, p_false=4.57e-04).

Byte verification (this checkout, master 054e1920a7):

- game/GameEngine/Source/GameLogic/ScriptEngine/ScriptEngineNamedMapReveal.cpp
  emits COMDAT copies of ?_M_insert_overflow@?$vector@UNamedReveal@@... (270 B),
  ?push_back@?$vector@UNamedReveal@@... (62 B) and
  ?_M_clear@?$vector@UNamedReveal@@... (81 B) that byte-match retail at
  0x00347A50, 0x003491E0 and 0x00344240, with every relocation landing on the
  ILT slots above (masked-reloc comparison; operator new 0x00881F30 and
  __node_alloc::_M_allocate 0x0082E540 also verified).

Why the previous spelling was retired:

- The row at 0x00347A50 carried the generator placeholder element
  Gen_t_003491e0_p16cd from
  game/Libraries/Source/WWVegas/WWLib/Rva00347A50VectorInsertOverflow.cpp. That
  TU's copy collided with game/gen_small/tgrid_111.cpp's non-retail copy of the
  same COMDAT name, which comes first in link order, so the link kept the wrong
  body (link_check: "the definition the link keeps is not retail's", 269 bytes
  unlinked; queue rank 176). The placeholder also contradicted the body's proven
  identity, so the commit hook refused every replacement name except the real
  one (pin_consistency row-on-other-identity).
- An address-derived replacement element (Rva003491E0Element) was tried and
  refused by the same check: the body already carries the NamedReveal identity
  through the ILT pin, and the matched callers above prove that identity, so an
  opaque name would misrecord it.
- The WWLib TU is removed: ScriptEngineNamedMapReveal.cpp already emits
  retail's bodies under the real names, and ea_evidence.csv places the body in
  ScriptEngine.cpp. ScriptEngineDoXfer.cpp still emits its own non-retail
  332 B copy of the same COMDAT name; that pre-existing blocker on that TU is
  unchanged by this correction.
