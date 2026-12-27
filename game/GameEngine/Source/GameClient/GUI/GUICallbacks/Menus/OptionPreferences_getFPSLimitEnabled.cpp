// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c- /Igame/Libraries/Source/WWVegas/WWLib
// Lift the OptionPreferences::getFPSLimitEnabled naked dump to clean C++.
//
// Same three steps as the rest of the boolean preferences family: build the
// key, look it up, compare the mapped string. What is new here is the default:
// where the earlier getters returned a literal, these fall back to a field of
// TheWritableGlobalData when the key is absent, so the missing-key branch is a
// global read rather than a constant.
//
// The key lives in its own scope so it is destroyed after the lookup and before
// the end() comparison, which is the order retail uses.
//
// Retail pins the layout: the map is at this+0x04 and its first word is the end
// sentinel, the mapped AsciiString is at node+0x14, str() inlines to
// "m_data ? m_data+8 : empty", and the default reads TheWritableGlobalData+0x1E.
//
// _strcmpi goes through the IAT so the comparison is a call; the neg/sbb/inc tail is MSVC's 8-bit == 0.
//
// /EHs-c- because the build default only clears the /EHc half, and the key's
// destructor would otherwise pull in an SEH prologue retail does not have.

extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char *, const char *);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiStringData
{
public:
	unsigned char m_unreconstructed_00[8];
	char m_chars[1];									///< retail this+0x08
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "ascii_string.h"

struct PreferenceNode
{
	unsigned char m_unreconstructed_00[0x14];
	AsciiString m_value;								///< retail this+0x14
};

// Retail lookup ILT 0x0000AEAC reaches the ledger tree body at 0x00080600.
extern "C" void __identifier("??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@URva00080600Value@@URva00080600KeyOfValue@@U?$less@VAsciiString@@@_STL@@V?$allocator@URva00080600Value@@@5@@_STL@@ABEPAU?$_Rb_tree_node@URva00080600Value@@@1@ABVAsciiString@@@Z")();

class PreferenceMap
{
public:
	__forceinline PreferenceNode *find(const AsciiString &key) const
	{
		typedef PreferenceNode *(PreferenceMap::*Find)(const AsciiString &) const;
		union { void (*fn)(); Find call; } lookup = { __identifier("??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@URva00080600Value@@URva00080600KeyOfValue@@U?$less@VAsciiString@@@_STL@@V?$allocator@URva00080600Value@@@5@@_STL@@ABEPAU?$_Rb_tree_node@URva00080600Value@@@1@ABVAsciiString@@@Z") };
		return (this->*lookup.call)(key);
	}
	PreferenceNode *end(void) const { return m_end; }

private:
	PreferenceNode *m_end;								///< retail this+0x00
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GlobalData.h
class GlobalData
{
public:
	unsigned char m_unreconstructed_00[0x1E];
	bool m_useFpsLimit;					///< retail this+0x1E
	unsigned char m_unreconstructed_1F[0x70 - 0x1F];
	bool m_buildingOcclusionEnabled;					///< retail this+0x70
};

extern GlobalData *TheWritableGlobalData;				///< retail [0x012ED5C8]

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UserPreferences.h
class OptionPreferences
{
public:
	bool getFPSLimitEnabled(void);
	bool getBuildingOcclusionEnabled(void);

private:
	unsigned char m_unreconstructed_00[4];
	PreferenceMap m_prefs;								///< retail this+0x04
};

// ?getFPSLimitEnabled@OptionPreferences@@QAE_NXZ
bool OptionPreferences::getFPSLimitEnabled(void)
{
	PreferenceNode *it;
	{
		AsciiString key("FPSLimit");
		it = m_prefs.find(key);
	}

	if (it == m_prefs.end())
		return TheWritableGlobalData->m_useFpsLimit;

	if (_strcmpi(it->m_value.str(), "yes") == 0)
	{
		return true;
	}
	return false;
}

// ?getBuildingOcclusionEnabled@OptionPreferences@@QAE_NXZ
bool OptionPreferences::getBuildingOcclusionEnabled(void)
{
	PreferenceNode *it;
	{
		AsciiString key("BuildingOcclusion");
		it = m_prefs.find(key);
	}

	if (it == m_prefs.end())
		return TheWritableGlobalData->m_buildingOcclusionEnabled;

	if (_strcmpi(it->m_value.str(), "yes") == 0)
	{
		return true;
	}
	return false;
}
