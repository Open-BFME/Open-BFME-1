// cl: /DNDEBUG /MD /EHsc
// readable body of ?getStaticGameLODIndex@GameLODManager@@QAEHVAsciiString@@@Z: game/GameEngine/Source/Common/GameLOD.cpp

#include "../../Include/Common/ScalarTypes.h"

extern "C" __declspec(dllimport) int __cdecl _memicmp(
	const void *left, const void *right, unsigned count);
extern "C" unsigned __cdecl strlen(const char *text);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

// Retail inlines this wrapper into StringBase<char> directly; declare just the
// StringBase<char> members it reaches (see build/whatif/wrapfix.py).
template <class T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;
public:
	void set(const StringBase<T> &other);
private:
	void releaseBuffer();
};
class AsciiString
{
public:
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

	Int compareNoCaseLocal(const char *other) const
	{
		Int otherLength = other ? strlen(other) : 0;
		Int thisLength;
		const char *thisText;
		if (m_data)
		{
			thisLength = m_data->length;
			thisText = m_data->text;
		}
		else
		{
			thisLength = 0;
			thisText = "";
		}

		Int count = thisLength < otherLength ? thisLength : otherLength;
		Int comparison = _memicmp(thisText, other, count);
		if (comparison != 0)
			return comparison;
		return thisLength - otherLength;
	}

private:
	struct Data
	{
		Int references;
		unsigned short length;
		unsigned short reserved;
		char text[1];
	};
	Data *m_data;
};

extern const char *StaticGameLODNames[6];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameLOD.h
class GameLODManager
{
public:
	Int getStaticGameLODIndex(AsciiString name);
};

// ?getStaticGameLODIndex@GameLODManager@@QAEHVAsciiString@@@Z
Int GameLODManager::getStaticGameLODIndex(AsciiString name)
{
	for (Int i = 0; i < 6; ++i)
	{
		if (name.compareNoCaseLocal(StaticGameLODNames[i]) == 0)
			return i;
	}
	return -1;
}
