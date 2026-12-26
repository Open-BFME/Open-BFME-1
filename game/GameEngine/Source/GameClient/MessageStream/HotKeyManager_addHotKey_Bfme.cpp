// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringbaseascii /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /D_STLP_USE_STATIC_LIB
// stlport

// Keep node allocator access at retail's private spelling before exposing map internals.
#include <stl/_alloc.h>
#define private public
#define protected public
#include <map>
#undef protected
#undef private
#include "Common/AsciiString.h"

// Retail inlines ~AsciiString at every scope exit and calls
// StringBase<char>::releaseBuffer (0x00887940) directly, never the
// 0x0005EE90 jmp body the out-of-line declaration would bind to.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

class GameWindow;

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();

private:
	int m_name;
};

class HotKeyAsciiStringLess
{
public:
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};

namespace _STL
{
template <> struct less<AsciiString> : public HotKeyAsciiStringLess
{
};
}

class HotKey
{
public:
	__forceinline HotKey()
	{
		m_win = NULL;
		m_key.clear();
	}

	GameWindow *m_win;
	AsciiString m_key;
};

class HotKeyManager : public SubsystemInterface
{
public:
	void addHotKey(GameWindow *win, const AsciiString &key, bool commandKey);

private:
	_STL::map<AsciiString, HotKey> m_hotKeys;
	_STL::map<AsciiString, HotKey> m_commandKeys;
};

// ?addHotKey@HotKeyManager@@QAEXPAVGameWindow@@ABVAsciiString@@_N@Z
void HotKeyManager::addHotKey(GameWindow *win, const AsciiString &key, bool commandKey)
{
	_STL::map<AsciiString, HotKey> &keys = commandKey ? m_commandKeys : m_hotKeys;
	AsciiString lowerKey = key;
	lowerKey.toLower();
	if (keys._M_t._M_find(lowerKey) != keys._M_t._M_header._M_data)
	{
		lowerKey.toUpper();
		if (keys._M_t._M_find(lowerKey) != keys._M_t._M_header._M_data)
			return;
	}
	HotKey hotKey;
	hotKey.m_key.set(lowerKey);
	hotKey.m_win = win;
	HotKey &storedHotKey = keys[lowerKey];
	storedHotKey.m_win = hotKey.m_win;
	AsciiString *storedKey = &storedHotKey.m_key;
	storedKey->set(hotKey.m_key);
}
