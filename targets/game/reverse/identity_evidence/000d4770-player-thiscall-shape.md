# 0x000D4770 takes the owning Player in ECX

The ledger spelled the body `__stdcall`
(`?rva000D4770InterfaceDispatch@@YGXPAVThing@@PAVObject@@@Z`). The body reads
both operands from the stack, ends in `ret 8` and never reads ECX, so its bytes
are equally those of a member function that ignores `this`.

The caller settles it: FoundationAIUpdate 0x002BA390 loads the owning Player
into ECX, pushes two Objects and calls ILT 0x0003AA8F, which jumps here. The
pin for that call is `?rva000D4770@Player@@QAEXPAVObject@@0@Z`
(symbols.csv). The method name stays address-derived; only the receiver is
claimed. Zero Hour's `Player::onStructureCreated` fits the shape but is not
asserted.
