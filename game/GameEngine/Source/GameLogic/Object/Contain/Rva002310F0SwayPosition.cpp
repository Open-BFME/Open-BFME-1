// cl: /O2 /DNDEBUG /DWIN32 /MD /EHsc
// Retail 0x002310F0 (1744 bytes, ret 0xc): interface slot 7 of the Army of the
// Dead horde contain, next to the plain horde version at 0x002458B0. Returns where
// a member should stand: its formation offset on the recorded path, swayed by two
// sine waves, spread out for scattering members, and lifted over a large unit
// that walks through the horde. The owning object starts 0xE4 bytes before the
// interface. Names stay address-derived; the owner spelling is not proven here.
// The bodies of BfmeMemberIndexMap::find and Coord2D::toAngle
// are visible but not inlined, so the compiler knows they keep no address.
#include <math.h>
#pragma intrinsic(sin, cos, sqrt, fabs)

float Cos(float);
float Sin(float);

#include "../../../../../Libraries/Include/Lib/Coord3D.h"

// class-gate: allow Coord2D retail calls toAngle out of line and passes the class spelling (PBVCoord2D)
class Coord2D
{
public:
	float toAngle() const;
	float length(void) const { return sqrtf(x * x + y * y); }
	void normalize(void)
	{
		float len = length();
		if (len != 0.0f)
		{
			x /= len;
			y /= len;
		}
	}
	float x;
	float y;
};

enum PathfindLayerEnum
{
	LAYER_INVALID = 0
};

class BfmeSub1CC_EC3
{
public:
	float effectiveMaxSpeed(void *object);
};
class Locomotor
{
public:
	float getPreferredHeight(void) const;
};
struct AIView002310F0
{
	unsigned char m_pad000[0x1cc];
	Locomotor *m_locomotor;
};

class Object
{
public:
	int getLayer(void) const;

	unsigned char m_pad000[0x74];
	int m_id;
	unsigned char m_pad078[0x128 - 0x78];
	unsigned int m_flags128;
	unsigned char m_pad12C[0x204 - 0x12c];
	AIView002310F0 *m_ai;
};
class Thing
{
public:
	const Coord3D *getUnitDirectionVector2D(void) const;
};

class TerrainLogic
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18();
	virtual float getLayerHeight(float x, float y, PathfindLayerEnum layer, Coord3D *normal, bool clip);
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48();
	virtual bool isUnderwater(float x, float y, float *waterZ, float *terrainZ);
};
extern TerrainLogic *TheTerrainLogic;

class GameLogic
{
public:
	unsigned int getFrame(void) const { return m_frame; }
	unsigned char m_pad00[0x3c];
	unsigned int m_frame;
};
extern GameLogic *TheGameLogic;

float ACos(float value);
inline __declspec(noinline) float Coord2D::toAngle() const
{
	float len = (float)sqrt(x * x + y * y);
	if (len == 0.0f)
		return 0.0f;
	float cosine = x / len;
	if (cosine < -1.0f)
		cosine = -1.0f;
	if (cosine > 1.0f)
		cosine = 1.0f;
	if (y < 0.0f)
		return -ACos(cosine);
	return ACos(cosine);
}

struct ModuleData002310F0
{
	unsigned char m_pad000[0x2f4];
	float m_frequencyScale;
	float m_frequencyRandomness;
	float m_amplitudeScale;
	float m_amplitudeRandomness;
	float m_stillAmplitude;
	float m_frequencyScaleZ;
	float m_frequencyRandomnessZ;
	float m_amplitudeScaleZ;
	float m_amplitudeRandomnessZ;
	float m_stillAmplitudeZ;
	float m_oathFulfilledZFactor;
	float m_largeUnitHeightFactor;
	float m_largeUnitMinHeight;
	float m_largeUnitMaxHeight;
	unsigned int m_largeUnitTimeout;
	float m_largeUnitTailOff;
	float m_scatterSpeedFactor;
	float m_scatterRandomness;
};

struct BfmeMemberIndexNode
{
	unsigned char m_pad00[0x14];
	int m_index;
};
struct BfmeMemberIndexIterator
{
	BfmeMemberIndexNode *m_node;
	BfmeMemberIndexIterator() {}
	BfmeMemberIndexIterator(const BfmeMemberIndexIterator &other) : m_node(other.m_node) {}
};
class BfmeMemberIndexMap
{
public:
	BfmeMemberIndexIterator find(const int &id);
	BfmeMemberIndexNode *m_header;
};

struct KeyNode002310F0 { unsigned m_color; KeyNode002310F0 *m_parent, *m_left, *m_right; int m_key, m_value; };
inline __declspec(noinline) BfmeMemberIndexIterator BfmeMemberIndexMap::find(const int &id)
{
	KeyNode002310F0 *header = (KeyNode002310F0 *)m_header;
	KeyNode002310F0 *y = header;
	KeyNode002310F0 *x = header->m_parent;
	while (x != 0)
		if (!(x->m_key < id))
			y = x, x = x->m_left;
		else
			x = x->m_right;
	BfmeMemberIndexIterator it;
	it.m_node = (BfmeMemberIndexNode *)y;
	if (y == header || id < y->m_key)
		it.m_node = m_header;
	return it;
}

