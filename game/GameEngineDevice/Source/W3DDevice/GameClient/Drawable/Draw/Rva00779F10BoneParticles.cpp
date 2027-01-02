// ?rva00779F10@Rva0077B3F0@@QAEXXZ
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/shims
// stlport
//
// Retail 0x00779F10, 2480 bytes: BFME's version of Zero Hour's
// W3DModelDraw::recalcBonesForClientParticleSystems, grown into a list-driven
// pass.  It merges the bone particle list of the current state with a second
// list, keeps or retires tracked systems by key, creates the new ones, places
// each by pristine bone, bone transform or scaled bone translation, and records
// a tracker at the front or back of the list at +0x48.
//
// The link order does not support the Zero Hour name for this address, so the
// body keeps the address-derived name that its caller already uses.
//
// applyIndicatorColor() reads the colour sink into a local before testing it.
// Testing and reading the member twice gives the handle's system one more
// weighted use than the object pointer, and the two trade esi and edi.

#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#include "rendobj.h"
#include "../../../../../../Libraries/Include/Lib/Coord3D.h"
#include <list>
#include "ascii_string.h"

typedef bool Bool;
typedef int Int;
typedef float Real;
typedef unsigned int Color;

enum ParticleSystemID
{
	INVALID_PARTICLE_SYSTEM_ID = 0
};

class Drawable;
class ParticleSystemTemplate;

class Object
{
public:
	Color getIndicatorColor() const;
};

// The per-system colour sink at ParticleSystem+0x1B0; only its slot 4 is used.
class Rva00779F10ColorSink
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void setColor(Color color);
};

class ParticleSystem
{
public:
	void destroy();
	void setPosition(const Coord3D *pos);
	void rotateLocalTransformZ(Real rotation);
	void setLocalTransform(const Matrix3D *transform);
	void attachToDrawable(const Drawable *drawable);
	void setSaveable(Bool saveable);
	void stop();

	// Not the seven byte body at 0x0049C950: this view keeps the id at another offset.
	// ?systemIDInline@ParticleSystem@@QBE?AW4ParticleSystemID@@XZ absent-from-retail
	ParticleSystemID systemIDInline() const { return m_systemID; }
	void applyIndicatorColor(Color color)
	{
		Rva00779F10ColorSink *sink = m_colorSink;
		if (sink)
			sink->setColor(color);
	}

	char m_pad000[0x98];
	void *m_handleHead;
	void *m_handleTail;
	char m_pad0a0[0xac - 0xa0];
	ParticleSystemID m_systemID;
	char m_pad0b0[0x1ab - 0xb0];
	Bool m_localTransformMode;
	char m_pad1ac[0x1b0 - 0x1ac];
	Rva00779F10ColorSink *m_colorSink;
};

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}

// The intrusive handle the BFME particle-system manager hands out: the handle
// links itself into the system's handle list at +0x98/+0x9C.
#include "../../../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem
{
public:
	unsigned char m_unreconstructed00[ 0x98 ];
	TrackingPtr<ParticleSystem> *m_firstTrackingPtr;
	TrackingPtr<ParticleSystem> *m_lastTrackingPtr;
};
}

class BfmeParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	operator Bool() const { return m_obj != 0; }

	ParticleSystem *operator->() const
	{
		if (!m_obj)
			return Make00001B18();
		return (ParticleSystem *)m_obj;
	}

};

class W3DModelDraw;

namespace FXParticleSystem
{
enum ParticleSystemID
{
	INVALID_PARTICLE_SYSTEM_ID = 0
};

class ParticleSystemTemplate;

class ParticleSystemManager
{
public:
	TrackingPtr<ParticleSystem> createParticleSystem( ParticleSystemTemplate *sysTemplate, bool createSlaves );
	TrackingPtr<ParticleSystem> findParticleSystem( ParticleSystemID id );
};
}

class ParticleSystemManager
{
	friend class W3DModelDraw;

public:

private:
};

extern ParticleSystemManager *TheParticleSystemManager;

