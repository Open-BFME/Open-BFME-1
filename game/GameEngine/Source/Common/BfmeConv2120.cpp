extern "C" void *__identifier("??_7CrushDieModuleDataBase@@6B@")[];
#define BfmeBaseVUQVft __identifier("??_7CrushDieModuleDataBase@@6B@")

// ILT 0x000187D2 -> 0x000FF7D0
extern "C" void __identifier("??1?$vector@UGen000FF7D0@@V?$allocator@UGen000FF7D0@@@_STL@@@_STL@@QAE@XZ")() throw(...);
class BfmeMemAAO
{
public:
	__forceinline void bfmeDtorAAO()
	{
		union { void (*symbol)(); void (BfmeMemAAO::*member)(); } call;
		call.symbol = &__identifier("??1?$vector@UGen000FF7D0@@V?$allocator@UGen000FF7D0@@@_STL@@@_STL@@QAE@XZ");
		(this->*call.member)();
	}
};

// ILT 0x0000AC2C -> 0x000FF700
extern "C" void __identifier("??1?$vector@UGen000FF700@@V?$allocator@UGen000FF700@@@_STL@@@_STL@@QAE@XZ")() throw(...);
class BfmeMemBAAO
{
public:
	__forceinline void bfmeDtorBAAO()
	{
		union { void (*symbol)(); void (BfmeMemBAAO::*member)(); } call;
		call.symbol = &__identifier("??1?$vector@UGen000FF700@@V?$allocator@UGen000FF700@@@_STL@@@_STL@@QAE@XZ");
		(this->*call.member)();
	}
};

struct BfmeStaticAAO
{
	void *m_bfmeVftAAO;
	unsigned char m_bfmeHeadAAO[0x2c - 4];
	BfmeMemBAAO m_bfme2CAAO;
	unsigned char m_bfmeGapAAO[0x38 - 0x2c - 1];
	BfmeMemAAO m_bfme38AAO;
	unsigned char m_bfmeTailAAO[0x5c - 0x38 - 1];		// GeometryInfo is 0x5C bytes
};

BfmeStaticAAO g_bfmeStaticAAO;

void bfmeTeardownAAO();

void bfmeTeardownAAO()
{
	g_bfmeStaticAAO.m_bfme38AAO.bfmeDtorAAO();
	g_bfmeStaticAAO.m_bfme2CAAO.bfmeDtorBAAO();

	g_bfmeStaticAAO.m_bfmeVftAAO = BfmeBaseVUQVft;
}
