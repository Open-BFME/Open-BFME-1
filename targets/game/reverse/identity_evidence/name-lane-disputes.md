# Names the naming lane landed and a review disputed

- `game/GameEngine/Source/GameNetwork/V2FeslArrayBlocks.cpp|member||m_value0c`: `m_name` back to `m_value0c`. The file only constructs and destroys these members; nothing in the code shows they hold a name or a locale. Two models shared a guess from the file name.
- `game/GameEngine/Source/GameNetwork/V2FeslArrayBlocks.cpp|member||m_value14`: `m_locale` back to `m_value14`. The file only constructs and destroys these members; nothing in the code shows they hold a name or a locale. Two models shared a guess from the file name.
- `game/GameEngine/Source/Common/BfmeConv1838.cpp|function|BfmeHolderXB@|bfmeOnXB`: `DoXfer` back to `bfmeOnXB`. The body marks the item, then adds and links it into the holder's base; nothing is serialized, which DoXfer means in SAGE. Fable and Grok likely both read the placeholder's XB suffix as Xfer.
- `game/GameEngine/Source/Common/S3FlagPairRefreshes.cpp|member||m_bfmeFirst`: `m_version` back to `m_bfmeFirst`. Matched Xfer::operator==(Version&) at RVA 0x009d6430 serializes byte +1 and compares it against the earliest supported byte +0. XferVersionTransfer.cpp records both comparisons and their retail error strings. The first byte is a lower compatibility bound, so m_version gives it the wrong role.
- `game/GameEngine/Source/GameLogic/Object/Behavior/BezierProjectileBehaviorModuleDataCtorThunk.cpp|member||m_value84`: `m_flightPathAdjustDistPerSecond` back to `m_value84`. Retail FlightPathAdjustDistPerSecond at table RVA 0x00ca2140 uses the velocity parser. Matched BezierProjectileBehavior_update.cpp clamps movement once per frame using +0x84. Zero Hour DumbProjectileBehavior.cpp maps the same INI key through parseVelocityReal to m_flightPathAdjustDistPerFrame, proving the stored member is per-frame rather than per-second.

## AptCIH deallocation at 0x00892ED0

The naming check paired the MSVC keyword __identifier in
BfmeThingBEConstructor.cpp with bfmeRemove. This is a source comparison
finding. No proposed name or vote is involved. The removed declaration
spelled the existing sized operator delete at 0x00891650. Its 34 bytes
call bfmeRemove at 0x00897330 through the relocation at +7 and load
TheBfmeFree at VA 0x01337830 through +25. Both ledger names predate
this edit. The constructor unit now emits those same bytes and relocations
for its sized deallocator. The two functions are distinct.

The retail AptCIH table at VA 0x01135DB0 points from slot 13 to
0x00892ED0. Its 42 bytes call the complete destructor at 0x008C4270
through +4, call bfmeRemove through +17 and load TheBfmeFree through
+29. Merely declaring the complete destructor removed an implicit
67-byte body but still left a 32-byte deleting destructor calling
0x00891650. The explicit two operations reproduce all 42 bytes and
three relocations in BfmeThingBEConstructor.cpp, HeaderedDeleteDestructors.cpp
and Rva008C4270HeaderedDeletingDtor.cpp. The latter owns the 154-byte
complete destructor. See also 00892da0-aptcih-constructor.md.

## Shader texture table at VA 0x012F9D28

HeightMapRender.cpp used TextureHandle for the element type of
g_bfmeTableDU. The existing [datum evidence](00ef9d28-pointer-global.md)
identifies the eight BfmeHandleCX elements defined in
Rva00C6C520StaticInit.cpp. The initializer at 0x00C6C520 supplies
count eight and stride four. The registered cleanup at 0x00C70A20
calls the element destructor through ILT 0x00030652. No object in
the game link provides the derived TextureHandle array spelling.

Both types remain in HeightMapRender.cpp. Assignment belongs to the
owning base handle as in VectorClassBfmeHandleCXResize.cpp. The
60-byte setter at 0x006D25E0 and the 3395-byte draw at 0x006D3480
keep their code and now reference the verified table at all five
relocations. The nine draw calls go through ILT 0x0003F427. The
water shader uses the same setter. No function or class was renamed.
