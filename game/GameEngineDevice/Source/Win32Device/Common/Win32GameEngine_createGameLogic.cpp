// cl: /DNDEBUG /MD /EHsc

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?DoXfer@GameLogic@@MAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?Rva00383040Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?createBuffLogic@W3DGameLogic@@MAEPAVBuffLogic@@XZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?createTerrainLogic@GameLogic@@EAEPAVTerrainLogic@@XZ")() throw(...);
extern "C" void __identifier("?createGhostObjectManager@W3DGameLogic@@MAEPAVGhostObjectManager@@XZ")() throw(...);
extern "C" void __identifier("?reset@GameLogic@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@Rva0038DA10GameLogic@@UAEXH@Z")() throw(...);

// BFME's Win32GameEngine factory. The canonical implementation returns a
// W3DGameLogic; the retail allocation size and two derived vtable stores also
// distinguish that concrete type from the GameLogic base.
class Xfer;
class TerrainLogic;
class GhostObjectManager;

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	int m_name;
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table2Slot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void table2Slot04() = 0;
	virtual void table2Slot05() = 0;
	BFME_TABLE_SLOT( table2Slot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class Snapshot
{
public:
	Snapshot();
	~Snapshot();
protected:
	virtual void crc(Xfer *) = 0;
	virtual void xfer(Xfer *) = 0;
	virtual void loadPostProcess() = 0;
public:
	BFME_TABLE_BASE
	virtual void tableSlot03() = 0;
};

class GameLogic : public SubsystemInterface, public Snapshot
{
public:
	GameLogic();
	virtual ~GameLogic();
	virtual void init();
protected:
	virtual void crc(Xfer *);
	virtual void xfer(Xfer *);
	virtual void loadPostProcess();
	virtual void createTerrainLogic();
	virtual void createGhostObjectManager();
	char m_tail[0x294 - sizeof(SubsystemInterface) - sizeof(Snapshot)];
};

class W3DGameLogic : public GameLogic
{
protected:
	BFME_TABLE_SLOT( createTerrainLogic, SubsystemInterface, "?createTerrainLogic@GameLogic@@EAEPAVTerrainLogic@@XZ" )
	BFME_TABLE_SLOT( createGhostObjectManager, SubsystemInterface, "?createGhostObjectManager@W3DGameLogic@@MAEPAVGhostObjectManager@@XZ" )
public:
	BFME_TABLE_SLOT( tableSlot03, Snapshot, "?DoXfer@GameLogic@@MAEXAAVXfer@@@Z" )
	BFME_TABLE_SLOT( table2Slot04, SubsystemInterface, "?reset@GameLogic@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot05, SubsystemInterface, "?Rva00383040Noop@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot08, SubsystemInterface, "?update@Rva0038DA10GameLogic@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot11, SubsystemInterface, "?createBuffLogic@W3DGameLogic@@MAEPAVBuffLogic@@XZ" )
};

class Win32GameEngine
{
protected:
	virtual GameLogic *createGameLogic();
};

// ?createGameLogic@Win32GameEngine@@MAEPAVGameLogic@@XZ
GameLogic *Win32GameEngine::createGameLogic()
{
	return new W3DGameLogic;
}
