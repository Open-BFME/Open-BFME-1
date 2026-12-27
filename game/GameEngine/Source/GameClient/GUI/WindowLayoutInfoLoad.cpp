// cl: /O2 /DNDEBUG /MD /EHsc
// Retail 0x00487870 is WindowLayoutInfo::load, with a 234-byte body.
// The caller at 0x004889A0 constructs WindowLayoutInfo through 0x004888A0, then uses this body to choose the .apt or window-script loader.

#include "../../../Include/Common/ScalarTypes.h"

extern "C" __declspec(dllimport) int __cdecl _strcmpi(
	const char *left, const char *right);

template <typename T>
class StringBase
{
	friend class AsciiString;
	friend class WindowLayoutInfo;

public:
	StringBase() {}

	struct Data
	{
		int m_refCount;
		unsigned short m_length;
		unsigned short m_capacity;
		T m_text[1];
	};

	Data *m_data;

	void set(const StringBase<T> &other);

	private:
	StringBase(const StringBase<T> &other);
	~StringBase() { releaseBuffer(); }
	void releaseBuffer();
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() {}
	AsciiString &operator=(const AsciiString &other)
	{
		((StringBase<char> *)this)->set(*(const StringBase<char> *)&other);
		return *this;
	}

	bool isEmpty() const
	{
		return m_data == 0 || m_data->m_length == 0;
	}
};

class WindowLayoutInfo;
class GameWindow;

class GameWindowManager
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02();
	virtual void slot03(); virtual void slot04(); virtual void slot05();
	virtual void slot06(); virtual void slot07(); virtual void slot08();
	virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14();
	virtual void slot15(); virtual void slot16(); virtual void slot17();
	virtual void slot18(); virtual void slot19(); virtual void slot20();
	virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25();
	virtual GameWindow *winCreateFromScript(
		StringBase<char> filename, WindowLayoutInfo *info, void *extra);
};

// The TU-local stand-in class stays empty: the loader it used to declare is
// reached through the retail ILT thunk at 0x000429A6, not through a member.
class BfmeAptManager
{
};

// Retail ILT thunk for the 0x0046A870 loader body; called as a member below.
extern "C" void __identifier("?createMainWindow@Rva0046A870Manager@@QAEPAVGameWindow@@ABVAsciiString@@PAVWindowLayoutInfo@@@Z")() throw(...);

class WindowManager;

// The retail global at 0x012F19E8; this TU views it through BfmeAptManager.
// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A
// (data_rows.csv, GUI/WindowManager.cpp); g_theWindowManager was only a pin.
extern WindowManager *g_rva012F19E8WindowManager;
#define g_theWindowManager g_rva012F19E8WindowManager

static inline BfmeAptManager *localAptManager(void)
{
	return (BfmeAptManager *)g_theWindowManager;
}

extern GameWindowManager *TheWindowManager;

class WindowLayoutInfo
{
public:
	Bool load(AsciiString filename);

	unsigned char m_prefix[0x24];
	AsciiString m_filename;
};

Bool WindowLayoutInfo::load(AsciiString filename)
{
	if (filename.isEmpty())
		return false;

	const unsigned short length = filename.m_data->m_length;
	const char *extension = filename.m_data->m_text;
	const char *begin = extension;
	const char *end = begin + length;
	void *result;

	// j_000429a6 is a 5-byte ILT thunk; go through it as the member it stands
	// in for so the thiscall and the reused argument slots come out the same.
	typedef void *(BfmeAptManager::*LoadLayoutFn)(AsciiString *, WindowLayoutInfo *);
	union
	{
		void (*thunk)();
		LoadLayoutFn loadLayout;
	} aptLoader = { __identifier("?createMainWindow@Rva0046A870Manager@@QAEPAVGameWindow@@ABVAsciiString@@PAVWindowLayoutInfo@@@Z") };

	while (extension != end)
	{
		if (*extension == '.')
		{
			if (_strcmpi(extension, ".apt") == 0)
				result = (localAptManager()->*aptLoader.loadLayout)(&filename, this);
			else
				result = TheWindowManager->winCreateFromScript(
					*(StringBase<char> *)&filename, this, 0);
			goto checked;
		}
		++extension;
	}
	result = TheWindowManager->winCreateFromScript(
		*(StringBase<char> *)&filename, this, 0);

checked:
	if (result == 0)
		return false;

	m_filename = filename;
	return true;
}
