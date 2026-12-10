// ?moveCameraOrLocatorAlongSplinePath@W3DView@@AAEXH_N@Z
// partial score=1.0 date=2026-12-10
// cl: /DNDEBUG /MD
// W3DView::moveCameraOrLocatorAlongSplinePath(Int, Bool), retail 0x00741360,
// 545 B: EXACT modulo relocations (probe.py, 2026-12-10, w53 rebuild-corps,
// claude-opus-5-5). NOT LANDED: the name is ILT-oracle CONFIRMED and the old
// Zero Hour-derived pin ?moveAlongWaypointPath@W3DView@@AAEXH_N@Z (symbols.csv,
// same address) is CONTRADICTED, but that pin makes the pre-commit pin delta
// refuse the new row (row-on-other-identity) and ilt_repair.py will not rename
// a pin whose words other sources use. Once the pin is renamed, land with:
//   targets/game/reverse/attempt_support/20261210-00741360-spline-step-landing.md
// Identity/layout evidence:
//   targets/game/reverse/identity_evidence/00741360-w3dview-spline-step.md
// Home unit: W3DViewSetupWaypointPathBfme.cpp (sibling setupWaypointPath).
// This bank is a standalone view of the same source for probe.py.

typedef float Real;
typedef int Int;
typedef bool Bool;

struct Coord3D
{
	Real x;
	Real y;
	Real z;
};

struct Coord2D
{
	Real x;
	Real y;
};

struct Region2D
{
	Coord2D lo;
	Coord2D hi;
};

class ParabolicEase
{
public:
	Real operator()(Real param) const;		// 0x00094AF0
	Real m_in;
	Real m_out;
};

class WideElem184
{
	char m_bytes[184];
};

class Rva003A1320
{
public:
	int count() const;						// 0x003A1320
	WideElem184 *m_first;
	WideElem184 *m_last;
};

// One 0xB8-byte path node; the step reads its position at +0xA4 and the
// waypoint ID it hands to W3DView slot 27 at +0xB4.
struct WaypointRecord
{
	unsigned char padding00[0xa4];
	Coord3D position;				// +0xA4
	unsigned char paddingb0[0x04];
	Int waypointID;					// +0xB4
};

struct WaypointRange
{
	WaypointRecord *current;
	WaypointRecord *end;
	Int size(void) const { return end - current; }
	WaypointRecord &operator[](Int i) { return current[i]; }
};

struct CameraMovementState
{
	unsigned char padding00[0x04];
	Int totalTime;
	Int elapsedTime;
	Int finishTime;
	ParabolicEase ease;				// +0x10
	Real currentDistance;
	Real unmodelled1c;
	unsigned char padding20[0x04];
	Bool active;
	unsigned char padding25[0x07];
	WaypointRange waypoints;		// +0x2C
	unsigned char padding34[0x04];
	Real distanceScale;
	unsigned char padding3c[0x09];
	Bool segmentChanged;
	Bool movementFinished;
	unsigned char padding47[0x01];
	Coord3D result;					// +0x48
	unsigned char padding54[0x0c];
};

void updateMinMax(Real *minimum, Real value, Real *maximum);	// 0x0073A6F0

static inline void copyCoord3D(Coord3D *dest, const Coord3D *src)
{
	dest->x = src->x;
	dest->y = src->y;
	dest->z = src->z;
}

class BfmeMgrGK;
extern BfmeMgrGK *g_bfmeMgrGK;
class Rva003A1A30Dispatch {};
extern void j_000481fd();

class GlobalData
{
public:
	unsigned char padding[0xa74];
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

private:
	void moveCameraOrLocatorAlongSplinePath(Int milliseconds, Bool locator);

	unsigned char padding0004[0x0c - 0x04];
	Coord3D m_pos;								// +0x0C
	unsigned char padding0018[0x22f4 - 0x18];
	CameraMovementState standardMovement;	// +0x22F4 (camera)
	Int cameraMovementMode;						// +0x2354
	CameraMovementState alternateMovement;	// +0x2358 (locator)
	unsigned char padding23b8[0x08];
	Bool m_freezeTimeForCameraMovement;			// +0x23C0
	unsigned char padding23c1[0x23fc - 0x23c1];
	Region2D m_cameraConstraint;				// +0x23FC
	unsigned char padding240c[0x243c - 0x240c];
	Coord3D alternatePosition;						// +0x243C (locator position)
};
#undef V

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
		check.function = j_000481fd;
		(((Rva003A1A30Dispatch *)g_bfmeMgrGK)->*check.member)(info, !locator, 0);
	}

	if (locator)
		alternatePosition = info->result;
	else
		m_pos = info->result;
}
