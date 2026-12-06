// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Include
// stlport
// ?onContaining@TransportContain@@UAEXPAVObject@@_N@Z
//
// BFME TransportContain::onContaining, retail 0x0022DD10 (865 bytes).
//
// Identity is established by the matched RiderChangeContain::onContaining
// caller at 0x0022B3E0 and the existing TransportContain callee pin.  The
// retail body is the ContainModuleInterface secondary view: module data is at
// this-0x1c and the owning Object is at this-0x18.  This TU keeps that BFME
// view local; the vendored Zero Hour TransportContain layout is not used.
//
// Codegen note: the grab weapon is passed as the plain module-data member
// (INI key GrabWeapon, FieldParse entry VA 0x010AD940, offset 0x200) and the
// position as getObject()->getPosition() inside the argument list, as the
// pinned BFME 2 donor TransportContainOnContaining.cpp (e2e99959) writes it.
// A copied template (inline accessor or local) or a position local leaves
// the scratch-register rotation one step off, which put the list allocator
// temporary at +0x25F in EAX instead of retail's EDX.

// (no _STLP_USE_NEWALLOC: retail list<Object*> COMDATs allocate through __node_alloc)
#define _STLP_NO_EXCEPTIONS 1
#include <list>
#include <bitset>
#include "Lib/Coord3D.h"

typedef int Int;
typedef unsigned int UnsignedInt;
typedef bool Bool;

class Object;
// Retail destroys the passenger list through ILT 0x0000E68D (0x000CEBD0,
// owned by OpenContain.cpp).
namespace _STL {
template<> _List_base<Object*,allocator<Object*> >::~_List_base();
}
class Player;

enum KindOfType
{
	KINDOF_BFME_66 = 0x66,
	KINDOF_BFME_6C = 0x6c
};

// Both callees are rowed under their own classes: the fire-at producer-shrouded
// delay is ?bfmeInit962@BfmeInit962@@QAEXH@Z (ILT 0x0003F288 -> 0x00410D30) and
// the condition clear is ?handle@Gen001C9A10@@QAEXH@Z (ILT 0x000348EC).
class BfmeInit962
{
public:
	void bfmeInit962(Int frames);
};

class Gen001C9A10
{
public:
	void handle(Int mode);
};

class Drawable
{
	friend class TransportContain;
public:
	void bfmeDelayA(Int frames);	// ILT 0x0003F288 -> 0x00410D30
	void bfmeDelayB(Int frames);	// ILT 0x00046A1F -> 0x00410D80
private:
	void applyPendingModelConditionFlags(Bool pending);	// ILT 0x0002D439 -> 0x0041AA90
};

template<int N> class BitFlags {public: _STL::bitset<N> bits;};
// One KINDOFMASK_NONE, defined by Common/System/KindOf.cpp (six dwords).
extern const BitFlags<192> KINDOFMASK_NONE;
class Thing
{
public:
	Bool isKindOf(KindOfType kind) const;

	template <int NUMBITS>
	class KindOfMask
	{
	public:
		_STL::bitset<NUMBITS> m_bits;
 Bool any() const { return m_bits.any(); }
	};

	typedef KindOfMask<192> KindOfMaskType;
	Bool isKindOfMulti(const BitFlags<116>&,const BitFlags<116>&) const;
};

enum ObjectStatusTypes { STATUS_003B=0x3b };
enum DisabledType { DISABLED_HELD=3 };
enum Relationship { RELATIONSHIP_ENEMY=2 };
class Object
{
public:
	// Object::getDrawable is vtable slot 10 (+0x28) in the BFME Object view.
	virtual void objectSlot00() = 0;
	virtual void objectSlot01() = 0;
	virtual void objectSlot02() = 0;
	virtual void objectSlot03() = 0;
	virtual void objectSlot04() = 0;
	virtual void objectSlot05() = 0;
	virtual void objectSlot06() = 0;
	virtual void objectSlot07() = 0;
	virtual void objectSlot08() = 0;
	virtual void objectSlot09() = 0;
	virtual Drawable *getDrawable() const;

 struct ModelFlags { _STL::bitset<320> bits; unsigned test(unsigned bit)const{return ((const unsigned*)&bits)[bit>>5]&(1u<<(bit&31));} void set(unsigned bit){bits.set(bit);} };
 char pad004[0x10c];
 ModelFlags m_modelConditionFlags;
 const ModelFlags& getFlags() const { return m_modelConditionFlags; }
 __forceinline void setModelCondition(unsigned bit) { if(!getFlags().test(bit)) { m_modelConditionFlags.set(bit); notifyModelConditionChanged(); } }

