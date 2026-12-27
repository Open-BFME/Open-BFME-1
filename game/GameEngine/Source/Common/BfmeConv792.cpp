// cl: /MD
#include <exception>

extern "C" __declspec(dllimport) void __stdcall AIL_unlock_mutex();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall ShowCursor(int);
extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char *, const char *);

void j_00035139();
void Rva009F6F58exception_what();
extern "C" void (*const bfmeVftDWL[])() = {j_00035139, Rva009F6F58exception_what};

struct BfmeThingDWH
{
	void bfmeGoDWH();
	char m_bfmeFlag;
};

void BfmeThingDWH::bfmeGoDWH()
{
	if (m_bfmeFlag)
	{
		AIL_unlock_mutex();
		m_bfmeFlag = 0;
	}
}

extern void *test_event;

void bfmeGoDWI()
{
	WaitForSingleObject(test_event, 1);
}

struct BfmeThingDWJ
{
	void bfmeGoDWJ();
	unsigned char m_bfmeHead[0x4e0c];
	char m_bfmeFlag;
};

void BfmeThingDWJ::bfmeGoDWJ()
{
	if (!m_bfmeFlag)
		ShowCursor(1);
	m_bfmeFlag = 1;
}

char bfmeGoDWK(const char *s)
{
	return _strcmpi(s, "Show") == 0;
}

// Retail catchable type at VA 0x01207824 identifies this copy constructor.
// Preserve the original anonymous namespace tag from the catchable type.
namespace __identifier("?A0x5ffd0d56")
{
class DllHandle
{
public:
    // The intermediate DllHandle::Exception has the same 12-byte layout.
    // Retail inlines its copy down to the imported exception constructor.
    class LoadFailure : public std::exception
    {
    public:
        LoadFailure(const LoadFailure &other);
    };
};

DllHandle::LoadFailure::LoadFailure(const LoadFailure &other)
    : std::exception(other)
{
    *reinterpret_cast<const void **>(this) = bfmeVftDWL;
}

}
