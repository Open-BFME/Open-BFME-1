extern void *(*Rva008C5D70Alloc)(unsigned int bytes);
// Defining name at 0x00897300: void __cdecl bfmePush(BfmeItemDX *), defined in
// game/GameEngine/Source/Common/Bfme5FiftyFour.cpp.
class BfmeItemDX;
void __cdecl bfmePush(BfmeItemDX *item);

struct BfmeStringData3AF0
{
	unsigned short m_bfmeRefAAA;
};

// The shared empty EA string block at 0x012D5298 is one global, EA's
// EAStringC::StringDataC g_rva012D5298Empty (defined in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp).  MSVC mangles the type
// into a global's name, so the reference must carry that exact spelling; the
// TU-local BfmeStringData3AF0 view is only reached through a cast.
class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;
static __forceinline BfmeStringData3AF0 *localEmptyString1284() { return (BfmeStringData3AF0 *)&g_rva012D5298Empty; }

class BfmeBaseAAA
{
public:
	BfmeBaseAAA(unsigned int flags)
	{
		unsigned int value = m_flags & 0xffffffc0;
		value |= flags;
		value &= 0xb000803f;
		value |= 0x8000;
		m_flags = value;
	}

	virtual ~BfmeBaseAAA() {}

	unsigned int m_flags;
};

class Rva00891B80
{
	BfmeStringData3AF0 *m_block;

public:
	void release();
};

class BfmeStrAAA
{
	BfmeStringData3AF0 *m_block;

public:
	BfmeStrAAA()
	{
		m_block = localEmptyString1284();
		++localEmptyString1284()->m_bfmeRefAAA;
	}

	~BfmeStrAAA() { ((Rva00891B80 *)this)->release(); }
};

class BfmeArgAAA
{
public:
	virtual void bfmeNotifyAAA();
};

extern "C" void __identifier("?Update@Rva008C3EC0State@@QAEXXZ")() throw(...);
extern void __cdecl bfmeRemove(BfmeItemDX *item);
extern void (__cdecl *TheBfmeFree)(void *, unsigned int);

class AptCIH : public BfmeBaseAAA
{
public:
	AptCIH(int kind, unsigned int marker, int value);
	virtual ~AptCIH();
	virtual void bfmeLinked1284()
	{
		union { void (*symbol)(); void (AptCIH::*member)(); } call;
		call.symbol = &__identifier("?Update@Rva008C3EC0State@@QAEXXZ");
		(this->*call.member)();
	}

	void *operator new(unsigned int bytes)
	{
		char *raw = (char *)Rva008C5D70Alloc(bytes + 8);
		char *block = raw + 8;
		bfmePush((BfmeItemDX *)block);
		return block;
	}

	// The scalar deleting destructor unlinks the allocation and frees its eight-byte header.
	void operator delete(void *block, unsigned int bytes)
	{
		bfmeRemove((BfmeItemDX *)block);
		TheBfmeFree((char *)block - 8, bytes + 8);
	}

	int m_bfme08;
	BfmeStrAAA m_bfme0c;
	float m_bfme10;
	float m_bfme14;
	float m_bfme18;
	float m_bfme1c;
	float m_bfme20;
	float m_bfme24;
	float m_bfme28;
	float m_bfme2c;
	float m_bfme30;
	float m_bfme34;
	float m_bfme38;
	float m_bfme3c;
	float m_bfme40;
	float m_bfme44;
	void *m_bfme48;
	int m_bfme4c;
	unsigned int m_bfme50;
	void *m_bfme54;
	void *m_bfme58;
	int m_bfme5c;
	unsigned int m_bfme60;
};

// AptCIH::AptCIH (0x00892DA0) is defined in game/Libraries/Source/Apt/AptCIH.cpp.

class BfmeThingBE
{
public:
	BfmeThingBE();

private:
	AptCIH *m_nested;
};

BfmeThingBE::BfmeThingBE()
{
	m_nested = new AptCIH(0x1b, 0xbaadf00d, 0);
	m_nested->m_flags &= ~0x8000;
	m_nested->m_flags = (m_nested->m_flags & 0xffffc07f) | 0x40;
	m_nested->m_bfme08 = -1;
	m_nested->m_bfme58 = 0;
	m_nested->m_bfme54 = 0;
}
