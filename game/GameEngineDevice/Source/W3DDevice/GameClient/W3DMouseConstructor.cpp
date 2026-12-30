// cl: /Igame/Libraries/Source/WWVegas/WW3D2 /DNDEBUG /DWIN32 /D_WINDOWS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /DNDEBUG /MD /EHsc
#include "dx8wrapper.h"
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?init@W3DMouse@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?forward@Rva005A4410VCall@@QAEXXZ")() throw(...);
extern "C" void __identifier("?update@Mouse@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?draw@W3DMouse@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?rva005A5650LoadMouseIni@@YAXXZ")() throw(...);
extern "C" void __identifier("?initCursorResources@Win32Mouse@@UAEXXZ")() throw(...);
extern "C" void __identifier("?createStreamMessages@Mouse@@UAEXXZ")() throw(...);
extern "C" void __identifier("?setPosition@DirectInputMouse@@UAEXHH@Z")() throw(...);
extern "C" void __identifier("?copy@Rva005A4660@@QBEXPAI0@Z")() throw(...);
extern "C" void __identifier("?Rva006BC200Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva006BC210Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?setMouseLimits@Mouse@@UAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005A5600Ret8@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva005A5610Ret16@@QAEXHHHH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva005A5620Ret4@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getRedrawMode@Mouse@@UAE?AW4RedrawMode@1@XZ")() throw(...);
extern "C" void __identifier("?bfmeGoCDD@BfmeThingCDD@@QAEXPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmePushGD@BfmeRingGD@@QAEDPAXH@Z")() throw(...);

class D3DSurfaceInterface
{
public:
	virtual unsigned long __stdcall QueryInterface() = 0;
	virtual unsigned long __stdcall AddRef() = 0;
	virtual unsigned long __stdcall Release() = 0;
};

class W3DMouseSurfaceRefBodyView {};
extern "C" void __identifier( "??1W3DRadarResetSurface@@QAE@XZ" )() throw( ... );

class W3DMouseSurfaceRef
{
public:
	W3DMouseSurfaceRef();
	W3DMouseSurfaceRef(D3DSurfaceInterface *surface) : m_surface(surface) {}
	__declspec( noinline ) ~W3DMouseSurfaceRef()
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( W3DMouseSurfaceRefBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1W3DRadarResetSurface@@QAE@XZ" );
		( ( ( W3DMouseSurfaceRefBodyView * )( void * )this )->*call.member )();
	}
	W3DMouseSurfaceRef &operator=(const W3DMouseSurfaceRef &that)
	{
		D3DSurfaceInterface *oldSurface = m_surface;
		if (oldSurface)
			oldSurface->Release();
		m_surface = that.m_surface;
		return *this;
	}

private:
	D3DSurfaceInterface *m_surface;
};

class Mouse
{
public:
	BFME_TABLE_BASE
	enum RedrawMode
	{
		RM_WINDOWS,
		RM_W3D,
		RM_POLYGON,
		RM_DX8
	};

	enum MouseCursor
	{
		NONE
	};
	virtual ~Mouse();
	virtual void mouse1() = 0;
	virtual void mouse2() = 0;
	virtual void mouse3() = 0;
	virtual void mouse4() = 0;
	virtual void mouse5() = 0;
	virtual void mouse6() = 0;
	virtual void mouse7() = 0;
	virtual void mouse8() = 0;
	virtual void mouse9() = 0;
	virtual void mouse10() = 0;
	virtual void mouse11() = 0;
	virtual void mouse12() = 0;
	virtual void mouse13() = 0;
	virtual void setCursor(MouseCursor cursor) = 0;
	virtual void mouse15() = 0;
	virtual void mouse16() = 0;
	virtual void mouse17() = 0;
	virtual void mouse18() = 0;
	virtual void mouse19() = 0;
	virtual void mouse20() = 0;
	virtual void setRedrawMode(RedrawMode mode) = 0;
	virtual void mouse22() = 0;
	virtual void mouse23() = 0;
	virtual void mouse24() = 0;
};

class Win32Mouse : public Mouse
{
public:
	Win32Mouse();
	virtual ~Win32Mouse();
	virtual void setCursor(Mouse::MouseCursor cursor);

protected:
	unsigned char m_unmodelled[0x5E24];
	int m_currentCursor;
};

