// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB
// stlport
// readable body of ?findMultiplayerColorDefinitionByName@MultiplayerSettings@@: game/GameEngine/Source/Common/MultiplayerSettings.cpp
// Open-BFME: MultiplayerSettings::findMultiplayerColorDefinitionByName, retail
// 0x0008E760, 275 bytes.
//
// The reference's body unchanged. As in the special power store's private
// lookup, the name comes back BY VALUE, so each turn builds a temporary in the
// caller's frame, compares it and destroys it -- which is what the SEH frame
// and most of the body are.
//
// The colour list is the reference's map: the tree header is at this+0x30, the
// walk starts at its leftmost node and ends on the header itself, and the value
// sits at node+0x14 behind the four node words and the key.

#define _DLL
#include <string.h>
#define _STLP_NO_EXCEPTIONS 1
#include <map>

#include "../../Include/Common/ScalarTypes.h"


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
template <typename T> class StringBase
{
private:
	StringBase(const StringBase &);

public:
	// Local view helper renamed so it does not emit a colliding COMDAT.
	Int compare_LocalView(const T *str, Int len) const
	{
		const Int myLen = m_data ? m_data->length : 0;
		const T *data = m_data ? &m_data->data[0] : (const T *)"";
		Int result = memcmp(data, str, myLen < len ? myLen : len);
		if (result != 0)
			return result;
		return myLen - len;
	}

	Int compare(const StringBase &str) const
	{
		const Int len = str.m_data ? str.m_data->length : 0;
		const T *data = str.m_data ? &str.m_data->data[0] : (const T *)"";
		return compare_LocalView(data, len);
	}

private:
	struct Header {
		int ref_count;
		unsigned short length;
		unsigned short capacity;
		T data[1];
	};

	Header *m_data;
private:
	void releaseBuffer(void);
	friend class AsciiString;
};

class AsciiString : public StringBase<char>
{
public:
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }
};

static bool operator==(const AsciiString &left, const AsciiString &right)
{
	return left.compare(right) == 0;
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/MultiplayerSettings.h
class MultiplayerColorDefinition
{
public:
	AsciiString getTooltipName(void) const;			// ILT 0x0002D830, returns by value

private:
	AsciiString m_tooltipName;
	unsigned char m_unmodelled_004[0x28];			// sizeof, for the map node only
};

AsciiString MultiplayerColorDefinition::getTooltipName(void) const
{
	return m_tooltipName;
}

typedef _STL::map<Int, MultiplayerColorDefinition> MultiplayerColorList;
typedef MultiplayerColorList::iterator MultiplayerColorIter;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/MultiplayerSettings.h
class MultiplayerSettings
{
public:
	MultiplayerColorDefinition *findMultiplayerColorDefinitionByName( AsciiString name );

private:
	unsigned char m_unmodelled_000[0x30];
	MultiplayerColorList m_colorList;			// this+0x30
};

MultiplayerColorDefinition * MultiplayerSettings::findMultiplayerColorDefinitionByName(AsciiString name)
{
	MultiplayerColorIter iter = m_colorList.begin();

	while (iter != m_colorList.end())
	{
		if (iter->second.getTooltipName() == name)
			return &(iter->second);

		++iter;
	}

	return 0;
}