class Drawable
{
public:
	Int getPristineBonePositions(const char *boneNamePrefix, Int startIndex, Coord3D *positions,
		Matrix3D *transforms, Int maxBones) const;
	Real getScale() const;
	Bool isDrawableEffectivelyHidden() const;
	Object *getObject() const { return m_object; }

	char m_pad000[0xfc];
	Object *m_object;
	char m_pad100[0x110 - 0x100];
	unsigned int m_status;
	char m_pad114[0x2ec - 0x114];
	Int m_int2ec;
};

enum
{
	DRAWABLE_STATUS_NO_STATE_PARTICLES = 0x08
};

typedef void (*Rva00779F10Callback)(Int userData, ParticleSystemID id);

// One bone particle entry; the element type keeps the name its out-of-line
// _Construct is pinned under.
struct Rva0076A930Element
{
	AsciiString boneName;
	Bool localTransform;
	Int drawableFilter;
	Int key;
	Int mode;
	Int userData;
	Rva00779F10Callback callback;
	const ParticleSystemTemplate *particleSystemTemplate;
	Bool useIndicatorColor;
};

// One tracked system; likewise named by its pinned _Construct.
struct Rva0076AA30Element
{
	ParticleSystemID id;
	Int boneIndex;
	AsciiString boneName;
	Int key;
	Bool retired;
};

// Both constructors are out of line in retail: ILT 0x00028524 -> 0x00764FA0
// and ILT 0x00040AE3 -> 0x00765040.
extern "C" void __identifier("?Open2Construct764FA0@@YAXPAVOpen2Rec764FA0@@ABV1@@Z")();
extern "C" void __identifier("?Open2Construct65040@@YAXPAVOpen265040Record@@ABV1@@Z")();

namespace _STL
{
template <> __forceinline void _Construct<Rva0076A930Element, Rva0076A930Element>(Rva0076A930Element *destination,
	const Rva0076A930Element &value)
{
	typedef void (__cdecl *Construct)(Rva0076A930Element *, const Rva0076A930Element &);
	((Construct)&__identifier("?Open2Construct764FA0@@YAXPAVOpen2Rec764FA0@@ABV1@@Z"))(destination, value);
}
template <> __forceinline void _Construct<Rva0076AA30Element, Rva0076AA30Element>(Rva0076AA30Element *destination,
	const Rva0076AA30Element &value)
{
	typedef void (__cdecl *Construct)(Rva0076AA30Element *, const Rva0076AA30Element &);
	((Construct)&__identifier("?Open2Construct65040@@YAXPAVOpen265040Record@@ABV1@@Z"))(destination, value);
}
}

// Zero Hour's name for the tracker record.
typedef Rva0076AA30Element ParticleSysTrackerType;

struct ModelConditionInfo
{
	char m_pad00[0x50];
	std::list<Rva0076A930Element> m_particleSysBones;
};

struct Rva00779F10Extra
{
	char m_pad00[0x9c];
	std::list<Rva0076A930Element> m_particleSysBones;
};

struct W3DModelDrawModuleData
{
	char m_pad00[0xfe];
	Bool m_usePristineBones;
};

class W3DModelDrawPrimaryBase
{
public:
	virtual void sharedSlot();
	W3DModelDrawModuleData *m_moduleData;
	Drawable *m_drawable;
};

class W3DModelDrawSecondaryBase
{
public:
#define MD_SLOT(n) virtual void v##n();
	MD_SLOT(00) MD_SLOT(01) MD_SLOT(02) MD_SLOT(03) MD_SLOT(04) MD_SLOT(05) MD_SLOT(06) MD_SLOT(07)
	MD_SLOT(08) MD_SLOT(09) MD_SLOT(10) MD_SLOT(11) MD_SLOT(12) MD_SLOT(13) MD_SLOT(14) MD_SLOT(15)
	MD_SLOT(16) MD_SLOT(17) MD_SLOT(18) MD_SLOT(19) MD_SLOT(20) MD_SLOT(21) MD_SLOT(22) MD_SLOT(23)
	MD_SLOT(24) MD_SLOT(25)
#undef MD_SLOT
	virtual void slot068(Bool value);
};

