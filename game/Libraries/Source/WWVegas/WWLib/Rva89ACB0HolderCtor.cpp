// ??0Rva89ACB0Holder@@QAE@PAVBfmeHeld99CB0@@@Z
// cl: /DNDEBUG /MD /EHsc

// 0x0089CC70, this destructor, is the jump that the row j_0089cc70 owns.
#pragma comment(linker, "/alternatename:??1Rva0089C860State@@QAE@XZ=??1Q3EhMember0089C900@@QAE@XZ")
// 0x0089C860 is the one body of this constructor; its row names it initialize().
#pragma comment(linker, "/alternatename:??0Rva0089C860State@@QAE@H@Z=?initialize@Rva0089C860State@@QAEPAV1@H@Z")
extern "C" void __identifier("?m@Gen_00122d40@@QAEXXZ")() throw(...);
class Rva0089C860State
{
public:
	Rva0089C860State(int value);
	~Rva0089C860State();

private:
	int m_value;
	int m_first;
	int m_second;
	int m_third;
};

class BfmeHeld99CB0
{
public:
	virtual void addref();
};

class __declspec(novtable) BfmeBase99CB0
{
public:
	__forceinline BfmeBase99CB0()
	{
		unsigned int flags = m_flags;
		flags &= 0xb000801c;
		flags |= 0x0000801c;
		m_flags = flags;
	}

	__forceinline virtual ~BfmeBase99CB0() { union { void (*raw)(); void (BfmeBase99CB0::*call)(); } u; u.raw = __identifier("?m@Gen_00122d40@@QAEXXZ"); (this->*u.call)(); }

protected:
	unsigned int m_flags;
};

class Rva89ACB0Holder : public BfmeBase99CB0
{
public:
	Rva89ACB0Holder(BfmeHeld99CB0 *held);
	virtual ~Rva89ACB0Holder();

private:
	Rva0089C860State m_state;
	BfmeHeld99CB0 *m_held;
};

Rva89ACB0Holder::Rva89ACB0Holder(BfmeHeld99CB0 *held) :
	m_state(8)
{
	m_held = held;
	if (held)
		held->addref();
}
