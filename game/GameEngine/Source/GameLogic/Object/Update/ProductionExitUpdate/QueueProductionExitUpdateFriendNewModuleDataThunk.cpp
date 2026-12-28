// cl: /DNDEBUG /MD /GX- /O2 /Ob2
// Field names come from retail's own INI field table joined to upstream's
// parse table on the key: retail supplies every offset, upstream only the
// word. The offsets were derived from this class's declaration sequence and
// type sizes, never read out of the old placeholder names.

// Open-BFME5: QueueProductionExitUpdate::friend_newModuleData
// Inline ModuleData ctor so the TU only exports the factory symbol.

class ModuleData;

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

#include "../../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/QueueProductionExitUpdate.h
class QueueProductionExitUpdateModuleData
{
public:
	QueueProductionExitUpdateModuleData()
	{
		m_unitCreatePoint = 0;
		m_b = 0;
		m_c = 0;
		m_naturalRallyPoint = 0;
		m_e = 0;
		m_f = 0;
		m_exitDelayData = 0;
		m_allowAirborneCreationData = 0;
		m_initialBurst = 0;
		m_j = 0;
		m_k = 0;
		m_l = 0;
	}
	virtual ~QueueProductionExitUpdateModuleData();
private:
	unsigned int m_pad;
	unsigned int m_unitCreatePoint;
	unsigned int m_b;
	unsigned int m_c;
	unsigned int m_naturalRallyPoint;
	unsigned int m_e;
	unsigned int m_f;
	unsigned int m_exitDelayData;
	unsigned char m_allowAirborneCreationData;
	unsigned char m_pad1;
	unsigned char m_pad2;
	unsigned char m_pad3;
	unsigned int m_initialBurst;
	unsigned int m_j;
	unsigned char m_k;
	unsigned char m_l;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( QueueProductionExitUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( QueueProductionExitUpdateModuleData )
};

class MultiIniFieldParse;

// Retail's module-data factories reach INI through initFromINIMultiProc
// (0x00852130), which takes the class's buildFieldParse proc; the
// FieldParse-table overload this TU used to name lives at 0x008520A0.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	void initFromINIMultiProc(void *what,
		void (__cdecl *buildFieldParse)(MultiIniFieldParse &));
};

// Retail passes the ILT thunk at 0x00010451 (?j_00010451@@YAXXZ, a gen_small
// row), which jumps to the field-parse forwarder at 0x00124190.
extern "C" void __cdecl __identifier("?j_00010451@@YAXXZ")(MultiIniFieldParse &parse);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/QueueProductionExitUpdate.h
class QueueProductionExitUpdate
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

// ?friend_newModuleData@QueueProductionExitUpdate@@SAPAVModuleData@@PAVINI@@@Z
ModuleData *QueueProductionExitUpdate::friend_newModuleData(INI *ini)
{
	QueueProductionExitUpdateModuleData *data = new QueueProductionExitUpdateModuleData;
	if (ini)
		ini->initFromINIMultiProc(data, &__identifier("?j_00010451@@YAXXZ"));
	return (ModuleData *)data;
}
