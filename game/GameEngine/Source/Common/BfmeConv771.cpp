extern "C" void bfmeDtorCbDSE(void *what);
void __stdcall bfmeVecDtorDSE(void *base, unsigned int size, int count, void (*dtor)(void *));

class BfmeThingDSE
{
public:
	void bfmeGoDSE();
	char m_bfmeHead[8];
};

void BfmeThingDSE::bfmeGoDSE()
{
	bfmeVecDtorDSE((char *)this + 8, 0xc, 4, bfmeDtorCbDSE);
}

class BfmeThingDSF
{
public:
	void bfmeGoDSF();
	char m_bfmeHead[0x60];
};

void BfmeThingDSF::bfmeGoDSF()
{
	bfmeVecDtorDSE((char *)this + 0x60, 0xc, 4, bfmeDtorCbDSE);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeVecDtorDSE@@YGXPAXIHP6AX0@Z@Z=??_M@YGXPAXIHP6EX0@Z@Z")
#pragma comment(linker, "/alternatename:_bfmeDtorCbDSE=??1Coord3D@@QAE@XZ")