class W3DModelDraw : public W3DModelDrawPrimaryBase, public W3DModelDrawSecondaryBase
{
public:
	void rva00779910();

protected:
	const W3DModelDrawModuleData *getW3DModelDrawModuleData() const { return m_moduleData; }
	Drawable *getDrawable() const { return m_drawable; }

	void updateBoneParticleSystem(Rva0076A930Element info, const Drawable *drawable);
	void createBoneParticleSystem(const Rva0076A930Element &info, const Drawable *drawable);

	Rva00779F10Extra *m_extra010;
	const ModelConditionInfo *m_curState;
	char m_pad018[0x2c - 0x18];
	Bool m_needRecalcBoneParticleSystems;
	Bool m_fullyObscuredByShroud;
	char m_pad02e[0x34 - 0x2e];
	RenderObjClass *m_renderObject;
	char m_pad038[0x48 - 0x38];
	std::list<ParticleSysTrackerType> m_particleSystemIDs;
};

// The caller at 0x0077B3F0 records this body under the address-derived name.
class Rva0077B3F0 : public W3DModelDraw
{
public:
	void rva00779F10();
};

// Creates the system of one bone entry, places it and records its tracker.
// ?createBoneParticleSystem@W3DModelDraw@@IAEXABURva0076A930Element@@PBVDrawable@@@Z absent-from-retail
__forceinline void W3DModelDraw::createBoneParticleSystem(const Rva0076A930Element &info,
	const Drawable *drawable)
{
	TrackingPtr<FXParticleSystem::ParticleSystem> created = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->createParticleSystem( (FXParticleSystem::ParticleSystemTemplate *)info.particleSystemTemplate, true );
	BfmeParticleSystemHandle &handle = (BfmeParticleSystemHandle &)created;
	if (!handle)
		return;

	if (info.drawableFilter != 0)
	{
		Int current = drawable->m_int2ec;
		if (current != info.drawableFilter)
			return;
	}

	Coord3D pos;
	pos.x = 0.0f;
	pos.y = 0.0f;
	pos.z = 0.0f;
	Real rotation = 0.0f;
	Int boneIndex = m_renderObject ? m_renderObject->Get_Bone_Index(info.boneName.str()) : 0;

	if (getW3DModelDrawModuleData()->m_usePristineBones)
	{
		Matrix3D transform;
		if (getDrawable()->getPristineBonePositions(info.boneName.str(), 0, 0, &transform, 1))
			handle->setLocalTransform(&transform);
	}
	else if (info.localTransform)
	{
		if (boneIndex != 0 && m_renderObject)
		{
			Matrix3D transform = m_renderObject->Get_Bone_Transform(boneIndex);
			handle->setLocalTransform(&transform);
		}
		else
		{
			handle->setPosition(&pos);
			handle->rotateLocalTransformZ(0.0f);
		}
	}
	else
	{
		if (boneIndex != 0 && m_renderObject)
		{
			// The bone is read with the object at the origin and scaled as drawn.
			Matrix3D originalTransform = m_renderObject->Get_Transform();
			Matrix3D tmp(true);
			tmp.Scale(getDrawable()->getScale());
			m_renderObject->Set_Transform(tmp);
			const Matrix3D boneTransform = m_renderObject->Get_Bone_Transform(boneIndex);
			Vector3 vpos = boneTransform.Get_Translation();
			rotation = boneTransform.Get_Z_Rotation();
			m_renderObject->Set_Transform(originalTransform);
			pos.x = vpos.X;
			pos.y = vpos.Y;
			pos.z = vpos.Z;
		}
		handle->setPosition(&pos);
		handle->rotateLocalTransformZ(rotation);
	}

	handle->attachToDrawable(drawable);
	handle->setSaveable(false);
	handle->m_localTransformMode = info.localTransform;

	Object *obj = drawable->getObject();
	if (obj && info.useIndicatorColor)
		handle->applyIndicatorColor(obj->getIndicatorColor());

	if (drawable->isDrawableEffectivelyHidden() || m_fullyObscuredByShroud)
		handle->stop();

	ParticleSysTrackerType tracker;
	tracker.id = handle->m_systemID;
	tracker.boneIndex = boneIndex;
	tracker.boneName = info.boneName;
	tracker.key = info.key;
	tracker.retired = false;

	if (info.callback)
		info.callback(info.userData, handle->systemIDInline());

	if (handle->m_localTransformMode)
		m_particleSystemIDs.push_front(tracker);
	else
		m_particleSystemIDs.push_back(tracker);
}