class BfmePairDH
{
public:
	BfmePairDH(void) {}
	float m_x;
	float m_y;
};
class Gen_002301A0
{
public:
	BfmePairDH bfmeGet(int index) const;
};

struct Rva00233F30Offset
{
	Rva00233F30Offset() {}
	Rva00233F30Offset(const Rva00233F30Offset &that) : x(that.x), y(that.y) {}
	float x;
	float y;
};
struct BfmeRva44E60Record
{
	BfmeRva44E60Record(void);
	BfmeRva44E60Record(const BfmeRva44E60Record &other);
	int m_dword00;
	Rva00233F30Offset m_pair04;
	float m_float0C;
};
class Rva00233F30
{
public:
	Rva00233F30Offset rotatedOffset(const Coord2D *direction);
	BfmeRva44E60Record rva002350c0(int index);
};

struct Wave002310F0
{
	float m_phase;
	float m_amplitude;
	float m_frequency;
	float m_phaseZ;
	float m_amplitudeZ;
	float m_frequencyZ;
};
struct PathSlot002310F0
{
	float m_key;
	float m_angle;
	Coord3D m_position;
	int m_14;
};

class Rva002458B0Host
{
public:
	Coord3D *rva002458b0(Coord3D *out, Object *member, float scalar);
};

class Rva002310F0Host;
class Owner002310F0
{
public:
	int getMemberIndex(int id)
	{
		const BfmeMemberIndexIterator &it = m_memberIndices.find(id);
		return it.m_node != m_memberIndices.m_header ? it.m_node->m_index : 0;
	}
	void *m_vtable;
	const ModuleData002310F0 *m_moduleData;
	Object *m_object;
	unsigned char m_pad00C[0x120 - 0x0c];
	BfmeMemberIndexMap m_memberIndices;
};

// Interface part of the horde contain; the owning object starts 0xE4 bytes before it.
class Rva002310F0Host
{
public:
	Coord3D *rva002310f0(Coord3D *out, Object *member, float scalar);
	Owner002310F0 *owner(void) { return (Owner002310F0 *)((char *)this - 0xe4); }

	void *m_vtable;
	bool m_moving; // +0x004
	unsigned char m_pad005[0x58 - 0x05];
	bool m_058;
	unsigned char m_pad059[0x118 - 0x59];
	bool m_118;
	unsigned char m_pad119[0x140 - 0x119];
	Wave002310F0 *m_wavesBegin; // +0x140
	Wave002310F0 *m_wavesEnd;
	Wave002310F0 *m_wavesStorage;
	int m_trackedLargeUnit; // +0x14C
	unsigned int m_largeUnitFrame;
	Coord3D m_trackedPosition; // +0x154
	float m_largeUnitRadius; // +0x160
	float m_largeUnitHeight;
	float m_scatterDistance; // +0x168
	unsigned char m_pad16C[0x530 - 0x16c];
	PathSlot002310F0 m_slots[20]; // +0x530
	int m_slotCount; // +0x710
};

static __forceinline float falloff002310F0(float t)
{
	float a = (float)sqrt(t) * t;
	float b = t * t;
	b *= 1.0f - t;
	return a + b;
}

