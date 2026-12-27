// cl: /DNDEBUG /MD /EHsc
// WeaponSet::DoXfer, retail 0x001EB5C0: slot 3 of the table at VA 0x010A1678;
// identity_evidence/010a1678-four-snapshot-tables.md.

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "../../Common/System/snapshot.h"

#define NULL 0

class ThingTemplate;
class ThingFactory;
class Weapon;
class WeaponTemplate;
class WeaponTemplateSet;
class WeaponStore;
enum WeaponSlotType { WEAPON_SLOT_0 };

extern ThingFactory *TheThingFactory;
extern WeaponStore *TheWeaponStore;

// Only cast and returned by reference here; the slots are in BfmeWeaponSetXferView.
class Xfer
{
public:
	virtual ~Xfer();
};

class WeaponSet : public Snapshot
{
public:
	WeaponSet();
	virtual ~WeaponSet();

protected:
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer(Xfer &xfer);
};

// ------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
// ------------------------------------------------------------------------------------------------
struct BfmeWeaponVersion
{
	unsigned char data[2];
};

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};

// The ledger owns the ThrowInfo at VA 0x011DFE5C as g_guardTargetTypeThrowInfo, so the
// throws build the exception in place instead of using MSVC's own __TI1 record.
extern int g_guardTargetTypeThrowInfo;
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
struct XferExceptionStorage
{
	int words[2];
};

class BfmeWeaponSetXferView
{
public:
	virtual void slot00();
	virtual bool IsLoading();
	virtual bool IsStoring();
	virtual bool IsCRC();
	virtual bool IsLightCRC();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual BfmeWeaponSetXferView &xferUser(void *, unsigned int);
	virtual BfmeWeaponSetXferView &xferVersion(BfmeWeaponVersion &);
	virtual void slot11();
	virtual void xferSnapshot(void *);
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual BfmeWeaponSetXferView &xferAsciiString(AsciiString &);
	virtual void slot27();
	virtual void slot28();
	virtual BfmeWeaponSetXferView &xferUnsignedInt(unsigned int &);
	virtual BfmeWeaponSetXferView &xferInt(int &);
	virtual BfmeWeaponSetXferView &xferUnsignedShort(unsigned short &);
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual BfmeWeaponSetXferView &xferBool(bool &);
};

class BfmeWeaponSetFlags
{
public:
	BfmeWeaponSetFlags() : bits(0) {}
	void xfer(BfmeWeaponSetXferView *xfer);
	unsigned int bits;
};

// These retail callees are reached through 5-byte ILT thunks; reference those
// thunks by name instead of aliasing a stand-in member name onto them.
extern "C" void __identifier("?xfer@BfmeWeaponSetFlags@@QAEXPAVBfmeWeaponSetXferView@@@Z")();
extern "C" void __identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")();
extern "C" void __identifier("?findWeaponTemplateSet@ThingTemplate@@QBEPBVWeaponTemplateSet@@ABV?$BitFlags@$0BB@@@@Z")();

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

class BfmeThingLP
{
};

extern "C" void __identifier("?allocateNewWeapon@WeaponStore@@QBEPAVWeapon@@PBVWeaponTemplate@@W4WeaponSlotType@@@Z")() throw(...);
class BfmeWeaponStore
{
public:
	__forceinline Weapon *allocateNewWeapon(const WeaponTemplate *weaponTemplate, WeaponSlotType slot) const
	{
		union { void (*symbol)(); Weapon * (BfmeWeaponStore::*member)(const WeaponTemplate *, WeaponSlotType) const; } call;
		call.symbol = &__identifier("?allocateNewWeapon@WeaponStore@@QBEPAVWeapon@@PBVWeaponTemplate@@W4WeaponSlotType@@@Z");
		return (this->*call.member)(weaponTemplate, slot);
	}
};

class MidVirtualSlot90Receiver;
extern Xfer & Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *value);

struct BfmeWeaponTemplateSetView
{
	const ThingTemplate *thingTemplate;
	BfmeWeaponSetFlags flags;
	const WeaponTemplate *templates[4];
};

struct BfmeWeaponSetView
{
	void *vtable;
	const WeaponTemplateSet *templateSet;
	Weapon *weapons[4];
};

#define BfmeThingFactoryGlobal ((BfmeThingFactory *)TheThingFactory)
#define BfmeWeaponStoreGlobal ((BfmeWeaponStore *)TheWeaponStore)

// StringBase's header, whose length retail reads here without a call.
static inline bool weaponNameIsNotEmpty(const AsciiString &name)
{
	const unsigned char *data = *reinterpret_cast<const unsigned char *const *>(&name);
	return data != NULL && *reinterpret_cast<const unsigned short *>(data + 4) != 0;
}

