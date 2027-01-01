// cl: /DNDEBUG /MD /EHsc /O2 /D_STLP_USE_STATIC_LIB
// stlport
// Retail RVA 0x00762F40, 590 bytes (ret 4): slot 0 of the W3DModelDraw
// draw-interface vtable (VA 0x01122408, ILT 0x0003D974; slot 1 is the matched
// W3DModelDraw::setPauseAnimation), shared by seven draw classes. The body is
// Zero Hour's W3DModelDraw::updateBonesForClientParticleSystems loop (move each
// tracked client particle system to its bone) reshaped by BFME: the trackers
// sit in a STLport list at +0x3C of the interface, systems come back as
// by-value handles from ParticleSystemManager::findParticleSystem, a
// module-data flag (+0xFE) switches to the drawable's named-bone lookup, and
// a bool argument stops the walk at the first system whose +0x1AB byte is
// clear. The ILT contradicts the Zero Hour decoration (with or without the
// argument), so the method keeps an address-derived name.
// `this` is the draw-interface subobject: the module data and drawable sit
// just before it (-8/-4); the view models that with the primary base.

#define _STLP_USE_NEWALLOC 1
#include <list>

typedef bool Bool;

enum ParticleSystemID { INVALID_PARTICLE_SYSTEM_ID = 0 };

class Matrix3D
{
public:
	Matrix3D() {}
	__forceinline Matrix3D(const Matrix3D &o)
	{
		m[0] = o.m[0];
		m[1] = o.m[1];
		m[2] = o.m[2];
		m[3] = o.m[3];
		m[4] = o.m[4];
		m[5] = o.m[5];
		m[6] = o.m[6];
		m[7] = o.m[7];
		m[8] = o.m[8];
		m[9] = o.m[9];
		m[10] = o.m[10];
		m[11] = o.m[11];
	}
	float m[12];
};

extern const char g_bfmeEmptyAscii[];

#include "../../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// The list element (copy constructor at 0x00762E80): system id, bone index,
// bone name and two scalars.
class Rva00762E80
{
public:
	Rva00762E80(const Rva00762E80 &other);

	ParticleSystemID m_id;
	int m_boneIndex;
	AsciiString m_boneName;
	int m_0c;
	char m_10;
};

class Drawable
{
public:
	Bool getCurrentWorldspaceClientBonePositions(const char *boneName, Matrix3D &transform) const;
};

class ParticleSystem
{
public:
	void start(void);
	void stop(void);
	void setLocalTransform(const Matrix3D *transform);
	void setSkipParentXfrm(Bool enable);
	Bool isActive() const { return m_1ab; }

	unsigned char m_pad[0x1AB];
	Bool m_1ab;
};

class ParticleSystemZA;
ParticleSystemZA *bfmeNullSystemZA(void);

#include "../../../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class BfmeParticleSystemHandle
{
public:
	~BfmeParticleSystemHandle() { ((TrackingPtr<FXParticleSystem::ParticleSystem> *)this)->~TrackingPtr(); }

	ParticleSystem *operator->() const
	{
		if (!m_system)
			return (ParticleSystem *)bfmeNullSystemZA();
		return m_system;
	}

	ParticleSystem *m_system;
	BfmeParticleSystemHandle *m_previous;
	BfmeParticleSystemHandle *m_next;
};

namespace FXParticleSystem
{
enum ParticleSystemID
{
	INVALID_PARTICLE_SYSTEM_ID = 0
};

class ParticleSystemManager
{
public:
	TrackingPtr<ParticleSystem> findParticleSystem( ParticleSystemID id );
};
}

class ParticleSystemManager
{
	friend class W3DModelDraw;
private:
};

extern ParticleSystemManager *TheParticleSystemManager;

