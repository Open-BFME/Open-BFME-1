// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// TunnelTracker::loadPostProcess at retail RVA 0x000F8F60.
// The three BFME lists and the callback/helper ABIs are recovered from the
// matched TunnelTracker constructor, onTunnelCreated body, and this target.

#define _STLP_NO_EXCEPTIONS 1
#include <list>

// GameLogic::findObjectByID(ObjectID) is the retail lookup this body reaches;
// GameLogicObjectLookup.h carries the declaration and its proof (its body stays
// in Thing/GameLogicFindObjectByID.cpp). ObjectID comes from that header too.
#include "../Thing/GameLogicObjectLookup.h"

class BfmeXCQE
{
public:
	void bfmeRunCQE(int value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00008337@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunCQE@BfmeXCQE@@QAEXH@Z=?j_00008337@@YAXXZ")
};

class BfmeObjectView
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual BfmeXCQE *getDrawable();
};

class BfmeX1011 : public BfmeObjectView
{
};

extern GameLogic *TheGameLogic;

class BfmeX1027
{
public:
	void bfmeStop1027();
};

class BfmeThingXV
{
public:
	void bfmeStopXV();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00025806@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeStopXV@BfmeThingXV@@QAEXXZ=?j_00025806@@YAXXZ")
};

class BfmeHostCL;

class BfmePathCL
{
public:
	void bfmeDropOneCL(BfmeHostCL *object);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00006d7f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeDropOneCL@BfmePathCL@@QAEXPAVBfmeHostCL@@@Z=?j_00006d7f@@YAXXZ")
};

class AI
{
public:
	unsigned char m_pad[0x0c];
	BfmePathCL *m_path;
};

extern AI *TheAI;

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};
// Retail pushes ThrowInfo VA 0x011DFE5C, which the data ledger owns as
// ?g_guardTargetTypeThrowInfo@@3HA, before the _CxxThrowException import thunk.
// `throw XferException(5,0)` would reference a fresh __TI1?AVXferException@@
// COMDAT the DIR32 gate cannot own, so each site constructs the exception in POD
// storage and throws through the recorded name, as GameLogicDoXfer.cpp and
// MapPreviewImage.cpp do.
extern int g_guardTargetTypeThrowInfo;
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
struct TunnelTrackerXferErrorStorage { char *text; int tag; };
#define THROW_XFER_TUNNEL(a, b) do { TunnelTrackerXferErrorStorage e_; ((XferException *)&e_)->XferException::XferException(a, b); _CxxThrowException(&e_, &g_guardTargetTypeThrowInfo); } while (0)

class TunnelTracker
{
public:
	// Retail vtable slot 0 is TunnelTracker's scalar/vector deleting destructor.
	// Keeping that destructor declaration ahead of this protected virtual models
	// loadPostProcess at slot 1 without emitting a table from this TU.
	virtual ~TunnelTracker();

protected:
	virtual void loadPostProcess();

private:
	_STL::list<ObjectID> m_tunnelIDs;
	_STL::list<BfmeX1011 *> m_containList;
	_STL::list<ObjectID> m_xferContainList;
};

// ?loadPostProcess@TunnelTracker@@MAEXXZ
void TunnelTracker::loadPostProcess()
{
	BfmeX1011 *object;
	_STL::list<ObjectID>::const_iterator it;

	if (m_containList.size() != 0)
	{
		THROW_XFER_TUNNEL(5, 0);
		return;
	}

	for (it = m_xferContainList.begin(); it != m_xferContainList.end(); ++it)
	{
		object = reinterpret_cast<BfmeX1011 *>(TheGameLogic->findObjectByID(*it));
		if (object == 0)
		{
			THROW_XFER_TUNNEL(5, 0);
			return;
		}

		m_containList.push_back(object);
		((BfmeX1027 *)object)->bfmeStop1027();
		((BfmeThingXV *)object)->bfmeStopXV();

		if (object->getDrawable() != 0)
			object->getDrawable()->bfmeRunCQE(1);

		if (TheAI != 0)
			TheAI->m_path->bfmeDropOneCL((BfmeHostCL *)object);

	}

	m_xferContainList.clear();
}
