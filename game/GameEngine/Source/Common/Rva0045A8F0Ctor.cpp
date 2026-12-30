// cl: /O2 /Ob0 -Igame/GameEngine/Source/Common/System -Igame/Libraries/Source/WWVegas/WWLib -Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include

// Retail runs the 16-byte base constructor at 0x009A1A30 here (vptr
// 0x01141640 plus a zeroed word at +4), not the 9-byte vptr-only body the
// ledger carries as ??0Snapshot@@QAE@XZ. That 16-byte body IS
// SubsystemInterface::SubsystemInterface (ledger row ??0SubsystemInterface@@QAE@XZ
// @ 0x009A1A30, source game/GameEngine/Source/Common/System/SubsystemInterface.cpp),
// so the base is declared by the real header rather than by a TU-local
// address-derived stand-in: the call then mangles to the defining name.
// The base subobject is still eight bytes here -- a vptr plus the four-byte
// AsciiString m_name -- so the derived members keep their retail offsets.
#include "Lib/BaseType.h"
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@SnowManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@SnowManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?updateIniSettings@SnowManager@@UAEXXZ")() throw(...);

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	BFME_TABLE_BASE
	virtual void init() = 0;
	virtual bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual bool rva00067940(int);
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(int);
protected:
	void *m_name;
};

class Rva0045A8F0 : public SubsystemInterface
{
	int m_08;
	int m_0C;
	float m_10;
	int m_14;
	int m_18;
	int m_1C;
	int m_20;
	int m_24;
	int m_28;
	int m_2C;
	int m_30;
	int m_34;
	int m_38;
	char m_3C;
	char m_3D;
	int m_40;
	char m_44;
	int m_48;
	int m_4C;
	int m_50;
	int m_54;
	int m_58;
	int m_5C;
	int m_60;
	int m_64;

public:
	Rva0045A8F0();
	BFME_TABLE_SLOT( init, SubsystemInterface, "?init@SnowManager@@UAEXXZ" )
	BFME_TABLE_SLOT( reset, SubsystemInterface, "?reset@SnowManager@@UAEXXZ" )
	BFME_TABLE_SLOT( updateIniSettings, SubsystemInterface, "?updateIniSettings@SnowManager@@UAEXXZ" )
};

Rva0045A8F0::Rva0045A8F0()
{
	m_08 = 0;
	m_0C = 0;
	m_14 = 0;
	m_18 = 0;
	m_1C = 0;
	m_20 = 0;
	m_24 = 0;
	m_28 = 0;
	m_2C = 0;
	m_30 = 0;
	m_34 = 0;
	m_38 = 0;
	m_3D = 0;
	m_40 = 0;
	m_44 = 0;
	m_48 = 0;
	m_4C = 0;
	m_50 = 0;
	m_54 = 0;
	m_58 = 0;
	m_5C = 0;
	m_60 = 0;
	m_64 = 0;
	m_10 = 1.0f;
	m_3C = 1;
}