	void setDisabled(DisabledType);
	void notifyModelConditionChanged();
	Int getTransportSlotCount() const;
	void *unidentified_001BFE20() const;
	void setStatusBit(Int mode, bool value);
 void clearStatus(ObjectStatusTypes);
	void clearCondition(Int mode);	// ILT 0x000348EC -> 0x001C9A10
	Relationship getRelationship(const Object *other) const;
	const Coord3D *getPosition() const { return (const Coord3D*)((const char*)this+0x38); }
};

// Object::unidentified_001BFE20 is the existing address-derived accessor at
// ILT 0x0000D3B9.  Its retail return is an opaque provider used only through
// the virtual slot at +0xf0 below, so keep the return opaque in this TU.
typedef void *(*BfmeOpaqueAccessor)(void);

class BfmeListProvider
{
public:
	virtual void providerSlot00() = 0;
	virtual void providerSlot01() = 0;
	virtual void providerSlot02() = 0;
	virtual void providerSlot03() = 0;
	virtual void providerSlot04() = 0;
	virtual void providerSlot05() = 0;
	virtual void providerSlot06() = 0;
	virtual void providerSlot07() = 0;
	virtual void providerSlot08() = 0;
	virtual void providerSlot09() = 0;
	virtual void providerSlot10() = 0;
	virtual void providerSlot11() = 0;
	virtual void providerSlot12() = 0;
	virtual void providerSlot13() = 0;
	virtual void providerSlot14() = 0;
	virtual void providerSlot15() = 0;
	virtual void providerSlot16() = 0;
	virtual void providerSlot17() = 0;
	virtual void providerSlot18() = 0;
	virtual void providerSlot19() = 0;
	virtual void providerSlot20() = 0;
	virtual void providerSlot21() = 0;
	virtual void providerSlot22() = 0;
	virtual void providerSlot23() = 0;
	virtual void providerSlot24() = 0;
	virtual void providerSlot25() = 0;
	virtual void providerSlot26() = 0;
	virtual void providerSlot27() = 0;
	virtual void providerSlot28() = 0;
	virtual void providerSlot29() = 0;
	virtual void providerSlot30() = 0;
	virtual void providerSlot31() = 0;
	virtual void providerSlot32() = 0;
	virtual void providerSlot33() = 0;
	virtual void providerSlot34() = 0;
	virtual void providerSlot35() = 0;
	virtual void providerSlot36() = 0;
	virtual void providerSlot37() = 0;
	virtual void providerSlot38() = 0;
	virtual void providerSlot39() = 0;
	virtual void providerSlot40() = 0;
	virtual void providerSlot41() = 0;
	virtual void providerSlot42() = 0;
	virtual void providerSlot43() = 0;
	virtual void providerSlot44() = 0;
	virtual void providerSlot45() = 0;
	virtual void providerSlot46() = 0;
	virtual void providerSlot47() = 0;
	virtual void providerSlot48() = 0;
	virtual void providerSlot49() = 0;
	virtual void providerSlot50() = 0;
	virtual void providerSlot51() = 0;
	virtual void providerSlot52() = 0;
	virtual void providerSlot53() = 0;
	virtual void providerSlot54() = 0;
	virtual void providerSlot55() = 0;
	virtual void providerSlot56() = 0;
	virtual void providerSlot57() = 0;
	virtual void providerSlot58() = 0;
	virtual void providerSlot59() = 0;
	virtual void fill(_STL::list<Object *> *objects) = 0; // vtable +0xf0
};

class Rva2225E0Filter
{
public:
	// The retail 72-byte owner is in Rva003A04A0FilterAccepts.cpp (ILT 0x0001DA34).
	Bool accepts(Object *object, Player *player);
};

class WeaponTemplate;
class TransportContainModuleData
{
public:
	char m_unmodelled000[0x200];
	const WeaponTemplate *m_grabWeapon;	// +0x200 INI GrabWeapon
	Thing::KindOfMaskType *kindOfMask180() const
	{
		return reinterpret_cast<Thing::KindOfMaskType *>(
			const_cast<char *>(reinterpret_cast<const char *>(this)) + 0x180);
	}

	Thing::KindOfMaskType *kindOfMask198() const
	{
		return reinterpret_cast<Thing::KindOfMaskType *>(
			const_cast<char *>(reinterpret_cast<const char *>(this)) + 0x198);
	}

	void *createList() const
	{
		return *reinterpret_cast<void *const *>(
			reinterpret_cast<const char *>(this) + 0x200);
	}

	Bool keepStatus() const
	{
		return *reinterpret_cast<const Bool *>(
			reinterpret_cast<const char *>(this) + 0x204);
	}

