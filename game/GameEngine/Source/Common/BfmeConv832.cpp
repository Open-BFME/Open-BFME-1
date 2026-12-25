// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

class BfmeMgr418
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void vfn4(int zero);
	virtual void vfn5();
};
BfmeMgr418 *g_mgr12F4184 = 0;

void bfmeRunMgr418_6D0()
{
	if (g_mgr12F4184) {
		g_mgr12F4184->vfn4(0);
		g_mgr12F4184->vfn5();
	}
}

class UnicodeString;

#include "string_base.h"

#include "../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }


class BfmeMsgHandler;

class BfmeMgr19E
{
public:
	unsigned char m_padding[0x1b0];
	BfmeMsgHandler *m_handler;
	int notify();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000290d2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?notify@BfmeMgr19E@@QAEHXZ=?j_000290d2@@YAXXZ")
};

// The retail global at 0x012F19E8, named by its one linked-build definition
// (WindowManager *g_rva012F19E8WindowManager).  BfmeMgr19E is this TU's view
// of the pointee; the casts at the uses are pointer-size neutral.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

class BfmeMsgHandler
{
public:
	int defaultHandler(int msg, void *p2, void *p3);
	int checkMsg(int msg, void *p2, void *p3);
};

int BfmeMsgHandler::defaultHandler(int msg, void *p2, void *p3)
{
	UnicodeString text;

	switch (msg)
	{
	case 2:
		if (g_rva012F19E8WindowManager && ((BfmeMgr19E *)g_rva012F19E8WindowManager)->m_handler == this)
			((BfmeMgr19E *)g_rva012F19E8WindowManager)->m_handler = 0;
		goto success;
	case 23:
		if ((int)p2 == 1)
		{
			*(bool *)p3 = true;
			((BfmeMgr19E *)g_rva012F19E8WindowManager)->m_handler = this;
		}
		else if (((BfmeMgr19E *)g_rva012F19E8WindowManager)->m_handler == this)
		{
			((BfmeMgr19E *)g_rva012F19E8WindowManager)->m_handler = 0;
		}
		goto success;
	case 29:
		if ((int)p2 != 0x7d0)
			goto failure;
		*(void **)p3 = this;
		goto success;
	case 1:
		goto success;
	default:
		goto failure;
	}

success:
	return 1;

failure:
	return 0;
}

int BfmeMsgHandler::checkMsg(int msg, void *p2, void *p3)
{
	switch (msg) {
	case 0x4014:
	case 0x4030:
		return 1;
	default:
		return defaultHandler(msg, p2, p3);
	}
}

// Retail global 0x012F4B58 is EA's shell singleton, defined under the
// canonical spelling (Shell *TheShell); this TU keeps its own view of the
// pointee but names the class and the global as retail does so the reference
// resolves to that definition.
class Shell
{
public:
	unsigned char pad[0x59];
	char m_flag59;
};
extern Shell *TheShell;
extern void *g_obj12F495C;

void __stdcall bfmeCheckAndNotify940(void *param)
{
	if (TheShell) {
		TheShell->m_flag59 = 1;
	}
	if (g_obj12F495C) {
		((BfmeMgr19E *)g_rva012F19E8WindowManager)->notify();
	}
}

class BfmeSubMap3B3
{
public:
	void** insert(void *key);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00038b22@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?insert@BfmeSubMap3B3@@QAEPAPAXPAX@Z=?j_00038b22@@YAXXZ")
};

class BfmeMap3B3
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void vfn10(void *val, void *key, int one);
	BfmeSubMap3B3 m_subMap;
	void put(void *val, void *key);
};

void BfmeMap3B3::put(void *val, void *key)
{
	vfn10(val, key, 1);
	void **entry = m_subMap.insert(key);
	*entry = val;
}

void __cdecl bfmeSendEventA11(void *p1, void *p2, void *p3, unsigned int code, int zero);
void __cdecl bfmeSendEventA19(void *p1, void *p2, void *p3, unsigned int code, int zero);

struct BfmeEventSrcA11
{
	void *m_p1;
	void *m_p2;
	unsigned char pad[5];
	unsigned char m_byteD;
	void trigger(void *p3);
	void triggerB(void *p3);
};

void BfmeEventSrcA11::trigger(void *p3)
{
	unsigned char *pByte = this ? &m_byteD : 0;
	unsigned int code = *pByte;
	bfmeSendEventA11(m_p1, m_p2, p3, code, 0);
}

void BfmeEventSrcA11::triggerB(void *p3)
{
	unsigned char *pByte = this ? &m_byteD : 0;
	unsigned int code = *pByte;
	bfmeSendEventA19(m_p1, m_p2, p3, code, 0);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeSendEventA11@@YAXPAX00IH@Z=?Rva00069DF0UpperBound@@YAPAURva00069DF0Element@@PAU1@0ABU1@@Z")
#pragma comment(linker, "/alternatename:?bfmeSendEventA19@@YAXPAX00IH@Z=?Rva00069E60LowerBound@@YAPAURva00069DF0Element@@PAU1@0ABU1@@Z")
