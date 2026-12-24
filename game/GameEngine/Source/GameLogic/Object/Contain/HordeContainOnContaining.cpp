// HordeContain::onContaining, retail 0x0023F1A0, 507 bytes.
// Slot of the ContainModuleInterface base at +0x20, so `this` arrives there and
// the module fields sit at negative offsets, as in HordeContainOnRemoving.cpp.
// The thunk table confirms the name. The order of the steps follows the BFME 2
// version of the function.
// cl: /DNDEBUG /DWIN32 /MD /EHsc
// stlport
#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <bitset>

template <int NUMBITS>
class BitFlags
{
public:
	enum _dummy_kInit { kInit };
	BitFlags(_dummy_kInit, Int index)
	{
		m_bits.set(index);
	}

private:
	_STL::bitset<NUMBITS> m_bits;
};

typedef BitFlags<86> ObjectStatusMaskType;

class Rva00413FF0GuardedVCall
{
public:
	void forward(Int value);
};

class Rva004141A0GuardedVCall
{
public:
	void forward(Int first, Int second);
};

class Drawable
{
public:
	Bool isActive() const { return m_active; }

	UnsignedByte m_pad00[0x3ac];
	Bool m_active;
};

enum ObjectID { INVALID_OBJECT_ID = 0 };

class ExperienceTracker
{
public:
	void setExperienceSink(ObjectID sink);
};

class MemberAIInterface
{
public:
	virtual void slot0() = 0; virtual void slot1() = 0; virtual void slot2() = 0; virtual void slot3() = 0;
	virtual void slot4() = 0; virtual void slot5() = 0; virtual void slot6() = 0; virtual void slot7() = 0;
	virtual void slot8() = 0; virtual void slot9() = 0; virtual void slot10() = 0; virtual void slot11() = 0;
	virtual void slot12() = 0; virtual void slot13() = 0; virtual void slot14() = 0; virtual void slot15() = 0;
	virtual void slot16() = 0; virtual void slot17() = 0; virtual void slot18() = 0; virtual void slot19() = 0;
	virtual void slot20() = 0; virtual void slot21() = 0; virtual void slot22() = 0; virtual void slot23() = 0;
	virtual void slot24() = 0; virtual void slot25() = 0; virtual void slot26() = 0; virtual void slot27() = 0;
	virtual void slot28() = 0; virtual void slot29() = 0; virtual void slot30() = 0; virtual void slot31() = 0;
	virtual void slot32() = 0; virtual void slot33() = 0; virtual void slot34() = 0; virtual void slot35() = 0;
	virtual void slot36() = 0; virtual void slot37() = 0; virtual void slot38() = 0; virtual void slot39() = 0;
	virtual void slot40() = 0; virtual void slot41() = 0; virtual void slot42() = 0; virtual void slot43() = 0;
	virtual void slot44() = 0; virtual void slot45() = 0; virtual void slot46() = 0; virtual void slot47() = 0;
	virtual void slot48() = 0; virtual void slot49() = 0; virtual void slot50() = 0; virtual void slot51() = 0;
	virtual void slot52() = 0; virtual void slot53() = 0; virtual void slot54() = 0; virtual void slot55() = 0;
	virtual void slot56() = 0; virtual void slot57() = 0; virtual void slot58() = 0; virtual void slot59() = 0;
	virtual void slot60() = 0; virtual void slot61() = 0; virtual void slot62() = 0; virtual void slot63() = 0;
	virtual void slot64() = 0; virtual void slot65() = 0; virtual void slot66() = 0; virtual void slot67() = 0;
	virtual void slot68() = 0; virtual void slot69() = 0; virtual void slot70() = 0; virtual void slot71() = 0;
	virtual void slot72() = 0; virtual void slot73() = 0; virtual void slot74() = 0; virtual void slot75() = 0;
	virtual void slot76() = 0; virtual void slot77() = 0; virtual void slot78() = 0; virtual void slot79() = 0;
	virtual void slot80() = 0; virtual void slot81() = 0; virtual void slot82() = 0; virtual void slot83() = 0;
	virtual void slot84() = 0; virtual void slot85() = 0; virtual void slot86() = 0; virtual void slot87() = 0;
	virtual void slot88() = 0; virtual void slot89() = 0; virtual void slot90() = 0; virtual void slot91() = 0;
	virtual void slot92() = 0; virtual void slot93() = 0; virtual void slot94() = 0; virtual void slot95() = 0;
	virtual void slot96() = 0; virtual void slot97() = 0; virtual void slot98() = 0; virtual void slot99() = 0;
	virtual void slot100() = 0; virtual void slot101() = 0; virtual void slot102() = 0; virtual void slot103() = 0;
	virtual void slot104() = 0; virtual void slot105() = 0; virtual void slot106() = 0; virtual void slot107() = 0;
	virtual void slot108() = 0; virtual void slot109() = 0; virtual void slot110() = 0; virtual void slot111() = 0;
	virtual void slot112() = 0; virtual void slot113() = 0; virtual void slot114() = 0; virtual void slot115() = 0;
	virtual void slot116() = 0; virtual void slot117() = 0; virtual void slot118() = 0; virtual void slot119() = 0;
	virtual void slot120() = 0; virtual void slot121() = 0; virtual void slot122() = 0; virtual void slot123() = 0;
	virtual void slot124() = 0; virtual void slot125() = 0; virtual void slot126() = 0;
	virtual void reset(Int mode) = 0;
};