Coord3D *Rva002310F0Host::rva002310f0(Coord3D *out, Object *member, float scalar)
{
	if (m_118)
	{
		((Rva002458B0Host *)this)->rva002458b0(out, member, scalar);
		return out;
	}
	int index = owner()->getMemberIndex(member->m_id);
	Coord3D pos;
	float angle;
	Coord3D forward;
	Coord3D side;
	{
		BfmePairDH offset = ((Gen_002301A0 *)owner())->bfmeGet(index);
		int i;
		for (i = m_slotCount - 1; i > 0; --i)
		{
			if (m_slots[i].m_key == offset.m_x)
				break;
		}
		if (i < 0)
			i = 0;
		pos = m_slots[i].m_position;
		angle = m_slots[i].m_angle;
		forward.y = (float)sin(angle);
		side.x = forward.y;
		pos.x -= offset.m_y * side.x;
		forward.x = (float)cos(angle);
		pos.y += offset.m_y * forward.x;
	}
	const ModuleData002310F0 *data = owner()->m_moduleData;
	if (!m_058 || (unsigned int)index >= (unsigned int)(m_wavesEnd - m_wavesBegin))
	{
		out->x = pos.x;
		out->y = pos.y;
		out->z = pos.z;
		return out;
	}
	Object *me = owner()->m_object;
	float speedRatio = 0.0f;
	if (me->m_ai)
	{
		Locomotor *loco = me->m_ai->m_locomotor;
		speedRatio = loco->getPreferredHeight() / ((BfmeSub1CC_EC3 *)loco)->effectiveMaxSpeed(me);
	}
	float still = data->m_stillAmplitude;
	if (still < 0.0f)
		still = 0.0f;
	if (still > 1.0f)
		still = 1.0f;
	if (still > 0.01f)
		m_moving = true;
	Wave002310F0 *wave = &m_wavesBegin[index];
	Coord2D sway;
	sway.y = (float)sin(wave->m_phase + wave->m_frequency * ((float)TheGameLogic->getFrame() * data->m_frequencyScale)) * wave->m_amplitude;
	sway.y = ((1.0f - still) * speedRatio + still) * data->m_amplitudeScale * sway.y;
	sway.x = 0.0f;
	Rva00233F30Offset dir = ((Rva00233F30 *)owner())->rotatedOffset(&sway);
	float len = sway.length();
	float heading = sway.toAngle() + angle;
	dir.x = Cos(heading);
	dir.y = Sin(heading);
	dir.x *= len;
	dir.y *= len;
	float stillZ = data->m_stillAmplitudeZ;
	if (stillZ < 0.0f)
		stillZ = 0.0f;
	if (stillZ > 1.0f)
		stillZ = 1.0f;
	if (stillZ > 0.01f)
		m_moving = true;
	float bob = 0.95f + (float)sin(wave->m_phaseZ + wave->m_frequencyZ * ((float)TheGameLogic->getFrame() * data->m_frequencyScaleZ)) * wave->m_amplitudeZ;
	bob = ((1.0f - stillZ) * speedRatio + stillZ) * data->m_amplitudeScaleZ * bob;
	if (member->m_flags128 & 0x1000)
	{
		Coord2D spread = *(const Coord2D *)&((Rva00233F30 *)owner())->rva002350c0(index).m_pair04;
		spread.normalize();
		float s = data->m_scatterSpeedFactor * m_scatterDistance;
		s += (float)(index % 5) * data->m_scatterRandomness * m_scatterDistance * 0.25f;
		spread.x *= s;
		spread.y *= s;
		dir.x += spread.x;
		dir.y += spread.y;
	}
	pos.x += dir.x;
	pos.y += dir.y;
	float waterZ;
	if (TheTerrainLogic->isUnderwater(pos.x, pos.y, &waterZ, 0))
		pos.z = waterZ;
	else
		pos.z = TheTerrainLogic->getLayerHeight(pos.x, pos.y, (PathfindLayerEnum)me->getLayer(), 0, true);
	pos.z += bob;
	if (m_trackedLargeUnit)
	{
		float maxHeight = data->m_largeUnitHeightFactor * m_largeUnitHeight;
		if (maxHeight > data->m_largeUnitMaxHeight)
			maxHeight = data->m_largeUnitMaxHeight;
		if (maxHeight < data->m_largeUnitMinHeight)
			maxHeight = data->m_largeUnitMinHeight;
		unsigned int elapsed = TheGameLogic->getFrame() - m_largeUnitFrame;
		if (elapsed >= data->m_largeUnitTimeout)
		{
			m_trackedLargeUnit = 0;
			out->x = pos.x;
			out->y = pos.y;
			out->z = pos.z;
			return out;
		}
		float falloff = 1.0f;
		int half = data->m_largeUnitTimeout / 2;
		if (elapsed > (unsigned int)half)
			falloff = 1.0f - (float)(elapsed - half) / half;
		Coord3D delta;
		delta.x = pos.x - m_trackedPosition.x;
		delta.y = pos.y - m_trackedPosition.y;
		const Coord3D *facing = ((Thing *)me)->getUnitDirectionVector2D();
		forward.x = facing->x;
		forward.y = facing->y;
		side.x = -forward.y;
		side.y = forward.x;
		float along = (float)fabs(delta.x * forward.x + delta.y * forward.y);
		float across = (float)fabs(delta.x * side.x + delta.y * side.y);
		across -= m_largeUnitRadius;
		if (across < 0.0f)
			across = 0.0f;
		float distance = along + across;
		float radius = data->m_largeUnitTailOff * maxHeight;
		if (distance < radius)
		{
			float lift = (1.0f - falloff002310F0(distance / radius)) * maxHeight;
			lift *= falloff;
			pos.z += lift;
		}
	}
	if (member->m_flags128 & 0x1000)
	{
		float rank = data->m_scatterSpeedFactor * data->m_oathFulfilledZFactor * m_scatterDistance;
		rank = (float)((index + 2) % 5) * data->m_scatterRandomness * data->m_oathFulfilledZFactor * m_scatterDistance * 0.25f + rank;
		pos.z += rank;
	}
	out->x = pos.x;
	out->y = pos.y;
	out->z = pos.z;
	return out;
}
