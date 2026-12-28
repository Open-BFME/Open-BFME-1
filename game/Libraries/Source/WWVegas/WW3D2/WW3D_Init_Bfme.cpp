// cl: /DNDEBUG /MD /EHsc
// Retail 0x008FD640: BFME WW3D initialisation stores the static sort-list pair.

class DX8Wrapper
{
public:
	static bool Init(void *hwnd, bool lite);
};

class DefaultStaticSortListClass
{
public:
	DefaultStaticSortListClass();

private:
	char m_body[0x324];
};

void *g_WW3D_Hwnd;
// WW3D statics, defined in ww3d.cpp (0x0133F444, 0x0133F448).
extern "C" void *__identifier("?DefaultStaticSortLists@WW3D@@0PAVStaticSortListClass@@A");
extern "C" void *__identifier("?CurrentStaticSortLists@WW3D@@0PAVStaticSortListClass@@A");

extern "C" __declspec(dllimport) unsigned long __stdcall timeBeginPeriod(unsigned long period);

class WW3D
{
public:
	static bool Init(void *hwnd, char *defaultpal, bool lite);

private:
	static bool IsInitted;
	static bool Lite;
};

bool WW3D::Init(void *hwnd, char *, bool lite)
{
	g_WW3D_Hwnd = hwnd;
	Lite = lite;
	if (!DX8Wrapper::Init(g_WW3D_Hwnd, lite))
		return false;
	timeBeginPeriod(1);
	DefaultStaticSortListClass *list = new DefaultStaticSortListClass;
	__identifier("?DefaultStaticSortLists@WW3D@@0PAVStaticSortListClass@@A") = list;
	__identifier("?CurrentStaticSortLists@WW3D@@0PAVStaticSortListClass@@A") = list;
	if (!lite)
		IsInitted = true;
	return true;
}
