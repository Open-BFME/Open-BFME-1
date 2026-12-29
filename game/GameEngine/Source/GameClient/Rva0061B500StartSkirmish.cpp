// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#include "ascii_string.h"

extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
void keepK(const void *);

// The header-inline test, expanded in place by retail here.
template <> inline bool StringBase<char>::isEmpty() const { return m_data == 0 || m_data->length == 0; }

// 0x003B3950 returns the string through a hidden pointer under the ledger's
// BfmeRoomYC view; it carries one AsciiString.
class BfmeRoomYC : public AsciiString
{
};

class Glo012F1024Type
{
public:
	BfmeRoomYC Rva003B3950Room(void);
};

// Retail 0x12f1024: use the existing data owner; retain the local pointee view.
extern class LivingWorldCampaignManager *TheLivingWorldCampaignManager;

class Rva003B9100
{
public:
	bool contains(const AsciiString &name) const;
};

// The 0x24-byte record of 0x00619C40, as in Rva0061A0F0Dispatch.cpp.
struct Rva00619C40Entry
{
	AsciiString rva006196F0();
	char m_opaque00[0x18];
	unsigned char m_byte18;
	char m_opaque19[0xB];
};

struct Rva0061A0F0Vector
{
	Rva00619C40Entry *m_start;
	Rva00619C40Entry *m_finish;
	Rva00619C40Entry *m_endOfStorage;
	Rva00619C40Entry &operator[](short n) { return *(begin2() + n); }
	Rva00619C40Entry *begin2() { return m_start; }
	Rva00619C40Entry *at(short n) { return m_start + n; }
	const Rva00619C40Entry *begin() const { return m_start; }
	const Rva00619C40Entry *end() const { return m_finish; }
	int size() const { return m_finish - m_start; }
};

class GameInfo
{
public:
	void enterGame();
	virtual void reset();
private:
	unsigned char m_storage[0x54];
};

class Snapshot
{
public:
	virtual ~Snapshot();
};

class SinglePlayerSkirmishGameInfo : public GameInfo, public Snapshot
{
public:
	SinglePlayerSkirmishGameInfo();
private:
	unsigned char m_skirmishSlots[0x220];
};
extern void *g_Va012F7090;
#define TheSinglePlayerGame (*(SinglePlayerSkirmishGameInfo **)&g_Va012F7090)

typedef int (__cdecl *BigObfHook)(void *, void *, __int64);
struct BigObfSlot
{
	BigObfHook m_hook;
	BigObfHook m_alt;
	char m_pad[0x80];
	void *m_a;
	void *m_b;
};
extern BigObfSlot g_Slot012BD774;

class Obf00526C80
{
public:
	Obf00526C80(int *a, int *b);
	unsigned int m_bits[8];
};
extern "C" int __cdecl __identifier("?d_00525450@@YAXXZ")(int a, int b) throw(...);
#define Gen00525450 __identifier("?d_00525450@@YAXXZ")

struct ObfPair { void *a; void *b; };
__forceinline int obfCompare(int a, int b)
{
	if (g_Slot012BD774.m_hook) goto hot;
	if (g_Slot012BD774.m_alt)
	{
hot:
		ObfPair q;
		q.b = g_Slot012BD774.m_b;
		void *pa = g_Slot012BD774.m_a;
		BigObfHook hook = g_Slot012BD774.m_hook;
		Obf00526C80 state(&a, &b);
		if (0)
			keepK(&q); // emits nothing; keeps the pair in memory
		// Emits nothing; one more use of hook gives retail's register.
		if (hook)
			_ReadWriteBarrier();
		else
			_ReadWriteBarrier();
		return hook(pa, q.b, (__int64)(int)&state);
	}
	return Gen00525450(a, b);
}

int __cdecl Rva005277B0(int a, int b);
int __cdecl Rva005278B0(int a, int b);
int __cdecl Rva00527830(int a, int b);

inline int obfInit(int value) { return Rva005277B0(value, value); }
inline int obfValue(int value) { return (short)Rva005278B0(value, value); }

class Rva0061A0F0Owner
{
public:
	void rva0061A0F0();
	void rva0061B500(const AsciiString &name);
	char m_opaque00[0x9C];
	Rva0061A0F0Vector m_entries;
};

// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?rva00619C40@@YGXPAURva00619C40Entry@@HABVAsciiString@@@Z")() throw(...);
typedef void (Rva0061A0F0Owner::*Rva00619C40Fn)(Rva00619C40Entry *, int, const AsciiString &);
static __forceinline Rva00619C40Fn rva00619C40Body()
{
	union { void (*symbol)(); Rva00619C40Fn member; } body;
	body.symbol = &__identifier("?rva00619C40@@YGXPAURva00619C40Entry@@HABVAsciiString@@@Z");
	return body.member;
}

void Rva0061A0F0Owner::rva0061B500(const AsciiString &name)
{
	if (TheSinglePlayerGame)
		delete TheSinglePlayerGame;
	TheSinglePlayerGame = 0;
	if (m_entries.size() == 0)
		return;
	TheSinglePlayerGame = new SinglePlayerSkirmishGameInfo;
	TheSinglePlayerGame->enterGame();

	int index = 1;
	bool foundOther = false;
	bool foundOwn = false;
	bool searching = true;
	for (int i = Rva005277B0(0, 0); searching && obfCompare(i, obfInit((short)m_entries.size())) != 0x66DE9C79; i = Rva00527830(i, (int)0xE4CD9C42))
	{
		if (m_entries[obfValue(i)].m_byte18)
		{
			if (name.isEmpty())
				(this->*rva00619C40Body())(&m_entries[obfValue(i)], 0, m_entries[obfValue(i)].rva006196F0());
			else
				(this->*rva00619C40Body())(m_entries.at(obfValue(i)), 0, name);
			foundOwn = true;
		}
		else if (((Rva003B9100 *)&m_entries[obfValue(i)])->contains(((Glo012F1024Type *)TheLivingWorldCampaignManager)->Rva003B3950Room()))
		{
			(this->*rva00619C40Body())(&m_entries[obfValue(i)], index, m_entries[obfValue(i)].rva006196F0());
			++index;
			foundOther = true;
		}
	}
	if (!foundOther)
		rva0061A0F0();
	if (!foundOwn)
	{
		BfmeRoomYC room = ((Glo012F1024Type *)TheLivingWorldCampaignManager)->Rva003B3950Room();
		if (room.getLength() == 0)
			room.format(AsciiString("NoActNameFound"));
	}
}