class Thing
{
public:
	virtual void slot0() = 0; virtual void slot1() = 0; virtual void slot2() = 0; virtual void slot3() = 0;
	virtual void slot4() = 0; virtual void slot5() = 0; virtual void slot6() = 0; virtual void slot7() = 0;
	virtual void slot8() = 0; virtual void slot9() = 0;
	void setPosition(const Coord3D *position);
	void setOrientation(Real angle);
};

class Object : public Thing
{
public:
	virtual Drawable *getDrawable() const;
	void setStatus(const ObjectStatusMaskType &status, Bool set);
	void setProducer(const Object *producer);
	Int getID() const { return m_id; }

	UnsignedByte m_pad04[0x38 - 0x04];
	Coord3D m_cachedPos;
	Real m_cachedAngle;
	UnsignedByte m_pad48[0x74 - 0x48];
	ObjectID m_id;
	UnsignedByte m_pad78[0x204 - 0x78];
	MemberAIInterface *m_ai;
	UnsignedByte m_pad208[0x210 - 0x208];
	ExperienceTracker *m_experienceTracker;
};

class Rva001BEC40DwordSlot
{
public:
	void set(Int value);
};

// 0x003E5010 has no recorded name; it is reached through its thunk.
extern void j_000392ca();

class Pathfinder
{
public:
	Int getLayer(const Coord3D *position);
};

class AI
{
public:
	UnsignedByte m_pad00[0x0c];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;

class TerrainLogic
{
public:
	virtual void slot0() = 0; virtual void slot1() = 0; virtual void slot2() = 0; virtual void slot3() = 0;
	virtual void slot4() = 0; virtual void slot5() = 0; virtual void slot6() = 0;
	virtual Real getLayerHeight(Real x, Real y, Int layer, Coord3D *normal, Bool clip) const = 0;
};
extern TerrainLogic *TheTerrainLogic;

class GlobalData
{
public:
	UnsignedByte m_pad00[0xa76];
	Bool m_flagA76;
};
extern GlobalData *TheWritableGlobalData;

struct BfmeMemberIndexNode;
struct BfmeMemberIndexIterator
{
	BfmeMemberIndexNode *m_node;
};

class BfmeMemberIndexMap
{
public:
	BfmeMemberIndexIterator find(const Int &id);