	Rva2225E0Filter *filter() const
	{
		return reinterpret_cast<Rva2225E0Filter *>(
			const_cast<char *>(reinterpret_cast<const char *>(this)) + 0x20c);
	}

	Bool applyPassengerDelay() const
	{
		return *reinterpret_cast<const Bool *>(
			reinterpret_cast<const char *>(this) + 0x210);
	}

	float passengerDelay() const
	{
		return *reinterpret_cast<const float *>(
			reinterpret_cast<const char *>(this) + 0x214);
	}

	Bool scalePassengerDelay() const
	{
		return *reinterpret_cast<const Bool *>(
			reinterpret_cast<const char *>(this) + 0x21c);
	}
};

class WeaponTemplate;
class WeaponStore
{
public:
	void createAndFireTempWeapon(const WeaponTemplate*, const Object*, const Coord3D*);
};

extern WeaponStore *TheWeaponStore;

class OpenContain
{
public:
	virtual void onContaining(Object *rider, Bool wasSelected);
};

class TransportContain
{
public:
	// The BFME ContainModuleInterface view has these established slots.  The
	// body calls +0x58, +0xa0, +0xd8 and +0x100 directly through this view.
	virtual void containSlot00() = 0;
	virtual void containSlot01() = 0;
	virtual void containSlot02() = 0;
	virtual void containSlot03() = 0;
	virtual void containSlot04() = 0;
	virtual void containSlot05() = 0;
	virtual void containSlot06() = 0;
	virtual void containSlot07() = 0;
	virtual void containSlot08() = 0;
	virtual void containSlot09() = 0;
	virtual void containSlot10() = 0;
	virtual void containSlot11() = 0;
	virtual void containSlot12() = 0;
	virtual void containSlot13() = 0;
	virtual void containSlot14() = 0;
	virtual void containSlot15() = 0;
	virtual void containSlot16() = 0;
	virtual void containSlot17() = 0;
	virtual void containSlot18() = 0;
	virtual void containSlot19() = 0;
	virtual void containSlot20() = 0;
	virtual void containSlot21() = 0;
	virtual void containSlot22(Object *rider, Bool value) = 0; // +0x58
	virtual void containSlot23() = 0;
	virtual void containSlot24() = 0;
	virtual void containSlot25() = 0;
	virtual void containSlot26() = 0;
	virtual void containSlot27() = 0;
	virtual void containSlot28() = 0;
	virtual void containSlot29() = 0;
	virtual void containSlot30() = 0;
	virtual void containSlot31() = 0;
	virtual void containSlot32() = 0;
	virtual void containSlot33() = 0;
	virtual void containSlot34() = 0;
	virtual void containSlot35() = 0;
	virtual void containSlot36() = 0;
	virtual void containSlot37() = 0;
	virtual void containSlot38() = 0;
	virtual void containSlot39() = 0;
	virtual Bool containSlot40() const = 0; // +0xa0
	virtual void containSlot41() = 0;
	virtual void containSlot42() = 0;
	virtual void containSlot43() = 0;
	virtual void containSlot44() = 0;
	virtual void containSlot45() = 0;
	virtual void containSlot46() = 0;
	virtual void containSlot47() = 0;
	virtual void containSlot48() = 0;
	virtual void containSlot49() = 0;
	virtual void containSlot50() = 0;
	virtual void containSlot51() = 0;
	virtual void containSlot52() = 0;
	virtual void containSlot53() = 0;
	virtual void containSlot54(Object *rider) = 0; // +0xd8
	virtual void containSlot55() = 0;
	virtual void containSlot56() = 0;
	virtual void containSlot57() = 0;
	virtual void containSlot58() = 0;
	virtual void containSlot59() = 0;
	virtual void containSlot60() = 0;
	virtual void containSlot61() = 0;
	virtual void containSlot62() = 0;
	virtual void containSlot63() = 0;
	virtual Int getContainCount(Int argument) const = 0; // +0x100
	virtual void onContaining(Object *rider, Bool wasSelected);

private:
 unsigned char pad004[0xb4];
 unsigned m_extraSlotsInUse;
	TransportContainModuleData *getModuleData() const
	{
		return *reinterpret_cast<TransportContainModuleData *const *>(
			reinterpret_cast<const char *>(this) - 0x1c);
	}

	Object *getObject() const
	{
		return *reinterpret_cast<Object *const *>(
			reinterpret_cast<const char *>(this) - 0x18);
	}

	Bool payloadCreated() const
	{
		return *reinterpret_cast<const Bool *>(
			reinterpret_cast<const char *>(this) + 0xc0);
	}

