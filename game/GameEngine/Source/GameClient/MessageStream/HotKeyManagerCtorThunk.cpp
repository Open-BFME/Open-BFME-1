// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport

// Base then two maps, and the body is empty -- everything here is member
// construction.
//
// Each map allocates one 0x1c node and wires it as its own header: colour byte
// zeroed, parent null, left and right pointing back at the node. Twenty-eight
// bytes is sixteen of node header plus a twelve-byte value, which fixes the
// mapped type at eight bytes beside a four-byte key.
//
// The unwind states count up, 0 before the first map and 1 before the second,
// which is the base followed by two destructible members.
#include <map>

#include "ascii_string.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva005B3840Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?clear@Rva005B3850Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?init@HotKeyManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/HotKey.h
struct HotKey
{
	void *m_a;
	void *m_b;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	SubsystemInterface();

	virtual ~SubsystemInterface();

private:
	int m_name;
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/HotKey.h
class HotKeyManager : public SubsystemInterface
{
public:
	HotKeyManager();

private:
	std::map<AsciiString, HotKey> m_hotKeys;
	std::map<AsciiString, HotKey> m_commandKeys;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?clear@Rva005B3850Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?init@HotKeyManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?Rva005B3840Noop@@YAXXZ" )
};

// ??0HotKeyManager@@QAE@XZ
HotKeyManager::HotKeyManager()
{
}