	BfmeMemberIndexNode *m_header;
	UnsignedByte m_pad04[8];
};

class HordeContainModuleData
{
public:
	char m_head00[0x2cc];
	Int m_moduleState;
};

// The horde's own interface at +0xE4 of the module.
class HordeContainView
{
public:
	virtual void slot0() = 0; virtual void slot1() = 0; virtual void slot2() = 0; virtual void slot3() = 0;
	virtual void slot4() = 0; virtual void slot5() = 0; virtual void slot6() = 0;
	virtual Coord3D getMemberPosition(Object *member, Real *angle) = 0;
	virtual void slot8() = 0; virtual void slot9() = 0; virtual void slot10() = 0; virtual void slot11() = 0;
	virtual void slot12() = 0; virtual void slot13() = 0; virtual void slot14() = 0; virtual void slot15() = 0;
	virtual void slot16() = 0; virtual void slot17() = 0; virtual void slot18() = 0; virtual void slot19() = 0;
	virtual void slot20() = 0; virtual void slot21() = 0; virtual void slot22() = 0; virtual void slot23() = 0;
	virtual void slot24() = 0; virtual void slot25() = 0; virtual void slot26() = 0; virtual void slot27() = 0;
	virtual void slot28() = 0; virtual void slot29() = 0; virtual void slot30() = 0; virtual void slot31() = 0;
	virtual void slot32() = 0; virtual void slot33() = 0; virtual void slot34() = 0; virtual void slot35() = 0;
	virtual void slot36() = 0; virtual void slot37() = 0; virtual void slot38() = 0; virtual void slot39() = 0;
	virtual void slot40() = 0; virtual void slot41() = 0; virtual void slot42() = 0; virtual void slot43() = 0;
	virtual void slot44() = 0; virtual void slot45() = 0; virtual void slot46() = 0; virtual void slot47() = 0;
	virtual void slot48() = 0; virtual void slot49() = 0; virtual void slot50() = 0; virtual void slot51() = 0;
	virtual void slot52() = 0; virtual void slot53() = 0; virtual void slot54() = 0; virtual void slot55() = 0;
	virtual void slot56() = 0; virtual void slot57() = 0; virtual void slot58() = 0; virtual void slot59() = 0;
	virtual void slot60() = 0; virtual void slot61() = 0; virtual void slot62() = 0; virtual void slot63() = 0;
	virtual void slot64() = 0; virtual void slot65() = 0; virtual void slot66() = 0; virtual void slot67() = 0;
	virtual void slot68() = 0; virtual void slot69() = 0; virtual void slot70() = 0; virtual void slot71() = 0;
	virtual void slot72() = 0; virtual void slot73() = 0; virtual void slot74() = 0; virtual void slot75() = 0;
	virtual void slot76() = 0; virtual void slot77() = 0; virtual void slot78() = 0; virtual void slot79() = 0;
	virtual void slot80() = 0; virtual void slot81() = 0; virtual void slot82() = 0; virtual void slot83() = 0;
	virtual Int slot84(Int value) = 0;
	virtual void slot85() = 0; virtual void slot86() = 0; virtual void slot87() = 0; virtual void slot88() = 0;
	virtual Int slot89(Object *owner) = 0;
};

// The module from its start; `this` of the function below is 0x20 bytes in.
class BfmeHordeContainOwner
{
public:
	virtual void slot0() = 0; virtual void slot1() = 0; virtual void slot2() = 0; virtual void slot3() = 0;
	virtual void slot4() = 0; virtual void slot5() = 0; virtual void slot6() = 0; virtual void slot7() = 0;
	virtual void slot8() = 0; virtual void slot9() = 0; virtual void slot10() = 0; virtual void slot11() = 0;
	virtual void slot12() = 0; virtual void slot13() = 0; virtual void slot14() = 0; virtual void slot15() = 0;
	virtual void slot16() = 0; virtual void slot17() = 0; virtual void slot18() = 0; virtual void slot19() = 0;
	virtual void slot20() = 0; virtual void slot21() = 0; virtual void slot22() = 0; virtual void slot23() = 0;
	virtual void slot24() = 0; virtual void slot25() = 0; virtual void slot26() = 0; virtual void slot27() = 0;
	virtual void slot28() = 0; virtual void slot29() = 0;
	virtual void slot30(Int value) = 0;
	virtual void slot31() = 0;
	void bfmeApplyMemberFormationState(Object *member);
};

class OpenContain
{
public:
	virtual void slot0() = 0; virtual void slot1() = 0; virtual void slot2() = 0; virtual void slot3() = 0;
	virtual void slot4() = 0; virtual void slot5() = 0; virtual void slot6() = 0; virtual void slot7() = 0;
	virtual void slot8() = 0; virtual void slot9() = 0; virtual void slot10() = 0; virtual void slot11() = 0;
	virtual void slot12() = 0; virtual void slot13() = 0; virtual void slot14() = 0; virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void onContaining(Object *object, Bool wasSelected);
};

class HordeContain : public OpenContain
{
public:
	virtual void onContaining(Object *object, Bool wasSelected);

private:
	BfmeHordeContainOwner *module() { return (BfmeHordeContainOwner *)((char *)this - 0x20); }
	HordeContainModuleData *getModuleData() { return *(HordeContainModuleData **)((char *)this - 0x1c); }
	Object *getObject() { return *(Object **)((char *)this - 0x18); }

