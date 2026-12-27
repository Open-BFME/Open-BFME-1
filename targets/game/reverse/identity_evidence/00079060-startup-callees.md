# Startup: the bodies WinMain and GameEngine::init reach

GameEngine::init (0x00079060) calls these addresses, through retail's ILT, right
before it registers the result under the subsystem name shown. Its own evidence
is in 00079060-gameengine-init.md.

| Address | Size | Registered as | What the body does |
|---|---|---|---|
| 0x005B6A80 | 25 | TheMetaMap | SubsystemInterface constructor, vftable 0x0110F024 (`??_7MetaMap@@6B@`), +8 = 0 |
| 0x0039C160 | 29 | TheLightPointSystem | SubsystemInterface constructor, vftable 0x010EBDD4 (`??_7Gen_0039C6D0@@6B@`), three zero vector fields at +8 |
| 0x003785E0 | 43 | TheCaveSystem | SubsystemInterface and Snapshot bases, vftables 0x010EA230 and 0x010EA21C (`??_7Gen_00378650@@6B...`), three zero vector fields at +0xC |
| 0x009A1E10 | 16 | TheSubsystemList | four zero dwords: Zero Hour's empty vector and null Xfer |
| 0x009C87A0 | 184 | (init on TheFileSystem) | builds TheLocalFileSystem and TheArchiveFileSystem and initialises both, as Zero Hour's FileSystem::init does |

The old rows named the first two and the fourth after unrelated classes whose
constructors compile to the same shape (`?dup_...`). The vftable each body stores
rules those classes out. The LightPointSystem and
CaveSystem destructors, which own the same vftables, are already matched under
the classes Gen_0039C6D0 and Gen_00378650, so the vftables keep those names.

0x012ED270 is the buffer WinMain copies lpCmdLine into and then splits. The next
object retail references is 0x012ED4D8, so the span is 0x268 bytes. 0x012ED51C is
the first-frame time GameEngine::execute writes once. 0x0134C6C4 is
TheSubsystemLegend, which GameEngine::init passes to initSubsystem by that name.
