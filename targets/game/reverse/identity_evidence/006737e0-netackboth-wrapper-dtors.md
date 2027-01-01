# NetAckBothCommandMsg and NetWrapperCommandMsg destructor ownership

The complete NetAckBothCommandMsg destructor at RVA 0x006737E0 belongs to
the derived class. The old ledger row used the base destructor as its object
symbol. That let the pooled header view supply a relocation to
`??_7MemoryPoolObject@@6B@`. The seven retail bytes are
`C7 01 0C A2 11 01 C3`. They restore the NetCommandMsg table at VA 0x0111A20C.
The wrapper destructor ends with the same base table store at offset 32.
Its relocation is at offset 34. Its data pointer at +0x1C agrees with the
stores in the constructor at 0x00673DD0.

| Class | Constructor RVA | Table VA | Slot zero ILT | Deleting destructor | Call ILT | Complete destructor |
| --- | --- | --- | --- | --- | --- | --- |
| NetAckBothCommandMsg | 0x00673740, 0x006737A0 | 0x0111A488 | 0x0003570B | 0x00674490 | 0x0002F702 | 0x006737E0 |
| NetWrapperCommandMsg | 0x00673DD0 | 0x0111A550 | 0x000341AD | 0x00674670 | 0x00035C6F | 0x00673E20 |

Using the ledger RVAs directly, `ilt_oracle.oracle().check` confirms all
four public derived destructor names. It contradicts
`??1NetCommandMsg@@UAE@XZ` at 0x006737E0. The earlier account of an ICF alias
in `00673e20-netwrappercommandmsg-public-dtor.md` followed the old object
binding. The retail constructor, slot and call chain resolve that ambiguity.
Both deleting destructors call global delete at 0x00881EB0.

The constructor unit already models the unpooled base. Its constructors
emit the deleting destructors. Removing the extra forced copy also eliminates
the competing acknowledgment destructor that called the base by name.
With the existing VC7.1 /MD /EHsc flags, the wrapper destructor gained an
exception frame in a private compile until the global delete declaration
included `throw()`, as in ConnectionManagerLifecycle.cpp. That restored
the 40-byte body and the correct final table reference.

WorldBuilder VA 0x011E3E4B corroborates NetCommandMsg.cpp. The wrapper in
Open-BFME-2 e2e99959 `Code/GameEngine/Source/GameNetwork/NetCommandMsgCtor.cpp`
also frees data at +0x1C. BFME2-Rebuild d4b755ce
`src/Code/GameEngine/Source/GameNetwork/NetCommandMsg.cpp` describes both
message classes. Their allocation conventions, access and shared destructor
addresses cannot determine the BFME 1 bindings. The BFME 1 evidence above
determines the four rows.
