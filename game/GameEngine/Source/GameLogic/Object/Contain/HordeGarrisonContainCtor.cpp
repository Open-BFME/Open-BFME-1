// cl: /DNDEBUG /MD /EHsc
//
// Exact constructor 0x00248F90, the sibling of the complete destructor
// 0x00249820 in HordeGarrisonContainDeletingDestructor.cpp. It installs the
// dedicated primary vtable 0x010AFDC0 pinned as ??_7HordeGarrisonContain@@6B@,
// which is the identity evidence for the class name carried over from the
// Open-BFME5 *Thunk.cpp lift.
//
// The retail body is OpenContain's nine polymorphic subobjects (vptrs at +0x00,
// +0x0c, +0x10, +0x20 .. +0x34) followed by the GarrisonContain members the
// base constructor at 0x0021D820 lays down (through +0x9b7). The +0x08 slot is
// the Thing pointer the base keeps, and the +0x118 word of that Thing is the
// model-condition word: the derived constructor sets bit 0x200 in it and, when
// the bit was clear, reapplies the model through
// Object::notifyModelConditionChanged, reached via ILT 0x0002191D.


class ModuleData;

#include "../../../../Include/Common/ScalarTypes.h"

// upstream layout: .../GameEngine/Include/GameLogic/Object.h
//
// Only the member the body calls is declared: the notification is a direct
// call on the object this constructor was handed (the garrison's m_thing), and
// its address never depends on a layout, so no Object storage is spelled here.
class Object
{
public:
	void notifyModelConditionChanged(void);
};

// The model-condition record: the 40-byte word array starts at Object +0x110, so
// the word this body reads at +0x118 is word 2. The accessors return the masked
// WORD rather than a bool, which is what keeps VC7.1 materialising the mask in a
// register (mov eax,mask; test eax,edx; or edx,eax) instead of collapsing the
// TEST to a short immediate against the member.
class Rva00248F90ConditionBits
{
public:
	UnsignedInt test(int bit) const
	{
		return m_words[bit >> 5] & (1U << (bit & 0x1f));
	}

	void set(int bit)
	{
		m_words[bit >> 5] |= 1U << (bit & 0x1f);
	}

private:
	UnsignedInt m_words[8];
};

// upstream layout: .../GameEngine/Include/GameLogic/Object/BaseType.h
//
// The base this TU used to declare for the notification call is gone: the
// notification belongs to the object the constructor is handed, which is an
// Object, and Object is not spelled with a layout here so it cannot be a base.
class Thing
{
public:
	unsigned char m_beforeConditionWords[ 0x110 ];
	Rva00248F90ConditionBits m_conditionBits;
};

// A free forceinline conditional-update helper, not a member call: see
// Rva0025EF90ChargeApplication.cpp, where spelling the same update as a member
// lost the native mask materialisation.
static __forceinline void rva00248f90SetCondition(Thing *object, int bit)
{
	if (object->m_conditionBits.test(bit) == 0)
	{
		object->m_conditionBits.set(bit);
		reinterpret_cast<Object *>(object)->notifyModelConditionChanged();
	}
}

// The nine subobjects retail's constructor installs a vptr for, in its store
// order, each named after the vtable the store proves it owns: retail writes
// +0x00 0x010AFDC0, +0x0c 0x010AFCF8, +0x10 0x010AFCE8, +0x20 0x010AFB40,
// +0x24 0x010AFB24, +0x28 0x010AFB20, +0x2c 0x010AFB10, +0x30 0x010AFAD4 and
// +0x34 0x010AFAC4 (dis_retail 0x00248F90). No ledger identity owns those
// tables -- GarrisonContainCtor.cpp's siblings are recorded under the plain
// `??_7GarrisonContain@@6B<base>@@@` spelling, Horde's are not, and no name the
// record lacks can be added (`dir32_record_guard` re-runs
// unrecorded_dir32_problem on every added line). The subobject name is
// therefore address-derived, and the retired spellings were
//   ??_7HordeGarrisonContain@@6BOpenContainPrimaryBase@@@          (0x010AFDC0)
//   ??_7HordeGarrisonContain@@6B?$OpenContainSecondaryBase@$00@@@  (0x010AFCF8)
//   ??_7HordeGarrisonContain@@6BOpenContainWideSecondaryBase@@@    (0x010AFCE8)
//   ??_7HordeGarrisonContain@@6B?$OpenContainSecondaryBase@$01@@@  (0x010AFB40)
//   ??_7HordeGarrisonContain@@6B?$OpenContainSecondaryBase@$02@@@  (0x010AFB24)
//   ??_7HordeGarrisonContain@@6B?$OpenContainSecondaryBase@$03@@@  (0x010AFB20)
//   ??_7HordeGarrisonContain@@6B?$OpenContainSecondaryBase@$04@@@  (0x010AFB10)
//   ??_7HordeGarrisonContain@@6B?$OpenContainSecondaryBase@$05@@@  (0x010AFAD4)
//   ??_7HordeGarrisonContain@@6B?$OpenContainSecondaryBase@$06@@@  (0x010AFAC4)
// whose identity is unproven beyond "a four-byte secondary base table of
// HordeGarrisonContain at that address".
class OpenContainPrimaryBaseRva010AFDC0
{
public:
	virtual ~OpenContainPrimaryBaseRva010AFDC0() {}

