// Open-BFME5 conversions.

// Matched at 0x00898300 in game/Libraries/Source/EA/Apt/AptValueToInteger.cpp.
class AptValue
{
public:
	int toInteger() const;
};

struct Rva8CB8C0BoundsBlock;

// Matched at 0x008B65E0 in game/Libraries/Source/Apt/Rva008B65E0SetDates.cpp.
class Rva8CB8C0Bounds
{
public:
	void apply(Rva8CB8C0BoundsBlock *first, Rva8CB8C0BoundsBlock *second, int offset);
};

// Matched at 0x008A11E0 in game/Libraries/Source/EA/Apt/AptIntegerCreate.cpp.
class AptInteger
{
public:
	static AptInteger *Create(int n);
};

class BfmeA1243
{
public:
	char m_bfmePad00[0x20];
	int m_bfme20;
	char m_bfmePad24[0x30 - 0x24];
	void *m_bfme30;
	void *m_bfme34;
	void *m_bfme38;
	char m_bfmePad3c[4];
	int m_bfme40;
	char m_bfmePad44[0x60 - 0x44];
	void *m_bfme60;
};

// +0x08 of the script stack: its value array.
extern "C" AptValue **__identifier("?Rva008AE770TheStack@@3URva008AE770Stack@@A")[];
#define g_bfmeArr1243 (__identifier("?Rva008AE770TheStack@@3URva008AE770Stack@@A")[2])
struct Rva008AE770Stack { int field00; };
extern Rva008AE770Stack Rva008AE770TheStack;
extern AptValue *g_bfmeFallbackDB;

void *bfmeBuild1243(BfmeA1243 *a, int n)
{
	if (n < 1)
		return g_bfmeFallbackDB;

	a->m_bfme38 = (void *)g_bfmeArr1243[Rva008AE770TheStack.field00 - 1]->toInteger();
	if (n > 1)
		a->m_bfme34 = (void *)g_bfmeArr1243[Rva008AE770TheStack.field00 - 2]->toInteger();
	if (n > 2)
		a->m_bfme30 = (void *)g_bfmeArr1243[Rva008AE770TheStack.field00 - 3]->toInteger();
	((Rva8CB8C0Bounds *)a)->apply((Rva8CB8C0BoundsBlock *)&a->m_bfme20, (Rva8CB8C0BoundsBlock *)&a->m_bfme40, (int)a->m_bfme60);
	return AptInteger::Create(0);
}