	UnsignedByte m_pad04[0xc4 - 0x04];
	void *m_viewVtable;
	Bool m_flagC8;
	UnsignedByte m_padC9[0x100 - 0xc9];
	BfmeMemberIndexMap m_memberIndices;
	UnsignedByte m_pad10C[0x11c - 0x10c];
	Bool m_flag11C;
};

// ?onContaining@HordeContain@@UAEXPAVObject@@_N@Z
void HordeContain::onContaining(Object *object, Bool wasSelected)
{
	object->setStatus(ObjectStatusMaskType(ObjectStatusMaskType::kInit, 37), true);
	OpenContain::onContaining(object, wasSelected);
	object->setProducer(getObject());
	object->m_experienceTracker->setExperienceSink(getObject()->m_id);
	m_flagC8 = true;

	{
		BfmeMemberIndexIterator found = m_memberIndices.find(object->getID());
		if (found.m_node != m_memberIndices.m_header)
			return;
	}

	if (!m_flag11C)
		module()->slot30(1);
	module()->slot31();

	Real angle = 0.0f;
	HordeContainView *view = (HordeContainView *)&m_viewVtable;
	Coord3D position = view->getMemberPosition(object, &angle);

	Int layer = TheAI->m_pathfinder->getLayer(&getObject()->m_cachedPos);
	{
		union
		{
			void (*raw)();
			void (Pathfinder::*member)(Object *, Coord3D *, Object *, Int);
		} call;
		call.raw = j_000392ca;
		(TheAI->m_pathfinder->*call.member)(object, &position, getObject(), 0);
	}
	position.z = TheTerrainLogic->getLayerHeight(position.x, position.y, layer, 0, true);

	object->setPosition(&position);
	object->setPosition(&position);
	((Rva001BEC40DwordSlot *)object)->set(layer);
	object->setOrientation(getObject()->m_cachedAngle);
	module()->bfmeApplyMemberFormationState(object);

	HordeContainModuleData *data = getModuleData();
	if (data)
	{
		Int value = data->m_moduleState;
		if (value != -1)
		{
			MemberAIInterface *ai = object->m_ai;
			if (ai)
				ai->reset(value);
		}
	}

	Object *owner = getObject();
	if (owner)
	{
		Drawable *drawable = owner->getDrawable();
		if (drawable && drawable->isActive())
		{
			if (TheWritableGlobalData->m_flagA76)
			{
				((Rva00413FF0GuardedVCall *)drawable)->forward(view->slot84(0));
			}
			else
			{
				Drawable *member = object->getDrawable();
				if (member)
					((Rva004141A0GuardedVCall *)member)->forward(1, view->slot89(owner));
			}
		}
	}
}
