// ?findSkirmishSide@Player@@QAE_NPAH@Z

#include <string.h>

#pragma intrinsic(memcmp)

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// Retail calls StringBase<char>::releaseBuffer 0x00887940 for this destructor.
#pragma comment(linker, "/alternatename:??1BfmeStringPresenceValue@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// ILT 0x0002FF6D leads to Dict::getAsciiString at 0x00068580.

#include "../../../Include/Common/NameKeyType.h"

class StaticNameKey
{
public:
	NameKeyType key() const;
};

class Dict
{
private:
	char m_data[0x14];

public:
	AsciiString getAsciiString(NameKeyType key, bool *exists) const;
};

extern const StaticNameKey TheKey_playerName;

struct BfmeSkirmishSide
{
	char m_prefix[4];
	Dict m_dict;
};

class BfmeSidesList
{
public:
	char m_prefix[0x32c];
	int m_numSkirmishSides;
	BfmeSkirmishSide m_skirmishSides[1];

	BfmeSkirmishSide *getSkirmishSideInfo(int index)
	{
		if (index >= 0 && index < m_numSkirmishSides)
			return &m_skirmishSides[index];
		return 0;
	}
};

class SidesList;
extern SidesList *TheSidesList;

class Player
{
public:
	Bool findSkirmishSide(int *index);

private:
	char m_prefix[0x1c];
	AsciiString m_playerName;
};

// ?findSkirmishSide@Player@@QAE_NPAH@Z
Bool Player::findSkirmishSide(int *index)
{
	int count = ((BfmeSidesList *)TheSidesList)->m_numSkirmishSides;
	*index = 0;
	for (int i = 0; i < count; ++i)
	{
		AsciiString playerName =
			((BfmeSidesList *)TheSidesList)->getSkirmishSideInfo(i)->m_dict.getAsciiString(
				TheKey_playerName.key(), 0);
		if (playerName.compare(m_playerName) == 0)
		{
			*index = i;
			return true;
		}
	}
	return false;
}