	UnsignedInt &extraSlotsInUse() const
	{
		return *reinterpret_cast<UnsignedInt *>(
			const_cast<char *>(reinterpret_cast<const char *>(this)) + 0xb8);
	}
};

// ?onContaining@TransportContain@@UAEXPAVObject@@_N@Z
void TransportContain::onContaining(Object *rider, Bool wasSelected)
{
	reinterpret_cast<OpenContain *>(this)->OpenContain::onContaining(
		rider, wasSelected);
	TransportContainModuleData *data = getModuleData();
	Object *owner = getObject();
	rider->setDisabled(DISABLED_HELD);

	if (payloadCreated())
	{
		UnsignedInt &riderConditions = *reinterpret_cast<UnsignedInt *>(
			reinterpret_cast<char *>(rider) + 0x118);
		if ((riderConditions & 0x01000000) != 0)
		{
			riderConditions &= ~0x01000000u;
			rider->notifyModelConditionChanged();
		}
	}

	m_extraSlotsInUse += rider->getTransportSlotCount() - 1;
	if (getContainCount(0) == 1)
	{
		Object *conditionOwner = getObject();
		UnsignedInt &ownerConditions = *reinterpret_cast<UnsignedInt *>(
			reinterpret_cast<char *>(conditionOwner) + 0x118);
		if ((ownerConditions & 0x00400000) == 0)
		{
			ownerConditions |= 0x00400000;
			conditionOwner->notifyModelConditionChanged();
		}
	}

	Drawable *riderDrawable = rider->getDrawable();
	if (riderDrawable != 0)
	{
if(!containSlot40()) { unsigned flags=((unsigned*)&rider->m_modelConditionFlags)[2]; if(!(flags&0x800000)) { rider->m_modelConditionFlags.set(87); rider->notifyModelConditionChanged(); } } else if(reinterpret_cast<Thing*>(rider)->isKindOf(KINDOF_BFME_66)) { unsigned flags=((unsigned*)&rider->m_modelConditionFlags)[2]; if(!(flags&0x800000)) { rider->m_modelConditionFlags.set(87); rider->notifyModelConditionChanged(); } } else { unsigned flags=((unsigned*)&rider->m_modelConditionFlags)[2]; if(!(flags&0x2000000)) { rider->m_modelConditionFlags.set(89); rider->notifyModelConditionChanged(); } }

		riderDrawable->applyPendingModelConditionFlags(false);
	}

	if(data->kindOfMask180()->any() && reinterpret_cast<Thing*>(rider)->isKindOfMulti((const BitFlags<116>&)*data->kindOfMask180(),(const BitFlags<116>&)KINDOFMASK_NONE)) ((Gen001C9A10 *)owner)->handle(4);
	else if(data->kindOfMask198()->any() && reinterpret_cast<Thing*>(rider)->isKindOfMulti((const BitFlags<116>&)*data->kindOfMask198(),(const BitFlags<116>&)KINDOFMASK_NONE)) ((Gen001C9A10 *)owner)->handle(5);

	containSlot54(rider);
	containSlot22(rider, false);

	if (data->createList() != 0)
	{
		if (getObject()->getRelationship(rider) != 2)
		{
			if (!data->keepStatus())
				rider->setStatusBit(0x3b, true);

			TheWeaponStore->createAndFireTempWeapon(data->m_grabWeapon, getObject(), getObject()->getPosition());
			if (!data->keepStatus())
				rider->clearStatus((ObjectStatusTypes)0x3b);
		}
	}

	if (!data->applyPassengerDelay() || riderDrawable == 0)
		return;

	if (data->passengerDelay() == 0.0f) return;
	if (!data->filter()->accepts(rider,0)) return;
	if (reinterpret_cast<Thing*>(rider)->isKindOf(KINDOF_BFME_6C) && rider->unidentified_001BFE20()) {
		_STL::list<Object*> objects;
		((BfmeListProvider*)rider->unidentified_001BFE20())->fill(&objects);
		for(_STL::list<Object*>::iterator it=objects.begin();it!=objects.end();++it) {
			Object* object=*it;
			if(object) {
				Drawable* drawable=object->getDrawable();
				if(drawable) {
					if(data->scalePassengerDelay()) ((BfmeInit962 *)drawable)->bfmeInit962((Int)(data->passengerDelay()*0.03f));
					else drawable->bfmeDelayB((Int)(data->passengerDelay()*0.03f));
				}
			}
		}
	} else {
		if(data->scalePassengerDelay()) ((BfmeInit962 *)riderDrawable)->bfmeInit962((Int)(data->passengerDelay()*0.03f));
		else riderDrawable->bfmeDelayB((Int)(data->passengerDelay()*0.03f));
	}
}
