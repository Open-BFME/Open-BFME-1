// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// ?drawHealthBar@Drawable@@AAEXXZ  retail 0x0041CA50 511 bytes
//
// Drawable::drawHealthBar is the no-argument BFME icon-stage body at retail
// 0x0041CA50 (511 bytes).  Its ILT is named by drawIconUI's case-0 caller.
// The small views below describe only the retail offsets and virtual slots
// used by this body; they are deliberately TU-local so they do not claim a
// broader reconstructed class layout.

#include "../../Include/Common/ScalarTypes.h"



enum KindOfType
{
	KINDOF_DRAW_HEALTHBAR_SENTINEL = 0
};

class Drawable;


struct BfmeBody
{
	virtual void f00();
	virtual void f04();
	virtual void f08();
	virtual void f0c();
	virtual Real getHealth();
	virtual void f14();
	virtual Real getMaxHealth();
};

// Both body queries go through this explicit view of the body vtable rather
// than through BfmeBody's virtual declarations.  Retail loads the vtable into
// a scratch register as its own instruction and then emits the two region
// zero stores BETWEEN that load and the call; a C++ virtual call keeps the
// load welded to the call, so the stores land on the wrong side of it.
// Slot 0x14 is not used by this body and is left address-derived.
// Retail holds the table for the getHealth call in EDX; passing it as the
// second __fastcall register argument reproduces that (docs/shape_levers.md,
// "Vtable register-temp call shape"). The slot itself takes no argument.
struct BfmeBodyVtable
{
	void *slots00_0c[4];
	Real (__fastcall *getHealth)(BfmeBody *body, BfmeBodyVtable *table);
	void *slot14;
	Real (__fastcall *getMaxHealth)(BfmeBody *body);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
// Only the kind-of query is used here; the object passes its own address as
// the Thing receiver, as in DrawableBFME.cpp.
#define THING_TU_MEMBERS \
public: Bool isKindOf(KindOfType kind) const;
#include "../Common/Thing/thing.h"
#undef THING_TU_MEMBERS

// This is the vtable slot at +0x28 used by the raw 0x0041CA50 body.  The
// object fields are the retail +0x200 body and +0x214 contained-by links.
class Object
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual Drawable *getDrawable() const;

	unsigned char m_pad04[0x1fc];
	BfmeBody *m_body;
	unsigned char m_pad204[0x10];
	Object *m_containedBy;
};

static inline Bool objectIsKindOf(const Object *object, KindOfType kind)
{
	return ((const Thing *)object)->isKindOf(kind);
}

class InGameUI
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2c();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3c();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4c();
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5c();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual void slot6c();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7c();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8c();
	virtual void slot90();
	virtual void slot94();
	virtual void slot98();
	virtual void slot9c();
	virtual void slota0();
	virtual void slota4();
	virtual void slota8();
	virtual void slotac();
	virtual void slotb0();
	virtual void slotb4();
	virtual void slotb8();
	virtual void slotbc();
	virtual void slotc0();
	virtual void slotc4();
	virtual void slotc8();
	virtual void slotcc();
	virtual void slotd0();
	virtual void slotd4();
	virtual void slotd8();
	virtual void slotdc();
	virtual void slote0();
	virtual void slote4();
	virtual void slote8();
	virtual void slotec();
	virtual void slotf0();
	virtual void slotf4();
	virtual void slotf8();
	virtual void slotfc();
	virtual void slot100();
	virtual void slot104();
	virtual void slot108();
	virtual void slot10c();
	virtual void slot110();
	virtual void slot114();
	virtual void slot118();
	virtual void slot11c();
	virtual void slot120();
	virtual void slot124();
	virtual void slot128();
	virtual void slot12c();
	virtual void slot130();
	virtual void slot134();
	virtual void slot138();
	virtual void slot13c();
	virtual void slot140();
	virtual void slot144();
	virtual void slot148();
	virtual UnsignedInt getMousedOverDrawableID() const;
};

struct BfmeGlobalData
{
	unsigned char m_pad00[0xa8d];
	unsigned char m_showObjectHealth;
	unsigned char m_showObjectHealthSecondary; // unnamed second retail flag
};

class GlobalData;						///< retail pointee at 0x012ED5C8
extern GlobalData *TheWritableGlobalData;	///< retail [0x012ED5C8]
extern InGameUI *TheInGameUI;
extern const Real g_rva01075350;

class ModuleInterface
{
public:
	virtual Bool gate();
};

