// cl: /DNDEBUG /MD /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Include
// W3DView::setupWaypointPath, retail 0x00740F60 (599 B, ret 0x10): BFME form of Zero Hour
// W3DView::setupWaypointPath
// (GeneralsMD W3DView.cpp); heading loop is out-of-line Rva00740440::rva00740440. Handoff:
// targets/game/reverse/attempt_support/20261107-00740f60-setup-waypoint-path.md
#include <math.h>

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"



#include "wwmath.h"
#include "vector2.h"
#include "vector3.h"

#include "../../../../Libraries/Source/math/MathCoord3D.h"
#include "../../../../Libraries/Source/math/MathCoord2D.h"

struct WaypointRecord
{
	Coord3D position;
	void *name;
	Int flags;
};

// The camera waypoint-path record at W3DView+0x280.
class Rva00740440
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void configure(Int timeMultiplier, Int shutter, Real easeIn, Real easeOut,
		Int arg4, Int arg5);
	void rva00740440(Bool orient, Real angle, Int firstWaypoint);	// 0x00740440
	// Inlined into the caller through the +0x280 receiver (EDI); retail's dead
	// lea of &cameraAngle[numWaypoints+2] is the end pointer.
	void startAngles(Real angle)
	{
		Real *begin = cameraAngle;
		Real *end = begin + numWaypoints + 2;
		begin[1] = angle;
		end[-1] = end[-2];
		begin[0] = begin[1];
	}

	char m_padding0004[0x2c - 0x04];
	WaypointRecord waypoints[259];		// +0x002C
	Real cameraAngle[255];				// +0x1468
	Real waySegLength[257];				// +0x1864
	Real totalDistance;					// +0x1C68
	Real initialGroundHeight;			// +0x1C6C
	Real finalGroundHeight;				// +0x1C70
	char m_padding1C74[0x2070 - 0x1C74];
	Int numWaypoints;					// +0x2070
};

class Rva0045A000
{
public:
	Real sample(Real x, Real y);		// 0x00459B10
	char m_padding0000[0x1c];
	Bool m_ready;
	char m_padding001d[0x70 - 0x1d];
};

struct Rva003FD060TerrainLogic
{
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual Real getGroundHeight(Real x, Real y, Coord3D *normal = 0) = 0;
};
// The global at 0x012EF4CC is EA's TerrainLogic *TheTerrainLogic
// (?TheTerrainLogic@@3PAVTerrainLogic@@A), defined in
// game/GameEngine/Source/GameLogic/Map/TerrainLogic.cpp. The struct above is
// this TU's local ABI view of the slots it calls, cast to at the use; the cast
// is a no-op, so the bytes are unchanged.
class TerrainLogic;
extern TerrainLogic *TheTerrainLogic;

// W3DView::moveCameraOrLocatorAlongSplinePath(Int, Bool), retail 0x00741360 (545 B, ret 8):
// steps one of the two BFME spline motion states (camera at +0x22F4, locator
// at +0x2358). Structure from the BFME 2 rebuild donor's
// W3DView::moveCameraOrLocatorAlongSplinePath (2d1a75fbbfef W3DView.cpp:1911);
// the method name is confirmed by retail's ILT order (tools/ilt_oracle.py); member
// names follow the earlier bank and the donor (leads, not EA names). Evidence:
// targets/game/reverse/identity_evidence/00741360-w3dview-spline-step.md
class ParabolicEase
{
public:
	Real operator()(Real param) const;		// 0x00094AF0
	Real m_in;
	Real m_out;
};

// Retail calls the node vector's size() out of line once (the ledger's
// Rva003A1320::count, 0x003A1320) and inlines it the second time.
class WideElem184
{
	char m_bytes[184];
};

class Rva003A1320
{
public:
	int count() const;
	WideElem184 *m_first;
	WideElem184 *m_last;
};

// One 0xB8-byte path node; the step reads its position at +0xA4 and the
// waypoint ID it hands to W3DView slot 27 at +0xB4. (The banked view calls
// it WaypointRecord; this unit already uses that name for Rva00740440's
// record.)
struct CameraPathNode
{
	char m_padding00[0xa4];
	Coord3D position;				// +0xA4
	char m_paddingB0[4];
	Int waypointID;					// +0xB4
};

struct WaypointRange
{
	CameraPathNode *current;
	CameraPathNode *end;
	Int size(void) const { return end - current; }
	CameraPathNode &operator[](Int i) { return current[i]; }
};