// The existing WeaponSet declaration and its four-slot destructor prove the
// object layout. The retail Xfer calls prove the BFME virtual slots below.
void WeaponSet::DoXfer(Xfer &stream)
{
	Xfer *xfer = &stream;
	BfmeWeaponSetView *weaponSet = reinterpret_cast<BfmeWeaponSetView *>(this);
	BfmeWeaponSetXferView *bfme = reinterpret_cast<BfmeWeaponSetXferView *>(xfer);

	if (bfme->IsLightCRC())
		return;

	{
		BfmeWeaponVersion version = { { 1, 1 } };
		bfme->xferVersion(version);
	}

	if (bfme->IsLoading())
	{
		AsciiString templateName;
		BfmeWeaponSetFlags flags;

		bfme->xferAsciiString(templateName);
		{
			typedef void (BfmeWeaponSetFlags::*XferFn)(BfmeWeaponSetXferView *);
			union { void (*fn)(); XferFn call; } u = { __identifier("?xfer@BfmeWeaponSetFlags@@QAEXPAVBfmeWeaponSetXferView@@@Z") };
			(flags.*u.call)(bfme);
		}
		if (!weaponNameIsNotEmpty(templateName))
		{
			weaponSet->templateSet = NULL;
		}
		else
		{
			const ThingTemplate *thingTemplate;
			{
				typedef const ThingTemplate *(BfmeThingFactory::*FindFn)(const AsciiString &) const;
				union { void (*fn)(); FindFn call; } u = { __identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z") };
				thingTemplate = (BfmeThingFactoryGlobal->*u.call)(
					templateName);
			}
			if (thingTemplate == NULL)
			{
				XferExceptionStorage error;
				((XferException *)&error)->XferException::XferException(5, 0);
				_CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
			}

			{
				typedef void *(BfmeThingLP::*TestFn)(unsigned int *);
				union { void (*fn)(); TestFn call; } u = { __identifier("?findWeaponTemplateSet@ThingTemplate@@QBEPBVWeaponTemplateSet@@ABV?$BitFlags@$0BB@@@@Z") };
				weaponSet->templateSet = reinterpret_cast<const WeaponTemplateSet *>(
					(reinterpret_cast<BfmeThingLP *>(const_cast<ThingTemplate *>(thingTemplate))->*u.call)(&flags.bits));
			}
			if (weaponSet->templateSet == NULL)
			{
				XferExceptionStorage error;
				((XferException *)&error)->XferException::XferException(5, 0);
				_CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
			}
		}
	}
	else
	{
		AsciiString templateName;
		BfmeWeaponSetFlags flags;
		if (weaponSet->templateSet != NULL)
		{
			const ThingTemplate *thingTemplate =
				reinterpret_cast<const BfmeWeaponTemplateSetView *>(weaponSet->templateSet)->thingTemplate;
			if (thingTemplate == NULL)
			{
				XferExceptionStorage error;
				((XferException *)&error)->XferException::XferException(5, 0);
				_CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
			}
			templateName = *reinterpret_cast<const AsciiString *>(
				reinterpret_cast<const unsigned char *>(thingTemplate) + 0x20);
			flags.bits = reinterpret_cast<const BfmeWeaponTemplateSetView *>(
				weaponSet->templateSet)->flags.bits;
		}
		bfme->xferAsciiString(templateName);
		{
			typedef void (BfmeWeaponSetFlags::*XferFn)(BfmeWeaponSetXferView *);
			union { void (*fn)(); XferFn call; } u = { __identifier("?xfer@BfmeWeaponSetFlags@@QAEXPAVBfmeWeaponSetXferView@@@Z") };
			(flags.*u.call)(bfme);
		}
	}

	for (int i = 0; i < 4; ++i)
	{
		bool hasWeaponInSlot = weaponSet->weapons[i] != NULL;
		bfme->xferBool(hasWeaponInSlot);
		if (hasWeaponInSlot)
		{
			if (bfme->IsLoading() && weaponSet->weapons[i] == NULL)
			{
				const BfmeWeaponTemplateSetView *templateSet =
					reinterpret_cast<const BfmeWeaponTemplateSetView *>(weaponSet->templateSet);
				const WeaponTemplate *weaponTemplate = templateSet->templates[i];
				if (weaponTemplate == NULL)
					weaponTemplate = templateSet->templates[0];
				weaponSet->weapons[i] = BfmeWeaponStoreGlobal->allocateNewWeapon(
					weaponTemplate, (WeaponSlotType)i);
			}
			bfme->xferSnapshot(weaponSet->weapons[i]);
		}
	}

	for (int i = 0; i < 4; ++i)
		bfme->xferBool(*reinterpret_cast<bool *>(reinterpret_cast<unsigned char *>(this) + 0x2E + i));

	bfme->xferUser(reinterpret_cast<unsigned char *>(this) + 0x18, 4);
	bfme->xferUser(reinterpret_cast<unsigned char *>(this) + 0x1C, 4);
	bfme->xferUnsignedInt(*reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(this) + 0x20));
	bfme->xferInt(*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(this) + 0x24));
	bfme->xferUnsignedInt(*reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(this) + 0x28));
	bfme->xferBool(*reinterpret_cast<bool *>(reinterpret_cast<unsigned char *>(this) + 0x2D));
	bfme->xferBool(*reinterpret_cast<bool *>(reinterpret_cast<unsigned char *>(this) + 0x2C));
	Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(this) + 0x34));
}
