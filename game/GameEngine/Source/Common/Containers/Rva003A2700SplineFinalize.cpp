// ?finalize@Rva002BC260Goal@@QAEXXZ
// cl: /DNDEBUG /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /MD /EHsc /Iinputs/toolchains/dx81/include /Iinputs/toolchains/vs2003/PROGRA~1/MICROS~1.NET/Vc7/PlatformSDK/Include /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug
// stlport
//
// Retail 0x003A2700, 2291 bytes. Measures a Catmull-Rom path: every segment
// gets ten samples, the distance between neighbouring samples and its length,
// and the path gets the total length and its end point. The matched goal setup
// 0x002BC260 and W3DView's slot 25 (0x00741250) call it through ILT 0x00049AE9
// after they fill the records; that pin supplies the name used here.
// upstream: inputs/reference/open-bfme-2/Code/GameEngine/Source/Common/Containers/Rva00312118SplineRebuild.cpp

// always.h defines the placement array operators itself.
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include "vector3.h"
#include <d3dx8math.h>
#include "../../../../Libraries/Source/math/MathCoord3D.h"

// The matched 0x003A14C0, inlined here with `imported` false. Its D3DX branch
// folds away but still decides the frame: the output escapes through it.
// ?catmullRom@@YAXPAVVector3@@PBV1@111M_N@Z absent-from-retail
static __forceinline void catmullRom(Vector3 *out, const Vector3 *p0, const Vector3 *p1,
	const Vector3 *p2, const Vector3 *p3, float t, bool imported)
{
	if (imported)
	{
		D3DXVec3CatmullRom(reinterpret_cast<D3DXVECTOR3 *>(out),
			reinterpret_cast<const D3DXVECTOR3 *>(p0),
			reinterpret_cast<const D3DXVECTOR3 *>(p1),
			reinterpret_cast<const D3DXVECTOR3 *>(p2),
			reinterpret_cast<const D3DXVECTOR3 *>(p3), t);
		return;
	}
	float t2 = t * t;
	float t3 = t * t2;
	Vector3 a = *p0, b = *p1, c = *p2, d = *p3;
	Vector3 q0 = 2.0f * b;
	Vector3 q1 = (c - a) * t;
	Vector3 q2 = (2.0f * a - 5.0f * b + 4.0f * c - d) * t2;
	Vector3 q3 = (3.0f * b - a - 3.0f * c + d) * t3;
	*out = (q0 + q1 + q2 + q3) * 0.5f;
}

// The 184-byte record; 0x003A25A0 fills the location, name and waypoint id.
struct Rva003A2700Record
{
	float m_length;
	float m_distances[10];
	Vector3 m_samples[10];
	Coord3D m_location;
	void *m_name;
	int m_waypointID;

	// ?location@Rva003A2700Record@@QBEPBVVector3@@XZ absent-from-retail
	const Vector3 *location() const { return reinterpret_cast<const Vector3 *>(&m_location); }
};

class Rva002BC260Goal
{
public:
	void finalize();

private:
	char m_unreconstructed000[0x2c];
	_STL::vector<Rva003A2700Record> m_records;	// +0x2C
	float m_totalLength;				// +0x38
	char m_unreconstructed03C[0x18];
	Coord3D m_end;					// +0x54
};

void Rva002BC260Goal::finalize()
{
	int count = m_records.size() - 3;
	for (int i = 0; i < count; ++i)
	{
		m_records[i].m_length = 0;

		Vector3 previous;
		catmullRom(&previous, m_records[i].location(), m_records[i + 1].location(),
			m_records[i + 2].location(), m_records[i + 3].location(), 0.0f, false);

		for (int j = 0; j < 10; ++j)
		{
			float t = (j + 1) * 0.1f;
			Vector3 point;
			catmullRom(&point, m_records[i].location(), m_records[i + 1].location(),
				m_records[i + 2].location(), m_records[i + 3].location(), t, false);

			Vector3 delta;
			Vector3::Subtract(point, previous, &delta);
			float distance = delta.Length();
			m_records[i].m_length += distance;
			m_records[i].m_distances[j] = distance;
			m_records[i].m_samples[j] = point;
			previous = point;
		}

		m_totalLength += m_records[i].m_length;
	}

	m_end = m_records[m_records.size() - 2].m_location;
}