struct CameraMovementState
{
	char m_padding00[4];
	Int totalTime;
	Int elapsedTime;
	Int finishTime;
	ParabolicEase ease;				// +0x10
	Real currentDistance;
	Real unmodelled1c;
	char m_padding20[4];
	Bool active;
	char m_padding25[7];
	WaypointRange waypoints;		// +0x2C
	char m_padding34[4];
	Real distanceScale;
	char m_padding3C[9];
	Bool segmentChanged;
	Bool movementFinished;
	char m_padding47;
	Coord3D result;					// +0x48
	char m_padding54[0x60 - 0x54];
};

struct Region2D
{
	Coord2D lo;
	Coord2D hi;
};

void updateMinMax(Real *minimum, Real value, Real *maximum);	// 0x0073A6F0

// Retail copies the node position into a stack local and reads it back;
// only an address-taken local does that.
static inline void copyCoord3D(Coord3D *dest, const Coord3D *src)
{
	dest->x = src->x;
	dest->y = src->y;
	dest->z = src->z;
}

// 0x003A1A30 is still a dump; the only definition the tree has for its ILT
// entry is the gen-thunk ?j_000481fd@@YAXXZ (BfmeConv2065.cpp and
// Rva003A2070Update.cpp call it the same way). Retail pushes the sete byte
// unextended, so the second argument is a bool.
class BfmeMgrGK;
extern BfmeMgrGK *g_bfmeMgrGK;
class Rva003A1A30Dispatch {};
extern "C" void __identifier("?rva003A1A30@BfmeMgrGK@@QAE_NPAVBfmeObjGK@@_NPAM@Z")() throw(...);

class GlobalData
{
public:
	char m_padding[0xa74];
	Bool m_disableCameraMovement;		// +0xA74
};
extern GlobalData *TheWritableGlobalData;

#define V(N) virtual void slot##N() = 0
class W3DView
{
public:
	V(00);V(01);V(02);V(03);V(04);V(05);V(06);V(07);V(08);V(09);V(10);V(11);V(12);V(13);
	V(14);V(15);V(16);V(17);V(18);V(19);V(20);V(21);V(22);V(23);V(24);V(25);V(26);
	virtual void slot27(Int value) = 0;
	V(28);V(29);V(30);V(31);V(32);V(33);V(34);V(35);V(36);V(37);V(38);V(39);V(40);
	V(41);V(42);V(43);V(44);V(45);V(46);V(47);V(48);V(49);V(50);V(51);V(52);V(53);
	V(54);V(55);V(56);V(57);V(58);V(59);V(60);V(61);V(62);
	virtual Real getAngle() = 0;		// vtable +0xFC

private:
	void setupWaypointPath(Int shutter, Bool orient, Real easeIn, Real easeOut);
	void moveCameraOrLocatorAlongSplinePath(Int milliseconds, Bool locator);

	char m_padding0004[0x0c - 0x04];
	Coord3D m_pos;								// +0x0C (Zero Hour View::m_pos)
	char m_padding0018[0x1dc - 0x18];
	Bool m_doingRotateCamera;					// +0x1DC
	char m_padding01dd[0x280 - 0x1dd];
	Rva00740440 m_mcwpInfo;						// +0x280
	CameraMovementState standardMovement;	// +0x22F4 (camera)
	Int m_doingMoveCameraOnWaypointPath;		// +0x2354
	CameraMovementState alternateMovement;	// +0x2358 (locator)
	char m_padding23b8[0x23c0 - 0x23b8];
	Bool m_freezeTimeForCameraMovement;			// +0x23C0
	char m_padding23c1[0x23c4 - 0x23c1];
	Int m_timeMultiplier;						// +0x23C4
	char m_padding23c8[0x23f8 - 0x23c8];
	Real m_groundLevel;							// +0x23F8
	Region2D m_cameraConstraint;				// +0x23FC
	char m_padding240c[0x243c - 0x240c];
	Coord3D alternatePosition;						// +0x243C (locator position)
	Rva0045A000 m_heightField;					// +0x2448
};