	UnsignedInt m_unmodelled04;
	Thing *m_thing;
};

class OpenContainSecondaryBaseRva010AFCF8
{
public:
	virtual ~OpenContainSecondaryBaseRva010AFCF8() {}
};

class OpenContainWideSecondaryBaseRva010AFCE8
{
public:
	virtual ~OpenContainWideSecondaryBaseRva010AFCE8() {}

private:
	unsigned char m_pad[12];
};

class OpenContainSecondaryBaseRva010AFB40
{
public:
	virtual ~OpenContainSecondaryBaseRva010AFB40() {}
};

class OpenContainSecondaryBaseRva010AFB24
{
public:
	virtual ~OpenContainSecondaryBaseRva010AFB24() {}
};

class OpenContainSecondaryBaseRva010AFB20
{
public:
	virtual ~OpenContainSecondaryBaseRva010AFB20() {}
};

class OpenContainSecondaryBaseRva010AFB10
{
public:
	virtual ~OpenContainSecondaryBaseRva010AFB10() {}
};

class OpenContainSecondaryBaseRva010AFAD4
{
public:
	virtual ~OpenContainSecondaryBaseRva010AFAD4() {}
};

class OpenContainSecondaryBaseRva010AFAC4
{
public:
	virtual ~OpenContainSecondaryBaseRva010AFAC4() {}
};

class __declspec(novtable) OpenContain
	: public OpenContainPrimaryBaseRva010AFDC0,
	  public OpenContainSecondaryBaseRva010AFCF8,
	  public OpenContainWideSecondaryBaseRva010AFCE8,
	  public OpenContainSecondaryBaseRva010AFB40,
	  public OpenContainSecondaryBaseRva010AFB24,
	  public OpenContainSecondaryBaseRva010AFB20,
	  public OpenContainSecondaryBaseRva010AFB10,
	  public OpenContainSecondaryBaseRva010AFAD4,
	  public OpenContainSecondaryBaseRva010AFAC4
{
public:
	OpenContain(Thing *, const ModuleData *);
	virtual ~OpenContain();

protected:
	unsigned char m_pad38[0x9c];
	unsigned int m_unmodelled_d4;
};

// upstream layout: .../GameEngine/Include/GameLogic/Module/GarrisonContain.h
class GarrisonContain : public OpenContain
{
public:
	GarrisonContain(Thing *, const ModuleData *);
	virtual ~GarrisonContain();

private:
	unsigned char m_garrisonMembers[ 0x9b8 - 0xd8 ];
};

class HordeGarrisonContain : public GarrisonContain
{
public:
	HordeGarrisonContain(Thing *, const ModuleData *);
	virtual ~HordeGarrisonContain();

private:
	int m_unmodelled_9b8;
};

// ??0HordeGarrisonContain@@QAE@PAVThing@@PBVModuleData@@@Z
HordeGarrisonContain::HordeGarrisonContain(Thing *thing, const ModuleData *moduleData)
	: GarrisonContain(thing, moduleData)
{
	m_unmodelled_9b8 = 0;

	Thing *owner = m_thing;

	// Index 73: word 2 (the +0x118 the body reads) with bit 9 set (0x200).
	if (owner != 0)
		rva00248f90SetCondition(owner, 73);
}
