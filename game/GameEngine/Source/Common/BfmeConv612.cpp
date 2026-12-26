extern "C" __declspec(dllimport) void *__stdcall SelectObject(void *dc, void *obj);

// Retail 0x0134FB38 is matched as TheDcPool; ILT 0x00035EE5 is matched as ?j_00035ee5@@YAXXZ.
extern "C" void __identifier("?j_00035ee5@@YAXXZ")(void);

class DcPool;
extern DcPool TheDcPool;

class BfmePoolCJD
{
public:
	__forceinline void bfmeFreeCJD(void *what)
	{
		typedef void (BfmePoolCJD::*Fn)(void *);
		union { void (*raw)(void); Fn fn; } u;
		u.raw = __identifier("?j_00035ee5@@YAXXZ");
		(this->*u.fn)(what);
	}
};

class BfmeThingCJD
{
public:
	void bfmeGoCJD();
	unsigned char m_bfmeHead[0x24];
	void *m_bfmeObj;
	int m_bfmeCount;
	void *m_bfmeDc;
};

void BfmeThingCJD::bfmeGoCJD()
{
	if (--m_bfmeCount == 0)
	{
		SelectObject(m_bfmeObj, m_bfmeDc);
		reinterpret_cast<BfmePoolCJD *>(&TheDcPool)->bfmeFreeCJD(m_bfmeObj);
		m_bfmeObj = 0;
	}
}
