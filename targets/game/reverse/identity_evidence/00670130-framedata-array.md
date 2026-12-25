# FrameData array callbacks

FrameDataManager::FrameDataManager (RVA 0x00670410) supplies its array
constructor iterator with the element count, stride 0x14, constructor
VA 0x0041266B and destructor VA 0x004308D2 at 0x00670461..0x00670474.
The manager destructor passes the same destructor and stride at
0x00670585..0x0067058E. Both callback addresses are already recorded
under FrameData in dir32_addresses.csv.

* ILT 0x0001266B jumps to 0x00670130 (23 bytes), previously
  `??0Rva00670130@@QAE@XZ`. The real name is `??0FrameData@@QAE@XZ`.
  It writes zero to the command list at +8, zero to the command count
  at +4, -1 to the frame command count at +0, and zero to the two
  failure fields at +12 and +16, in that order. It returns this.
* ILT 0x000308D2 jumps to 0x00670150 (25 bytes), previously
  `?release@Rva00670150@@QAEXXZ`. The real name is `??1FrameData@@QAE@XZ`.
  It tests the list at +8, calls its virtual deleting destructor with
  flag 1 and clears the pointer only in the non-null branch.

The layout and both callback types agree with the existing BFME 1
GameNetwork/FrameData.h shim. The ILT oracle confirms both decorated
names at slots 14254 and 38953 using the actual callback RVAs above.
A private compile in the same FrameData.cpp context reproduced both
old byte sequences exactly with no relocations.

The manager destructor calls ILT 0x0003BB6F at 0x00670565. It reaches
FrameData::reset at 0x00670220, a five-byte forwarder. The distinct
manager init loop at 0x006705DA calls ILT 0x00022340 directly to
FrameData::init at 0x00670170. Only the destructor needs the reset
relocation. The constructor, init loop and 102 destructor bytes remain
unchanged.

Open-BFME-2 e2e99959 Code/GameEngine/Source/GameNetwork/FrameData.cpp
and BFME2-Rebuild 79181872 src/Code/GameEngine/Source/GameNetwork/FrameData.cpp
identify the same nonvirtual callbacks for 20-byte elements. The first
donor records the same store order and guarded list deletion. The rebuild
uses a different store order. BFME 2 sizes (20 and 29 bytes) and its
manager's init spelling do not transfer to BFME 1.
