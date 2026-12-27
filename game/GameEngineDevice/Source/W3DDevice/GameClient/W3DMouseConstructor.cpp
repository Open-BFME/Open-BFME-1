// cl: /Igame/Libraries/Source/WWVegas/WW3D2 /DNDEBUG /DWIN32 /D_WINDOWS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /DNDEBUG /MD /EHsc
#include "dx8wrapper.h"




class D3DSurfaceInterface
{
public:
	virtual unsigned long __stdcall QueryInterface() = 0;
	virtual unsigned long __stdcall AddRef() = 0;
	virtual unsigned long __stdcall Release() = 0;
};

class W3DMouseSurfaceRef
{
public:
	W3DMouseSurfaceRef();
	W3DMouseSurfaceRef(D3DSurfaceInterface *surface) : m_surface(surface) {}
	~W3DMouseSurfaceRef();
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
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot0A();
	virtual void slot0B();
	virtual void slot0C();
	virtual void slot0D();
	virtual void setCursor(int cursor);
};

class Win32Mouse : public Mouse
{
public:
	Win32Mouse();
	virtual ~Win32Mouse();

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

class MouseThreadClass
{
public:
	void Stop();
	bool Is_Running();
	void Execute();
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
	MouseThreadRunGuard(void *lock, int acquire);
	~MouseThreadRunGuard();
	bool isRunning() const { return m_running; }

private:
	void *m_lock;
	bool m_running;
};

class MouseThreadGuardOwner
{
public:
	void prepareStop();
	void assign(MouseThreadRunGuard *guard);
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
		Win32Mouse::setCursor(2);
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
	setCursor(0);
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
			MouseThreadRunGuard *guard = new MouseThreadRunGuard(&g_w3dMouseThreadRunLock, -1);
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
	setCursor(0);
	setCursor(oldCursor);
}
