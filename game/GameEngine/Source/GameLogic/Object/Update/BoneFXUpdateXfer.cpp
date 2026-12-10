// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport

#include <vector>

#include "../../../../Include/Common/ScalarTypes.h"




#include "../../../../Include/Common/Enums/ParticleSystemID.h"




struct XferVersion
{
	unsigned char m_version;
	unsigned char m_currentVersion;
};

class Xfer
{
public:
	virtual void slot00();
	virtual Bool isLoading() const;
	virtual Bool isStoring() const;
	virtual void slot03();
	virtual Bool isLightCRC() const;
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void xferUser(void *data, UnsignedInt size);
	virtual void xferVersion(XferVersion *version);
	virtual void slot11();
	virtual void xferSnapshot(void *snapshot);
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
	virtual void slot24();
	virtual void slot25();
	virtual void xferAsciiString(void *value);
	virtual void xferReal(float *value);
	virtual void slot28();
	virtual void xferUnsignedInt(unsigned int *value);
	virtual void xferInt(Int *value);
	virtual void xferUnsignedShort(UnsignedShort *value);
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void xferBool(Bool *value);
};

struct BfmeFormattedText
{
	void *text;
	Int tag;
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
// Retail 0x9F6D00 jumps through the MSVCR71 _CxxThrowException IAT entry.
extern "C" void __stdcall _CxxThrowException(void *object, _ThrowInfo *throwInfo);
extern int g_guardTargetTypeThrowInfo;
extern void j_0000240a();

static __forceinline void xferParticleSystemID(Xfer *xfer, void *value)
{
	typedef void (*XferParticleSystemID)(Xfer *, void *);
	union
	{
		void (*raw)(void);
		XferParticleSystemID call;
	} function;
	function.raw = j_0000240a;
	function.call(xfer, value);
}

union BoneFXUpdateXferLocal
{
	XferVersion version;
	BfmeFormattedText error;
};

class VectorInt
{
public:
	Int *m_begin;
	Int *m_end;
	Int *m_capacity;
};

class BehaviorModulePrimary
{
public:
	virtual void slot();
	const void *m_moduleData;
	void *m_object;
};

class BehaviorModuleInterface
{
public:
	virtual void slot();
};

class BehaviorModule : public BehaviorModulePrimary, public BehaviorModuleInterface
{
};

class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor() = 0;
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
	protected:
	virtual void xfer(Xfer *xfer);

protected:
	Int m_nextCallFrameAndPhase;
	Int m_indexInLogic;
	Int m_updateState;
};

// The base xfer call at ILT 0x000044C1 routes to retail 0x002B2080, the body the
// ledger already carries as ?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z (85 B,
// Gen002B2080Handle.cpp). tools/callees.py names that target; calling it under
// its own name keeps the link off UpdateModule.cpp's present-unmatched Zero Hour
// body (link queue #13, wrong_selected).
class FlagPairTarget;
class Gen002B2080
{
public:
	void handle(FlagPairTarget *target);
};

class BoneFXUpdate : public UpdateModule
{
	protected:
	virtual void xfer(Xfer *xfer);

	private:
	std::vector<ParticleSystemID> m_particleSystemIDs;
	Int m_nextFXFrame[4][8];
	Int m_nextOCLFrame[4][8];
	Int m_nextParticleSystemFrame[4][8];
	unsigned char m_FXBonePositions[4][8][12];
	unsigned char m_OCLBonePositions[4][8][12];
	unsigned char m_PSBonePositions[4][8][12];
	Int m_curBodyState;
	Bool m_bonesResolved[4];
	Bool m_active;
};

// ?xfer@BoneFXUpdate@@MAEXPAVXfer@@@Z
void BoneFXUpdate::xfer(Xfer *xfer)
{
	((Gen002B2080 *)this)->handle((FlagPairTarget *)xfer);
	if (xfer->isLightCRC())
		return;

	BoneFXUpdateXferLocal local;
	local.version.m_version = 1;
	local.version.m_currentVersion = 1;
	xfer->xferVersion(&local.version);

	UnsignedShort particleSystemCount = m_particleSystemIDs.size();
	xfer->xferUnsignedShort(&particleSystemCount);
	ParticleSystemID systemID;
	if (xfer->isStoring())
	{
		for (std::vector<ParticleSystemID>::const_iterator it = m_particleSystemIDs.begin();
			it != m_particleSystemIDs.end(); ++it)
		{
			systemID = *it;
			xferParticleSystemID(xfer, &systemID);
		}
	}
	else
	{
		if (m_particleSystemIDs.empty() == false)
		{
			((XferException *)&local.error)->XferException::XferException(5, 0);
			_CxxThrowException(&local.error, (_ThrowInfo *)&g_guardTargetTypeThrowInfo);
			__assume(0);
		}
		for (UnsignedShort i = 0; i < particleSystemCount; ++i)
		{
			xferParticleSystemID(xfer, &systemID);
			m_particleSystemIDs.push_back(systemID);
		}
	}

	xfer->xferUser(m_nextFXFrame, sizeof(Int) * 4 * 8);
	xfer->xferUser(m_nextOCLFrame, sizeof(Int) * 4 * 8);
	xfer->xferUser(m_nextParticleSystemFrame, sizeof(Int) * 4 * 8);
	xfer->xferUser(m_FXBonePositions, sizeof(unsigned char) * 4 * 8 * 12);
	xfer->xferUser(m_OCLBonePositions, sizeof(unsigned char) * 4 * 8 * 12);
	xfer->xferUser(m_PSBonePositions, sizeof(unsigned char) * 4 * 8 * 12);
	xfer->xferUser(&m_curBodyState, sizeof(Int));
	xfer->xferUser(m_bonesResolved, sizeof(Bool) * 4);
	xfer->xferBool(&m_active);
}