class Module
{
private:
	unsigned char m_pad00[0x24];

public:
	ModuleInterface m_interface;
};

// Retail calls the matched real helper reached through ILT 0x00003A49.  The
// ILT thunk is a plain (void)-shaped symbol, so the call is issued through a
// typed free-function pointer rather than through an invented extern; this
// keeps the call target literal and drops the linker alias entirely.
extern "C" void __identifier("?rva002B21E0FindWallUpgradeUpdate@@YAPAVModule@@PBVObject@@@Z")() throw(...);

typedef Module *(__cdecl *FindWallUpgradeUpdatePF)(const Object *object);

struct HealthBarRegionWords
{
	int first;
	int second;
};

class Drawable
{
public:
	virtual void slot00();

private:
	unsigned char m_pad04[0xf8];
	Object *m_object;
	UnsignedInt m_id;
	unsigned char m_pad104[0x2a8];
	volatile char m_selected;

	void drawHealthBar();

	// Retail pushes a pointer to the first local region word and then the
	// float ratio. The matched target (DrawableBFME.cpp, 0x0041AA00) is
	// declared int,int there and only forwards both words, so the call goes
	// through that declaration with the pointer/float argument spelling.
public:
	void bfmeRegionDispatch(int first, int second);
};

typedef void (Drawable::*BfmeRegionDispatchPF)(void *regionWord, Real ratio);

void Drawable::drawHealthBar()
{
	BfmeGlobalData *global = (BfmeGlobalData *)TheWritableGlobalData;
	if (!global->m_showObjectHealth)
		return;

	char selectedState = m_selected;
	Bool selected = selectedState != 0;
	if (!selected)
	{
		Object *object = m_object;
		if (object != 0)
		{
			Object *containedBy = object->m_containedBy;
			if (containedBy != 0 && objectIsKindOf(containedBy, (KindOfType)0x6c))
			{
				Drawable *containedDrawable = containedBy->getDrawable();
				if (containedDrawable != 0 && containedDrawable->m_selected)
					selected = true;
			}
		}
		if (!selected)
		{
			InGameUI *ui = TheInGameUI;
			if (ui == 0)
				return;
			UnsignedInt drawableID = m_id;
			if (ui->getMousedOverDrawableID() != drawableID)
				return;
		}
	}

	Object *object = m_object;
	if (object == 0)
		return;
	if (!(objectIsKindOf(object, (KindOfType)0x59) ||
		objectIsKindOf(object, (KindOfType)0x0b) ||
		objectIsKindOf(object, (KindOfType)0x0a) ||
		objectIsKindOf(object, (KindOfType)0x36) ||
		objectIsKindOf(object, (KindOfType)0x07) ||
		objectIsKindOf(object, (KindOfType)0xa8)))
	{
		global = (BfmeGlobalData *)TheWritableGlobalData;
		if (!global->m_showObjectHealthSecondary)
			return;
		if (!objectIsKindOf(object, (KindOfType)8) &&
			!objectIsKindOf(object, (KindOfType)9))
			return;
	}

	if (objectIsKindOf(object, (KindOfType)0x95))
	{
		Module *module = ((FindWallUpgradeUpdatePF)(void *)__identifier("?rva002B21E0FindWallUpgradeUpdate@@YAPAVModule@@PBVObject@@@Z"))(object);
		if (module != 0 && !module->m_interface.gate())
			return;
	}
	if (objectIsKindOf(object, (KindOfType)0x3c) ||
		objectIsKindOf(object, (KindOfType)0x35) ||
		objectIsKindOf(object, (KindOfType)0x87) ||
		objectIsKindOf(object, (KindOfType)0x67) ||
		objectIsKindOf(object, (KindOfType)0x6c))
		return;

	HealthBarRegionWords region;
	BfmeBody *body = object->m_body;
	BfmeBodyVtable &maxVtable = **(BfmeBodyVtable **)body;
	Real maxHealth = maxVtable.getMaxHealth(body);
	if (maxHealth == g_rva01075350)
		return;

	BfmeBodyVtable &bodyVtable = **(BfmeBodyVtable **)body;
	region.first = 0;
	region.second = 0;
	Real health = bodyVtable.getHealth(body, &bodyVtable);
	if (health == g_rva01075350)
		return;

	int *regionPtr = &region.first;
	(this->*(BfmeRegionDispatchPF)&Drawable::bfmeRegionDispatch)(regionPtr,
		health / maxHealth);
}
