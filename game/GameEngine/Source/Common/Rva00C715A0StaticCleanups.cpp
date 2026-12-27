// cl: /O2 /MD /EHsc
// Retail C715A0 is an independently registered ten-byte termination callback.
// The original 32-byte dump also contained the separate C715AA callback.
class Rva000FFCA0
{
public:
    ~Rva000FFCA0();
};
extern Rva000FFCA0 g_Rva00F4FAB8;

void rva00C715A0()
{
    g_Rva00F4FAB8.~Rva000FFCA0();
}

// Existing opaque owner/global names come from the matched initializer C6E2F2.
class Rva009F67EDCriticalSection
{
    unsigned char m_storage[32];
};
void rva00C715AARelease();
namespace ATL
{
class CImage
{
	// Token at +0, critical section at +4, image count at +0x1C (atlimage.h).
	class CInitGDIPlus
	{
		unsigned char m_storage[32];
	};
	static CInitGDIPlus s_initGDIPlus;		// 0x0134FB18
	friend void ::rva00C715AARelease();
};
}
class BfmeK1040
{
public:
    void bfmeGo1040K();
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);

void rva00C715AARelease()
{
    ((BfmeK1040 *)&ATL::CImage::s_initGDIPlus)->bfmeGo1040K();
    DeleteCriticalSection((char *)&ATL::CImage::s_initGDIPlus + 4);
}
