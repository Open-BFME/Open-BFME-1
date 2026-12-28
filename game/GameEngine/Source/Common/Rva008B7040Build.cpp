// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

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

class Rva008B7040Object
{
public:
	char m_pad00[0x20];
	int m_value20;
	char m_pad24[0x1c];
	int m_value40;
	char m_pad44[0xc];
	int m_value50;
	int m_value54;
	int m_value58;
	char m_pad5c[4];
	int m_value60;
};

// +0x08 of the script stack: its value array.
extern "C" AptValue **__identifier("?Rva008AE770TheStack@@3URva008AE770Stack@@A")[];
#define g_bfmeArr1243 (__identifier("?Rva008AE770TheStack@@3URva008AE770Stack@@A")[2])
struct Rva008AE770Stack { int field00; };
extern Rva008AE770Stack Rva008AE770TheStack;
extern AptValue *g_bfmeFallbackDB;

// Matched at 0x008A11E0 in game/Libraries/Source/EA/Apt/AptIntegerCreate.cpp.
class AptInteger
{
public:
	static AptInteger *Create(int n);
};

void *rva008B7040Build(Rva008B7040Object *a, int n)
{
	if (n < 1)
		return g_bfmeFallbackDB;

	a->m_value58 = g_bfmeArr1243[Rva008AE770TheStack.field00 - 1]->toInteger();
	if (n > 1)
		a->m_value54 = g_bfmeArr1243[Rva008AE770TheStack.field00 - 2]->toInteger();
	if (n > 2)
		a->m_value50 = g_bfmeArr1243[Rva008AE770TheStack.field00 - 3]->toInteger();

	((Rva8CB8C0Bounds *)a)->apply(
		(Rva8CB8C0BoundsBlock *)&a->m_value40, (Rva8CB8C0BoundsBlock *)&a->m_value20,
		-a->m_value60);
	return AptInteger::Create(0);
}