class D3DDeviceInterface;
struct D3DDeviceVTable
{
	void *m_slots[12];
	int (__stdcall *ShowCursor)(D3DDeviceInterface *device, int show);
};
class D3DDeviceInterface
{
public:
	D3DDeviceVTable *m_vtable;
};

class MouseThreadHandle
{
public:
	~MouseThreadHandle();
};

extern "C" void __identifier("?Execute@ThreadClass@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Is_Running@ThreadClass@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?bfmeGoCHA@BfmeThingCHA@@QAEXPAVBfmeRefCHA@@@Z")() throw(...);
extern "C" void __identifier("?release@Rva0010B990@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Stop@ThreadClass@@QAEXXZ")() throw(...);

class MouseThreadClass
{
public:
	__forceinline void Stop()
	{
		union { void (*symbol)(); void (MouseThreadClass::*member)(); } call;
		call.symbol = &__identifier("?Stop@ThreadClass@@QAEXXZ");
		(this->*call.member)();
	}
	__forceinline bool Is_Running()
	{
		union { void (*symbol)(); bool (MouseThreadClass::*member)(); } call;
		call.symbol = &__identifier("?Is_Running@ThreadClass@@QAE_NXZ");
		return (this->*call.member)();
	}
	__forceinline void Execute()
	{
		union { void (*symbol)(); void (MouseThreadClass::*member)(); } call;
		call.symbol = &__identifier("?Execute@ThreadClass@@UAEXXZ");
		(this->*call.member)();
	}
	virtual void Thread_Function();
	// Retail g_rva012F9808Object is 0x012F9808 and m_handle is at 0x012F9858.
	// The virtual pointer occupies the first four bytes, so the opaque body
	// between it and m_handle is 0x4C bytes, not 0x50.
	unsigned char m_unmodelled[0x4C];
	MouseThreadHandle *m_handle;
};

class MouseThreadRunGuard
{
public:
	MouseThreadRunGuard(void *lock, bool acquire);
	~MouseThreadRunGuard();
	bool isRunning() const { return m_running; }

private:
	void *m_lock;
	bool m_running;
};

// The guard is MutexClass::LockClass; the allocation calls its matched constructor.
typedef char MouseThreadRunGuardSize[sizeof(MouseThreadRunGuard) == sizeof(MutexClass::LockClass) ? 1 : -1];

class MouseThreadGuardOwner
{
public:
	__forceinline void prepareStop()
	{
		union { void (*symbol)(); void (MouseThreadGuardOwner::*member)(); } call;
		call.symbol = &__identifier("?release@Rva0010B990@@QAEXXZ");
		(this->*call.member)();
	}
	__forceinline void assign(MouseThreadRunGuard *guard)
	{
		union { void (*symbol)(); void (MouseThreadGuardOwner::*member)(MouseThreadRunGuard *); } call;
		call.symbol = &__identifier("?bfmeGoCHA@BfmeThingCHA@@QAEXPAVBfmeRefCHA@@@Z");
		(this->*call.member)(guard);
	}
};

class W3DMouseDrawInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void draw() = 0;
};

