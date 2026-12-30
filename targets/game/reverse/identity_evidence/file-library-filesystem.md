# FileSystem unit, and the names tied to it

Path: BFME 1's WorldBuilder (workshop-vanilla-1.03) holds the string
Z:\LOTR\Code\Libraries\Source\file\FileSystem.cpp. Retail keeps the unit in one block,
0x009C85B0..0x009C8E50.

## Identities

| RVA | Name | Basis (retail) |
| --- | --- | --- |
| 0x0006C100 | GameEngine::createFileSystem | GameEngine::init (0x00079060) calls table slot +0x50 and stores the result in TheFileSystem (VA 0x0134CB48). That slot holds 0x0006C100 in GameEngine's table and in Win32GameEngine's. It allocates 4 bytes and runs 0x009C85B0. |
| 0x006BADB0 | W3DGameLogic::createGhostObjectManager | Slot of the table at VA 0x0111CA5C (??_7W3DGameLogic, SubsystemInterface) between createTerrainLogic and createBuffLogic. It allocates 0x14 bytes and runs W3DGhostObjectManager's constructor 0x006BC8C0. Zero Hour's W3DGameLogic.h declares the same function there. Its old name was GameEngine::createFileSystem. |
| 0x009C8BB0 | FileSystem::getFileListInDirectory | Lists over TheLocalFileSystem and TheArchiveFileSystem as Zero Hour's method does; the pin of that name was already here. `this` is unused, so the old __stdcall name gave the same bytes. |

## Blocked: FileSystem's constructor and destructors

0x009C85B0 (constructor), 0x009C85C0 (destructor) and 0x009C8740 (deleting destructor)
install the one-slot table at VA 0x011439F8, whose slot 0 is 0x009C8740. createFileSystem
runs 0x009C85B0 on TheFileSystem's object, so they are FileSystem's.

dir32_addresses.csv records ??_7FileSystem@@6B@ at 0x0109DF10. That table is installed by
0x001B7D70, which the ledger names ??0FileSystem@@QAE@XZ. GameEngine::init allocates 0x14
bytes, runs 0x001B7D70 and passes the object to initSubsystem with the name
"TheLocomotorStore" and the global VA 0x012EF504 (TheLocomotorStore), and slot 4 of the
table is the matched LocomotorStore::reset (0x001B7160). It is LocomotorStore's table.

??_7LocomotorStore@@6B@ is recorded at 0x01110104, ImageCollection's table: 0x005D30E0
installs it and GameClient::init runs that on TheMappedImageCollection.

Both records need an owner-approved Dir32-Operator-Correction
(targets/game/reverse/dir32_operator_corrections.txt). `retire` cannot do it, because both
class names stay in use. Until then the three bodies and 0x001B7D70 keep their rows.

Donors reviewed: Zero Hour GeneralsMD FileSystem.cpp and W3DGameLogic.h;
bfme2-rebuild d4b755ce6 (Libraries/Source/file/FileSystem.cpp).
