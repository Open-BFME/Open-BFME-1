// Open-BFME5 conversions.

class BfmeE1240
{
public:
	virtual void bfmeV1240A();
	virtual void bfmeV1240B();
	int bfmeVal1240();
	float bfmeF1240();
	unsigned m_bfme04;
};

class BfmeA1240
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1240 **m_bfme08;
};

class AptValue;
extern AptValue *g_bfmeFallbackDB;
extern float g_bfmeDefaultBU;

extern "C" int bfmeQuery1240(void);
extern "C" BfmeE1240 *bfmeMake1240(int a);
extern "C" BfmeE1240 *bfmeMakeF1240(float a);

void bfmeGo1240(BfmeA1240 *a)
{
	BfmeE1240 *e;
	BfmeE1240 *v;

	e = a->m_bfme08[a->m_bfme00 - 1];

	v = 0;
	if (bfmeQuery1240() == 7 && ((unsigned char)(~(e->m_bfme04 >> 15)) & 1))
		v = (BfmeE1240 *)g_bfmeFallbackDB;

	if (!v) {
		if ((e->m_bfme04 & 0x3f) == 7 && !((unsigned char)(~(e->m_bfme04 >> 15)) & 1))
			v = bfmeMake1240(e->bfmeVal1240() - 1);
		else
			v = bfmeMakeF1240(e->bfmeF1240() - g_bfmeDefaultBU);
	}

	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1240B();
	--a->m_bfme00;
	a->m_bfme08[a->m_bfme00] = v;
	++a->m_bfme00;
	if (!((unsigned char)(v->m_bfme04 >> 30) & 1))
		v->bfmeV1240A();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?bfmeF1240@BfmeE1240@@QAEMXZ=?toNumber@AptValue@@QAEMXZ")
#pragma comment(linker, "/alternatename:?bfmeVal1240@BfmeE1240@@QAEHXZ=?toInteger@AptValue@@QBEHXZ")
#pragma comment(linker, "/alternatename:_bfmeMake1240=?Create@AptInteger@@SAPAV1@H@Z")
#pragma comment(linker, "/alternatename:_bfmeMakeF1240=?Rva008A4EA0MakeFloat@@YAPAVAptValue@@M@Z")
#pragma comment(linker, "/alternatename:_bfmeQuery1240=?AptGetSwfVersion@@YAIXZ")
