// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// Verbatim Zero Hour Upgrade.cpp. The reference comment explains the gap in the
// stores: m_upgradeMask at +0x14 is deliberately left alone, so retail writes
// +0x18 and +0x1c and skips over it.
//
// getVetUpgradeName returns AsciiString by value, so the hidden result pointer
// is the first cdecl argument -- the lea pushed after the level, not a second
// parameter. The temporary is released immediately after the assignment, which
// is what the state variable stepping back to -1 marks.
//
// nameToKey takes const char*, and the conversion operator supplies retail's
// inline test: the data pointer plus eight, or the empty literal when null.
// NameKeyType is an enum, not an integer typedef. nameToKey mangles its return
// as ?AW4NameKeyType@@ and a typedef to unsigned int gives I instead, which
// leaves the call unresolved with a zero displacement.

#include "../../../../Libraries/Source/WWVegas/WWLib/string_base.h"
#include "../../GameLogic/ScriptEngine/game_logic_dispatch.h"

#include "../../../Include/Common/Enums/VeterancyLevel.h"




#include "../../../Include/Common/Enums/UpgradeType.h"





// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString
{
public:
	AsciiString(void);
	AsciiString(const AsciiString &other);
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

	// Retail calls StringBase<char>::set (0x00887C90) directly.
	__forceinline void assign(const AsciiString &other)
	{
		((StringBase<char> *)this)->set(*(const StringBase<char> *)&other);
	}

	operator const char *(void) const
	{
		return m_data ? m_data + 8 : "";
	}

	void clear(void)
	{
		reinterpret_cast<StringBase<char> *>(this)->clear();
	}

private:
	char *m_data;
};

AsciiString getVetUpgradeName(VeterancyLevel level);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/NameKeyGenerator.h


extern NameKeyGenerator *TheNameKeyGenerator;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Upgrade.h
class UpgradeTemplate
{
public:
	void friend_makeVeterancyUpgrade(VeterancyLevel v);

private:
	void *m_next;
	UpgradeType m_type;
	AsciiString m_name;
	NameKeyType m_nameKey;
	AsciiString m_displayNameLabel;
	int m_upgradeMask;
	float m_buildTime;
	float m_cost;
};

// ?friend_makeVeterancyUpgrade@UpgradeTemplate@@QAEXW4VeterancyLevel@@@Z
void UpgradeTemplate::friend_makeVeterancyUpgrade(VeterancyLevel v)
{
	m_type = UPGRADE_TYPE_OBJECT;
	m_name.assign(getVetUpgradeName(v));
	m_nameKey = TheNameKeyGenerator->nameToKey(m_name);
	m_displayNameLabel.clear();
	m_buildTime = 0.0f;
	m_cost = 0.0f;
}
