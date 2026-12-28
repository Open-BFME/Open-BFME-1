// readable body of ?setControlBarOverride@GameLogic@@QAEXABVAsciiString@@HPBVCommandButton@@@Z: game/GameEngine/Source/GameLogic/System/GameLogic.cpp
#include <string.h>

class CommandButton;

extern "C" const char __identifier("?g_bfmeEmptyAscii@@3QBDB");
#define g_NAMEKEY_empty_string __identifier("?g_bfmeEmptyAscii@@3QBDB")

struct BfmeAsciiStringBuffer
{
	char header[8];
	char data[1];
};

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
	StringBase(const T *text);
	void releaseBuffer();
};
class AsciiString
{
public:
	AsciiString(const char *text)
	{
		((StringBase<char> *)this)->StringBase<char>::StringBase(text);
	}
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

	const char *str() const
	{
		return buffer != 0 ? buffer->data : &g_NAMEKEY_empty_string;
	}

private:
	BfmeAsciiStringBuffer *buffer;
};

// j_00008170 (game/gen_small/thunks_003.cpp) -> 0x00390750
// (game/Libraries/Source/WWVegas/WWLib/RvaHashIndexAsciiString.cpp).
extern void j_00008170();

class ControlBarOverrideMapABI
{
public:
	__forceinline const CommandButton *&findOrInsert(const AsciiString &key)
	{
		typedef const CommandButton *&(ControlBarOverrideMapABI::*Fn)(const AsciiString &);
		union { void (*raw)(); Fn call; } target = { j_00008170 };
		return (this->*target.call)(key);
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
private:
	char pad[0x20];
	ControlBarOverrideMapABI controlBarOverrides;

public:
	void setControlBarOverride(const AsciiString &commandSetName, int slot,
		const CommandButton *commandButton);
};

void GameLogic::setControlBarOverride(const AsciiString &commandSetName, int slot,
	const CommandButton *commandButton)
{
	char buffer[256];
	buffer[0] = '0' + slot;
	strcpy(&buffer[1], commandSetName.str());
	AsciiString key(buffer);
	controlBarOverrides.findOrInsert(key) = commandButton;
}
