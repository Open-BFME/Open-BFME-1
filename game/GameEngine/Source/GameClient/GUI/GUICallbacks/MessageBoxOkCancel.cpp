// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Retail 0x004C6880, 313 bytes, ILT 0x000159FB: MessageBoxOkCancel, named by its
// byte-true caller GSMessageBoxOkCancel (0x00627D80). The same builder as
// MessageBoxYesNo.cpp with button mode 1 and the second pair-holder
// instantiation (Rva004C5D20 / Rva004C64E0 / Bfme5RefPairValE).

#include "unicode_string.h"

// Retail inlines ~UnicodeString: temporaries are released by a direct call to
// StringBase<unsigned short>::releaseBuffer (0x008881D0), not the ??1UnicodeString stub.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

class GameWindow;
typedef void (*GameWinMsgBoxFunc)(void);

struct FunctorSlot
{
	FunctorSlot(void (*callback)()) : m_callback(callback) {}
	void (*m_callback)();
};

class Open2Counted
{
public:
	Open2Counted() : m_refs(0) {}
	virtual ~Open2Counted();
	int m_refs;
};

class Rva010FDFACFunctorSlotWrapper : public Open2Counted
{
public:
	Rva010FDFACFunctorSlotWrapper(const FunctorSlot &slot) : m_callback(slot.m_callback) {}
	virtual ~Rva010FDFACFunctorSlotWrapper();
	virtual void invoke();
	void (*m_callback)();
};

class Open2Handle
{
public:
	Open2Handle(const FunctorSlot &slot) : m_held(new Rva010FDFACFunctorSlotWrapper(slot))
	{
		if(m_held != 0)
			++m_held->m_refs;
	}

	Open2Handle(const Open2Handle &other) : m_held(other.m_held)
	{
		if(m_held != 0)
			++m_held->m_refs;
	}

	~Open2Handle()
	{
		if(m_held != 0 && --m_held->m_refs <= 0)
			delete m_held;
	}

	Open2Counted *m_held;
};

class Bfme5RefCounted
{
public:
	virtual ~Bfme5RefCounted();
	int m_refs;
};

class Bfme5RefPtr
{
public:
	Bfme5RefPtr(const Bfme5RefPtr &other) : m_ptr(other.m_ptr)
	{
		if(m_ptr)
			++m_ptr->m_refs;
	}

	Bfme5RefCounted *m_ptr;
};

struct Bfme5RefPairValE
{
	Bfme5RefPtr m_a;
	Bfme5RefPtr m_b;
	~Bfme5RefPairValE();
};

class Rva004C5D20 : public Bfme5RefPairValE
{
public:
	Rva004C5D20(Open2Handle first, Open2Handle second);
};

class Rva004C64E0
{
public:
	Rva004C64E0(Bfme5RefPairValE value);
	Rva004C64E0(const Rva004C64E0 &other) throw() : m_bfmeNode(other.m_bfmeNode)
	{
		if(m_bfmeNode)
			++((Open2Counted *)m_bfmeNode)->m_refs;
	}
	~Rva004C64E0();
	void *m_bfmeNode;
};
extern "C" void __identifier("?bfmeSendZB@@YAXPAX00VBfmeTagZB@@@Z")() throw(...);
extern "C" void __identifier("?Rva004C5480Empty@@YAXXZ")() throw(...);
#define dispatch008C5480 __identifier("?Rva004C5480Empty@@YAXXZ")

#pragma warning(disable : 4716)

// ?MessageBoxOkCancel@@YAPAVGameWindow@@VUnicodeString@@0P6AXXZ1@Z
GameWindow *MessageBoxOkCancel(UnicodeString title, UnicodeString body,
	GameWinMsgBoxFunc okCallback, GameWinMsgBoxFunc cancelCallback)
{
	if(okCallback == 0)
		okCallback = dispatch008C5480;
	if(cancelCallback == 0)
		cancelCallback = dispatch008C5480;
	((void (__cdecl *)(int, const UnicodeString &, const UnicodeString &, Rva004C64E0))__identifier("?bfmeSendZB@@YAXPAX00VBfmeTagZB@@@Z"))(
		1, title, body, Rva004C5D20(FunctorSlot(okCallback), FunctorSlot(cancelCallback)));
}
