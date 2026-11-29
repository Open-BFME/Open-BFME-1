// cl: /DNDEBUG /MD /EHsc
// readable body of ?xfer@DozerAIUpdate@@MAEXPAVXfer@@@Z: game/GameEngine/Source/GameLogic/Object/Update/AIUpdate/DozerAIUpdate.cpp
// Open-BFME5: retail-layout C++ conversion of the dozer snapshot transfer.

#include "../../../../../Include/Common/ScalarTypes.h"


#include "../../../../../Include/Common/ObjectID.h"




struct XferVersion
{
	UnsignedByte m_version;
	UnsignedByte m_currentVersion;
};

// BFME's Xfer dispatch keeps xferVersion at slot 10, xferSnapshot at slot 12,
// xferUser at slot 9, and the typed transfers at their retail slots.  The
// unnamed slots are retained so the calls use the original vtable offsets.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Xfer.h
class Xfer
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual Bool isLightCRC();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void xferUser(void *, int);
	virtual void xferVersion(XferVersion *);
	virtual void slot11();
	virtual void xferSnapshot(void *);
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void xferCoord3D(float *);
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void xferUnsignedInt(UnsignedInt *);
	virtual void xferInt(int *);
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void xferBool(UnsignedInt *);
};

class DozerRootBase
{
public:
	virtual ~DozerRootBase();

private:
	unsigned char m_pad[8];
};

class DozerIface1 { public: virtual void vslot(); };
class DozerIface2 { public: virtual void vslot(); private: unsigned char m_pad[0xC]; };
class DozerIface3 { public: virtual void vslot(); };
class DozerIface4 { public: virtual void vslot(); };

class BfmeSeedTarget;
// Retail's base-xfer call at +0x0c goes through ILT 0x00043441 to
// ?DoXfer@AIUpdateInterface@@MAEXAAVXfer@@@Z (0x00271DB0, matched). The private
// bfmeAccept stand-in spelled a name nothing defines, which left this unit with
// an unresolved external; naming the body the ledger already owns binds the same
// call site. The bridge is declared here because AIUpdateInterface is declared
// below.
class AIUpdateInterface;
static void invokeDozerBaseXfer(AIUpdateInterface *base, Xfer &xfer);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h
class AIUpdateInterface : public DozerRootBase, public DozerIface1,
	public DozerIface2, public DozerIface3, public DozerIface4
{
public:
	virtual ~AIUpdateInterface();
	virtual void xfer(Xfer *);

protected:
	// MAEXAAVXfer@@@Z: protected virtual, appended so the slots this body calls
	// by offset keep their places; the bridge below calls it qualified, which is
	// what makes retail's direct call to 0x00271DB0 instead of a vtable dispatch.
	virtual void DoXfer(Xfer &xfer);
	friend void invokeDozerBaseXfer(AIUpdateInterface *, Xfer &);

private:
	unsigned char m_pad[0x318];
};

static void invokeDozerBaseXfer(AIUpdateInterface *base, Xfer &xfer)
{
	base->AIUpdateInterface::DoXfer(xfer);
}

class DozerAIInterface { public: virtual void vslot(); };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DozerAIUpdate.h
class DozerPrimaryStateMachine
{
public:
	virtual ~DozerPrimaryStateMachine();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AudioEventRTS.h
class AudioEventRTS
{
public:
	virtual ~AudioEventRTS();
	void xfer(Xfer *);

private:
	unsigned char m_pad[0x6C];
};

class BfmeSubAccept_0002C41C
{
public:
	void bfmeAccept(BfmeSeedTarget *);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DozerAIUpdate.h
class DozerAIUpdate : public AIUpdateInterface, public DozerAIInterface
{
protected:
	virtual void xfer(Xfer *);

private:
	struct DozerTaskInfo
	{
		ObjectID m_targetObjectID;
		UnsignedInt m_taskOrderFrame;
	};

	struct DozerDockPointInfo
	{
		UnsignedInt m_valid;
		float m_location[3];
	};

	DozerTaskInfo m_task[3];
	DozerPrimaryStateMachine *m_dozerMachine;
	UnsignedInt m_currentTask;
	AudioEventRTS m_buildingSound;
	UnsignedInt m_isRebuild;
	DozerDockPointInfo m_dockPoint[3][3];
	UnsignedInt m_buildSubTask;
};

struct BfmeFormattedText
{
	char *m_text;
	int m_tag;
};

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};
 class MidVirtualSlot90Receiver; Xfer &Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *value);

// ?xfer@DozerAIUpdate@@MAEXPAVXfer@@@Z
void DozerAIUpdate::xfer(Xfer *xfer)
{
	invokeDozerBaseXfer(static_cast<AIUpdateInterface *>(this), *xfer);

	if (xfer->isLightCRC())
		return;

	XferVersion version;
	version.m_version = 1;
	version.m_currentVersion = 1;
	xfer->xferVersion(&version);

	int numTasks = 3;
	xfer->xferInt(&numTasks);
	if (numTasks != 3)
	{
		throw XferException(5, 0);
	}

	UnsignedInt *taskOrderFrame = &m_task[0].m_taskOrderFrame;
	for (int i = 0; i < 3; ++i)
	{
		Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, reinterpret_cast<ObjectID *>(taskOrderFrame - 1));
		xfer->xferUnsignedInt(taskOrderFrame);
		taskOrderFrame += 2;
	}

	xfer->xferSnapshot(m_dozerMachine);
	xfer->xferUser(&m_currentTask, sizeof(m_currentTask));

	int dockPoints = 3;
	xfer->xferInt(&dockPoints);
	if (dockPoints != 3)
	{
		throw XferException(5, 0);
	}

	for (int i = 0; i < 3; ++i)
	{
		for (int j = 0; j < 3; ++j)
		{
			xfer->xferBool(&m_dockPoint[i][j].m_valid);
			xfer->xferCoord3D(m_dockPoint[i][j].m_location);
		}
	}

	xfer->xferUser(&m_buildSubTask, sizeof(m_buildSubTask));
	reinterpret_cast<BfmeSubAccept_0002C41C *>(&m_buildingSound)->bfmeAccept(reinterpret_cast<BfmeSeedTarget *>(xfer));
	xfer->xferBool(&m_isRebuild);
}