class RenderObjClass
{
public:
	virtual void slot00() = 0; virtual void slot01() = 0; virtual void slot02() = 0; virtual void slot03() = 0;
	virtual void slot04() = 0; virtual void slot05() = 0; virtual void slot06() = 0; virtual void slot07() = 0;
	virtual void slot08() = 0; virtual void slot09() = 0; virtual void slot10() = 0; virtual void slot11() = 0;
	virtual void slot12() = 0; virtual void slot13() = 0; virtual void slot14() = 0; virtual void slot15() = 0;
	virtual void slot16() = 0; virtual void slot17() = 0; virtual void slot18() = 0; virtual void slot19() = 0;
	virtual void slot20() = 0; virtual void slot21() = 0; virtual void slot22() = 0; virtual void slot23() = 0;
	virtual void slot24() = 0; virtual void slot25() = 0; virtual void slot26() = 0; virtual void slot27() = 0;
	virtual void slot28() = 0; virtual void slot29() = 0; virtual void slot30() = 0; virtual void slot31() = 0;
	virtual void slot32() = 0; virtual void slot33() = 0; virtual void slot34() = 0; virtual void slot35() = 0;
	virtual void slot36() = 0; virtual void slot37() = 0; virtual void slot38() = 0; virtual void slot39() = 0;
	virtual void slot40() = 0; virtual void slot41() = 0; virtual void slot42() = 0; virtual void slot43() = 0;
	virtual void slot44() = 0; virtual void slot45() = 0; virtual void slot46() = 0; virtual void slot47() = 0;
	virtual void slot48() = 0; virtual void slot49() = 0;
	virtual const Matrix3D &Get_Bone_Transform(int boneIndex) = 0;		// +0xC8
	virtual void slot51() = 0;
	virtual Bool slot52(int boneIndex) = 0;							// +0xD0
};

class W3DModelDrawModuleData
{
public:
	unsigned char m_pad[0xFE];
	Bool m_useNamedBones;
};

class W3DModelDrawModuleView
{
public:
	virtual void slot00();

protected:
	const W3DModelDrawModuleData *m_moduleData;		// interface -8
	Drawable *m_drawable;								// interface -4
};

class W3DModelDrawInterfaceView
{
public:
	virtual Bool rva00762F40(Bool stopAtInactive) = 0;
};

class W3DModelDraw : public W3DModelDrawModuleView, public W3DModelDrawInterfaceView
{
public:
	virtual Bool rva00762F40(Bool stopAtInactive);

private:
	const W3DModelDrawModuleData *getW3DModelDrawModuleData() const { return m_moduleData; }

	void *m_curState;									// interface +0x04
	unsigned char m_pad08[0x28 - 0x08];
	RenderObjClass *m_renderObject;					// interface +0x28
	unsigned char m_pad2c[0x3C - 0x2C];
	_STL::list<Rva00762E80> m_particleSystemIDs;		// interface +0x3C
};

// ?rva00762F40@W3DModelDraw@@UAE_N_N@Z
Bool W3DModelDraw::rva00762F40(Bool stopAtInactive)
{
	if (m_curState == 0)
		return true;
	if (m_renderObject == 0)
		return true;
	if (m_drawable == 0)
		return true;
	for (_STL::list<Rva00762E80>::iterator it = m_particleSystemIDs.begin();
		it != m_particleSystemIDs.end(); ++it)
	{
		TrackingPtr<FXParticleSystem::ParticleSystem> found = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->findParticleSystem( (FXParticleSystem::ParticleSystemID)( (*it).m_id ) );
		BfmeParticleSystemHandle &sys = (BfmeParticleSystemHandle &)found;
		if (sys.m_system == 0)
			continue;
		if (!sys->isActive() && stopAtInactive)
			return true;

		int boneIndex = (*it).m_boneIndex;
		if (getW3DModelDrawModuleData()->m_useNamedBones)
		{
			Rva00762E80 tracker(*it);
			Matrix3D transform;
			if (m_drawable->getCurrentWorldspaceClientBonePositions(tracker.m_boneName.str(), transform))
			{
				sys->setLocalTransform(&transform);
				sys->setSkipParentXfrm(true);
				continue;
			}
		}
		else if (boneIndex != 0)
		{
			if (m_renderObject->slot52(boneIndex))
				sys->start();
			else
				sys->stop();
			Matrix3D originalTransform = m_renderObject->Get_Bone_Transform(boneIndex);
			sys->setLocalTransform(&originalTransform);
			sys->setSkipParentXfrm(true);
		}
	}
	return true;
}
