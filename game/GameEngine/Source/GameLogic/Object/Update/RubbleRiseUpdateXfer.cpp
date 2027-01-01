// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/ScalarTypes.h"


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../../Libraries/Source/math/MathCoord3D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Xfer.h
class Xfer
{
public:
	// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/version.h
	struct Version
	{
		unsigned char minimum;
		unsigned char current;
	};

	virtual void reserved00(); virtual void reserved01();
	virtual void reserved02(); virtual void reserved03();
	virtual bool skipsRubbleState();
	virtual void reserved05(); virtual void reserved06();
	virtual void reserved07(); virtual void reserved08();
	virtual void xferUser(void *value, int size);
	virtual void xferVersion(Version *version);
	virtual void reserved11(); virtual void reserved12();
	virtual void reserved13(); virtual void reserved14();
	virtual void reserved15(); virtual void reserved16();
	virtual void reserved17(); virtual void reserved18();
	virtual void reserved19(); virtual void reserved20();
	virtual void reserved21(); virtual void reserved22();
	virtual void reserved23();
	virtual void xferCoord3D(Coord3D *value);
	virtual void reserved25(); virtual void reserved26();
	virtual void xferReal(Real *value);
	virtual void reserved28();
	virtual void xferUnsignedInt(UnsignedInt *value);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule
{
protected:
	virtual void xfer(Xfer *xfer);

private:
	unsigned char m_baseState[0x20];
};

class RubbleRiseUpdate : public UpdateModule
{
protected:
	virtual void xfer(Xfer *xfer);

private:
	UnsignedInt m_phaseFrame;
	UnsignedInt m_nextRiseFrame;
	UnsignedInt m_riseState;
	Real m_riseVelocity;
	Real m_currentHeight;
	Real m_rubbleHeight;
	Coord3D m_risePosition;
};

extern void j_000044c1();

// ?xfer@RubbleRiseUpdate@@MAEXPAVXfer@@@Z
void RubbleRiseUpdate::xfer(Xfer *xfer)
{
	// retail calls UpdateModule::xfer through ILT 0x000044C1
	union { void (*raw)(); void (RubbleRiseUpdate::*method)(Xfer *); } base;
	base.raw = j_000044c1;
	(this->*base.method)(xfer);
	if (xfer->skipsRubbleState())
		return;

	Xfer::Version version;
	version.minimum = 1;
	version.current = 2;
	xfer->xferVersion(&version);
	xfer->xferUnsignedInt(&m_phaseFrame);
	xfer->xferUnsignedInt(&m_nextRiseFrame);
	xfer->xferUser(&m_riseState, sizeof(m_riseState));
	xfer->xferReal(&m_riseVelocity);
	xfer->xferReal(&m_currentHeight);
	xfer->xferCoord3D(&m_risePosition);
	if (version.current >= 2)
		xfer->xferReal(&m_rubbleHeight);
}