// Handles one bone entry.  A tracked system with the same key is kept, retired
// or destroyed by the entry's mode; otherwise a new system is created.
// ?updateBoneParticleSystem@W3DModelDraw@@IAEXURva0076A930Element@@PBVDrawable@@@Z absent-from-retail
__forceinline void W3DModelDraw::updateBoneParticleSystem(Rva0076A930Element info,
	const Drawable *drawable)
{
	if (info.key != 0)
	{
		std::list<ParticleSysTrackerType>::iterator t = m_particleSystemIDs.begin();
		while (t != m_particleSystemIDs.end())
		{
			if (t->key != info.key)
			{
				++t;
				continue;
			}

			Int mode = info.mode;
			if (mode == 3)
				return;
			if (t->retired)
				return;

			if (mode == 2 || mode == 1)
			{
				TrackingPtr<FXParticleSystem::ParticleSystem> found = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->findParticleSystem( (FXParticleSystem::ParticleSystemID)t->id );
				BfmeParticleSystemHandle &existing = (BfmeParticleSystemHandle &)found;
				if (existing)
					existing->destroy();
				if (mode == 1)
					m_particleSystemIDs.erase(t);
				else if (mode == 2)
					t->retired = true;
				return;
			}
			++t;
		}
	}

	if (info.particleSystemTemplate == 0)
		return;

	createBoneParticleSystem(info, drawable);
}

// W3DModelDraw::recalcBonesForClientParticleSystems in Zero Hour.
void Rva0077B3F0::rva00779F10()
{
	if (m_needRecalcBoneParticleSystems)
	{
		const Drawable *drawable = getDrawable();
		if (drawable == 0)
			return;

		if (m_curState != 0 && (drawable->m_status & DRAWABLE_STATUS_NO_STATE_PARTICLES) == 0)
		{
			std::list<Rva0076A930Element> bones;
			std::list<Rva0076A930Element>::const_iterator src;
			for (src = m_curState->m_particleSysBones.begin();
				src != m_curState->m_particleSysBones.end(); ++src)
				bones.push_back(*src);
			for (src = m_extra010->m_particleSysBones.begin();
				src != m_extra010->m_particleSysBones.end(); ++src)
				bones.push_back(*src);

			std::list<Rva0076A930Element>::iterator it = bones.begin();
			while (it != bones.end())
			{
				updateBoneParticleSystem(*it, drawable);
				++it;
			}
			bones.clear();
		}
		m_needRecalcBoneParticleSystems = false;
	}
	else
	{
		slot068(true);
		rva00779910();
	}
}

// Both names are the body at 0x00764FA0.
#pragma comment(linker, "/alternatename:??$_Construct@URva0076A930Element@@U1@@_STL@@YAXPAURva0076A930Element@@ABU1@@Z=?Open2Construct764FA0@@YAXPAVOpen2Rec764FA0@@ABV1@@Z")
// Both names are the body at 0x00765040.
#pragma comment(linker, "/alternatename:??$_Construct@URva0076AA30Element@@U1@@_STL@@YAXPAURva0076AA30Element@@ABU1@@Z=?Open2Construct65040@@YAXPAVOpen265040Record@@ABV1@@Z")
