# 0x001D88C0: the decorated name reallyCreate is contradicted

The body is Zero Hour's `GenericObjectCreationNugget::reallyCreate` with BFME's additions: the same
statement order, the GenericDebris static, the shipped ObjectCreationList.cpp literal with its line
numbers, and the parsed nugget fields. BFME's version returns `vector<Object *>` by value, and BFME 2
matches its own copy at 0x001F1634 under the name reallyCreate.

`tools/ilt_oracle.py check` contradicts
`?reallyCreate@GenericObjectCreationNugget@@QBE?AV?$vector@PAVObject@@V?$allocator@PAVObject@@@_STL@@@_STL@@PBUCoord3D@@PBVMatrix3D@@MPBVObject@@I@Z`
at 0x001D88C0 (p_false 1.96e-04). 1,400 spellings were tried: seven method names, two owner classes,
ten access and const combinations, two element types and five argument lists. None fits.

So the role is known and the BFME 1 decorated name is not. The row keeps the address-derived method
name `rva001D88C0`, and the source comment records the Zero Hour name.

## The vector<Object *> copy constructor

The four `return objects` copies call 0x00025B2B, whose body is 0x001D9540. The thunk table confirms
`??0?$vector@PAVObject@@V?$allocator@PAVObject@@@_STL@@@_STL@@QAE@ABV01@@Z` there (p_false 5.22e-04) and
contradicts it at 0x000494AE / 0x00753C60 (p_false 1.44e-03), where an older pin had placed it for the
list insert at 0x00754E70. That body copies four-byte trivial elements of an unproven type, so its pin
and source now use the opaque element `Element00754E70`.

The same name also sat on the 76-byte body at 0x00135A10, emitted by Player.cpp. The table contradicts it
there too (p_false 7.83e-04, thunk 0x00032E89), and no direct call reaches that body, so its element type
is unproven. The row stays with Player.cpp under an address name and records the emitted symbol.