class W3DMouse : public Win32Mouse
{
public:
	W3DMouse();
	virtual ~W3DMouse();
	BFME_TABLE_SLOT( mouse1, Mouse, "?init@W3DMouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouse2, Mouse, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( mouse3, Mouse, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( mouse4, Mouse, "?forward@Rva005A4410VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( mouse5, Mouse, "?update@Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouse6, Mouse, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( mouse7, Mouse, "?draw@W3DMouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouse8, Mouse, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( mouse9, Mouse, "?rva005A5650LoadMouseIni@@YAXXZ" )
	BFME_TABLE_SLOT( mouse10, Mouse, "?initCursorResources@Win32Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouse11, Mouse, "?createStreamMessages@Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouse12, Mouse, "?setPosition@DirectInputMouse@@UAEXHH@Z" )
	BFME_TABLE_SLOT( mouse13, Mouse, "?copy@Rva005A4660@@QBEXPAI0@Z" )
	virtual void setCursor(Mouse::MouseCursor cursor);
	BFME_TABLE_SLOT( mouse15, Mouse, "?Rva006BC200Noop@@YAXXZ" )
	BFME_TABLE_SLOT( mouse16, Mouse, "?Rva006BC210Noop@@YAXXZ" )
	BFME_TABLE_SLOT( mouse17, Mouse, "?setMouseLimits@Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouse18, Mouse, "?invoke@Rva005A5600Ret8@@QAEXHH@Z" )
	BFME_TABLE_SLOT( mouse19, Mouse, "?invoke@Rva005A5610Ret16@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( mouse20, Mouse, "?invoke@Rva005A5620Ret4@@QAEXH@Z" )
	BFME_TABLE_SLOT( mouse22, Mouse, "?getRedrawMode@Mouse@@UAE?AW4RedrawMode@1@XZ" )
	BFME_TABLE_SLOT( mouse23, Mouse, "?bfmeGoCDD@BfmeThingCDD@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( mouse24, Mouse, "?bfmePushGD@BfmeRingGD@@QAEDPAXH@Z" )
	virtual void setRedrawMode(Mouse::RedrawMode mode);

private:
	bool releaseD3DCursorTextures(Mouse::MouseCursor cursor);
	void freeD3DAssets();
	void freeW3DAssets();
	void initD3DAssets();
	void initW3DAssets();
	void initPolygonAssets();
	W3DMouseSurfaceRef m_currentD3DSurface[21];
	unsigned char m_gap5E80[8];
	int m_currentPolygonCursor;
	int m_currentD3DCursor;
	int m_currentW3DCursor;
	void *m_camera;
	float m_currentFMS;
	bool m_drawing;
	unsigned char m_gap5E9D[3];
	int m_currentAnimFrame;
	int m_currentD3DFrame;
	int m_currentFrames;
};

// Raw texture pointer table; the retail image records the datum as the
// TextureClass pointer array, and each cell's handle pointer is at offset
// zero, so the cells are referenced as pointers. The owning static lifetime
// lives in Rva00C6C4A0MouseTextureArrayInit.cpp and
// game/masm_dumps/Rva00C6C4A0EFunclets.asm (destructor routes through
// 00030652 to 0005CC00).
extern TextureClass *g_w3dMouseCursorTextures[50][21];
void *g_w3dMouseCursorModels[50];
void *g_w3dMouseCursorAnims[50];
extern MouseThreadClass g_rva012F9808Object;
class MutexClass;
extern MutexClass g_w3dMouseThreadRunLock;
bool g_w3dMouseIsThread;
// Retail's singleton at 0x012F4C5C is EA's Mouse *TheMouse; (defined once in
// GameClient/Input/Mouse.cpp).  The Mouse class above is this TU's own view of
// it, and W3DMouseDrawInterface is the view the draw call needs, so the
// reference links to the one global.
extern Mouse *TheMouse;
void *g_w3dMouseCursorImages[50];

W3DMouse::W3DMouse() : m_camera(0)
{
	for (int cursor = 0; cursor < 50; ++cursor)
	{
		for (int frame = 0; frame < 21; ++frame)
		{
			TextureClass *texture = g_w3dMouseCursorTextures[cursor][frame];
			if (texture)
			{
				texture->Release_Ref();
				g_w3dMouseCursorTextures[cursor][frame] = 0;
			}
		}
		g_w3dMouseCursorModels[cursor] = 0;
		g_w3dMouseCursorAnims[cursor] = 0;
	}

	m_currentCursor = 0;
	m_currentD3DFrame = 0;
	m_currentFrames = 0;
	m_currentD3DCursor = 0;
	m_currentW3DCursor = 0;
	m_currentPolygonCursor = 0;
	m_currentAnimFrame = 0;
	m_drawing = false;
	m_currentFMS = 1.0f / 1000.0f;
}

void W3DMouse::freeD3DAssets()
{
	D3DSurfaceInterface *noSurface = 0;
	TextureClass *noTexture = 0;
	for (int frame = 0; frame < 21; ++frame)
		m_currentD3DSurface[frame] = noSurface;

	for (int cursor = 0; cursor < 50; ++cursor)
	{
		for (int frame = 0; frame < 21; ++frame)
		{
			TextureClass *texture = g_w3dMouseCursorTextures[cursor][frame];
			if (texture)
			{
				texture->Release_Ref();
				g_w3dMouseCursorTextures[cursor][frame] = noTexture;
			}
		}
	}
}

bool W3DMouse::releaseD3DCursorTextures(Mouse::MouseCursor cursor)
{
	D3DSurfaceInterface *noSurface = 0;
	TextureClass *noTexture = 0;
	if (cursor != NONE && g_w3dMouseCursorTextures[cursor][0] != 0)
	{
		for (int frame = 0; frame < 21; ++frame)
		{
			m_currentD3DSurface[frame] = noSurface;

			TextureClass *texture = g_w3dMouseCursorTextures[cursor][frame];
			if (texture)
			{
				texture->Release_Ref();
				g_w3dMouseCursorTextures[cursor][frame] = noTexture;
			}
		}
	}

	return true;
}

W3DMouse::~W3DMouse()
{
	D3DDeviceInterface *device = reinterpret_cast<D3DDeviceInterface *>(DX8Wrapper::_Get_D3D_Device8());
	if (device)
	{
		device->m_vtable->ShowCursor(device, 0);
		Win32Mouse::setCursor((Mouse::MouseCursor)2);
	}

	freeD3DAssets();
	freeW3DAssets();

	delete g_rva012F9808Object.m_handle;
	g_rva012F9808Object.m_handle = 0;
	g_rva012F9808Object.Stop();
}

void MouseThreadClass::Thread_Function()
{
	for (;;)
	{
		MouseThreadRunGuard guard(&g_w3dMouseThreadRunLock, true);
		if (!guard.isRunning())
			break;

		g_w3dMouseIsThread = true;
		if (TheMouse)
			((W3DMouseDrawInterface *)TheMouse)->draw();
		g_w3dMouseIsThread = false;
	}
}

void W3DMouse::setRedrawMode(Mouse::RedrawMode mode)
{
	int oldCursor = *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(this) + 0x4DA8);
	setCursor(Mouse::NONE);
	*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(this) + 0x10E0) = mode;

	switch (mode)
	{
	case Mouse::RM_WINDOWS:
		if (g_rva012F9808Object.Is_Running())
		{
			reinterpret_cast<MouseThreadGuardOwner *>(&g_rva012F9808Object.m_handle)->prepareStop();
			g_rva012F9808Object.Stop();
		}
		freeD3DAssets();
		freeW3DAssets();
		for (int cursor = 0; cursor < 50; ++cursor)
			g_w3dMouseCursorImages[cursor] = 0;
		m_currentCursor = 0;
		goto resetFrames;

	case Mouse::RM_W3D:
		if (g_rva012F9808Object.Is_Running())
		{
			reinterpret_cast<MouseThreadGuardOwner *>(&g_rva012F9808Object.m_handle)->prepareStop();
			g_rva012F9808Object.Stop();
		}
		freeD3DAssets();
		for (int cursor = 0; cursor < 50; ++cursor)
			g_w3dMouseCursorImages[cursor] = 0;
		m_currentCursor = 0;
		m_currentFrames = 0;
		initW3DAssets();
		goto restoreCursor;

	case Mouse::RM_POLYGON:
		if (g_rva012F9808Object.Is_Running())
		{
			reinterpret_cast<MouseThreadGuardOwner *>(&g_rva012F9808Object.m_handle)->prepareStop();
			g_rva012F9808Object.Stop();
		}
		freeD3DAssets();
		freeW3DAssets();
		m_currentCursor = 0;
		m_currentD3DFrame = 0;
		m_currentFrames = 0;
		initPolygonAssets();
		goto restoreCursor;

	case Mouse::RM_DX8:
		initD3DAssets();
		freeW3DAssets();
		for (int cursor = 0; cursor < 50; ++cursor)
			g_w3dMouseCursorImages[cursor] = 0;
		if (!g_rva012F9808Object.Is_Running())
		{
			MouseThreadRunGuard *guard = (MouseThreadRunGuard *)new MutexClass::LockClass(
				g_w3dMouseThreadRunLock, -1);
			reinterpret_cast<MouseThreadGuardOwner *>(&g_rva012F9808Object.m_handle)->assign(guard);
			g_rva012F9808Object.Execute();
		}
		break;

	default:
		goto restoreCursor;
	}

resetFrames:
	m_currentD3DFrame = 0;
	m_currentFrames = 0;
restoreCursor:
	setCursor(Mouse::NONE);
	setCursor((Mouse::MouseCursor)oldCursor);
}