void W3DView::setupWaypointPath(Int shutter, Bool orient, Real easeIn, Real easeOut)
{
	m_mcwpInfo.configure(m_timeMultiplier, shutter, easeIn, easeOut, 0, 1);
	Int i;
	m_mcwpInfo.totalDistance = 0;
	for (i = 1; i < m_mcwpInfo.numWaypoints; i++) {
		const Coord3D &a = m_mcwpInfo.waypoints[i].position;
		const Coord3D &b = m_mcwpInfo.waypoints[i+1].position;
		Vector2 dir(b.x - a.x, b.y - a.y);
		m_mcwpInfo.waySegLength[i] = dir.Length();
		m_mcwpInfo.totalDistance += m_mcwpInfo.waySegLength[i];
	}
	m_mcwpInfo.waySegLength[0] = 0;
	m_mcwpInfo.waySegLength[m_mcwpInfo.numWaypoints] = m_mcwpInfo.waySegLength[0];
	m_mcwpInfo.waySegLength[m_mcwpInfo.numWaypoints+1] = 0;

	m_mcwpInfo.rva00740440(orient, getAngle(), -1);
	m_mcwpInfo.startAngles(getAngle());
	m_mcwpInfo.cameraAngle[m_mcwpInfo.numWaypoints] = m_mcwpInfo.cameraAngle[m_mcwpInfo.numWaypoints-1];
	m_mcwpInfo.cameraAngle[m_mcwpInfo.numWaypoints+1] = m_mcwpInfo.cameraAngle[m_mcwpInfo.numWaypoints];
	for (i = m_mcwpInfo.numWaypoints-1; i > 1; i--) {
		m_mcwpInfo.cameraAngle[i] = (m_mcwpInfo.cameraAngle[i] + m_mcwpInfo.cameraAngle[i-1]) / 2;
	}

	const Coord3D &last = m_mcwpInfo.waypoints[m_mcwpInfo.numWaypoints].position;
	// 12-byte frame local; VC7.1 drops the dead z store.
	Vector3 finalPos(last.x, last.y, last.z);
	m_mcwpInfo.initialGroundHeight = m_groundLevel;
	m_mcwpInfo.finalGroundHeight = ((Rva003FD060TerrainLogic *)TheTerrainLogic)->getGroundHeight(finalPos.X, finalPos.Y);
	if (m_heightField.m_ready)
		m_mcwpInfo.finalGroundHeight = m_heightField.sample(finalPos.X, finalPos.Y);

	m_doingMoveCameraOnWaypointPath = m_mcwpInfo.numWaypoints > 1;
	slot27(0);
	m_doingRotateCamera = false;
}

// ?moveCameraOrLocatorAlongSplinePath@W3DView@@AAEXH_N@Z
void W3DView::moveCameraOrLocatorAlongSplinePath(Int milliseconds, Bool locator)
{
	CameraMovementState *info = locator ? &alternateMovement : &standardMovement;
	if (!info->active)
		return;

	Real oldTime = (Real)info->elapsedTime;
	info->elapsedTime += milliseconds;
	if (TheWritableGlobalData->m_disableCameraMovement)
	{
		if (info->elapsedTime > info->totalTime)
			m_freezeTimeForCameraMovement = false;
		return;
	}

	if (info->elapsedTime > info->totalTime)
	{
		if (!locator && !info->segmentChanged)
			slot27(info->waypoints.current[((Rva003A1320 *)&info->waypoints)->count() - 2].waypointID);
		m_freezeTimeForCameraMovement = false;
		Coord3D pos;
		copyCoord3D(&pos, &info->waypoints[info->waypoints.size() - 2].position);
		if (locator)
		{
			alternatePosition = pos;
		}
		else
		{
			m_pos = pos;
			updateMinMax(&m_cameraConstraint.lo.x, pos.x, &m_cameraConstraint.hi.x);
			updateMinMax(&m_cameraConstraint.lo.y, pos.y, &m_cameraConstraint.hi.y);
		}
		if (!info->segmentChanged)
			info->segmentChanged = true;
		info->elapsedTime -= milliseconds;
		oldTime = (Real)info->elapsedTime;
	}

	Real totalTime = (Real)info->totalTime;
	Real delta = info->ease(info->elapsedTime / totalTime) - info->ease(oldTime / totalTime);
	info->currentDistance += delta * info->distanceScale;
	if (info->movementFinished)
	{
		info->currentDistance = 0.0f;
		if (info->elapsedTime > info->finishTime)
		{
			info->movementFinished = false;
			info->elapsedTime = 0;
		}
	}

	if (!info->segmentChanged)
	{
		typedef char (Rva003A1A30Dispatch::*Check)(CameraMovementState *, Bool, Real *);
		union { void (*function)(); Check member; } check;
		check.function = __identifier("?rva003A1A30@BfmeMgrGK@@QAE_NPAVBfmeObjGK@@_NPAM@Z");
		(((Rva003A1A30Dispatch *)g_bfmeMgrGK)->*check.member)(info, !locator, 0);
	}

	if (locator)
		alternatePosition = info->result;
	else
		m_pos = info->result;
}
