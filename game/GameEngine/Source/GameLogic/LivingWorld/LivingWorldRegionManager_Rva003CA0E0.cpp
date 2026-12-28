// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// LivingWorldRegionManager's xfer, retail 0x003CA0E0 (685 bytes), slot 3 of the
// vtable at 0x010EE010. Saves and loads the enabled flag, the next handle, the
// campaign name and the selected region. On loading it finds the region again,
// hands it the player's name when one is known, and sets the game's map.
//
// The version 2 check reads the active byte twice in its condition: retail
// keeps that byte in a register, and a single read folds into the compare.

#include "ascii_string.h"

typedef unsigned char UnsignedByte;
typedef bool Bool;

struct XferVersion
{
	UnsignedByte m_version;
	UnsignedByte m_currentVersion;
};

class Xfer
{
public:
	virtual void _pad00();
	virtual Bool isLoading();
	virtual Bool isSaving();
	virtual void _pad03(); virtual void _pad04(); virtual void _pad05();
	virtual void _pad06(); virtual void _pad07(); virtual void _pad08();
	virtual void _pad09();
	virtual void xferVersion(XferVersion *version);
	virtual void _pad0b(); virtual void _pad0c(); virtual void _pad0d();
	virtual void _pad0e(); virtual void _pad0f(); virtual void _pad10();
	virtual void _pad11(); virtual void _pad12(); virtual void _pad13();
	virtual void _pad14(); virtual void _pad15(); virtual void _pad16();
	virtual void _pad17(); virtual void _pad18(); virtual void _pad19();
	virtual void xferAsciiString(AsciiString *value);
	virtual void _pad1b(); virtual void _pad1c(); virtual void _pad1d();
	virtual void xferInt(int *value);
	virtual void _pad1f(); virtual void _pad20(); virtual void _pad21();
	virtual void _pad22();
	virtual void xferByte(UnsignedByte *value);
};

struct LivingWorldRegionVector
{
	void *m_begin;
	void *m_end;
	void *m_capacity;
};

class LivingWorldRegionCampaign
{
public:
	void *m_vtable;
	AsciiString m_name;
	char m_unmodelled00[0x28];
	LivingWorldRegionVector m_regions;
};

struct LivingWorldRegionArmy
{
	char m_unmodelled00[0x24];
};

extern "C" void __identifier("?rva0061B500@Rva0061A0F0Owner@@QAEXABVAsciiString@@@Z")() throw(...);

class LivingWorldRegion
{
public:
	void *m_vtable;
	AsciiString m_name;
	AsciiString m_mapName;
	char m_unmodelled0c[0x90];
	LivingWorldRegionArmy *m_armyBegin;
	LivingWorldRegionArmy *m_armyEnd;
	char m_unmodelleda4[0x14];
	AsciiString m_fieldB8;
};

class Glo012F1028Type
{
public:
	char m_unmodelled00[0x2c];
	UnsignedByte m_flag2c;
	UnsignedByte m_flag2d;
	Bool isActive() const { return m_flag2c; }
	Bool isActivePaused() const { return m_flag2c && m_flag2d; }
	char m_unmodelled2e[2];
	AsciiString m_field30;
};

extern "C" Glo012F1028Type *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");
#define Glo012F1028 __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")

// The matched flag test at 0x003968A0 is recorded as returning int; both calls
// here test the result as a bool.
extern "C" void __identifier("?test@Rva003968A0@@QAEHXZ")() throw(...);

static __forceinline bool livingWorldFlagTest(Glo012F1028Type *logic)
{
	typedef bool (Glo012F1028Type::*FlagTest)();
	union { void (*raw)(); FlagTest call; } target;
	target.raw = __identifier("?test@Rva003968A0@@QAEHXZ");
	return (logic->*target.call)();
}

class Rva003C0110Owner
{
public:
	struct Rva003C0110ElementResult
	{
		char m_unmodelled00[0x40];
		AsciiString m_name;
	};
	Rva003C0110ElementResult *findByName(StringBase<char> *key);
};

class GameInfo
{
public:
	void setMap(AsciiString mapName);
};

// GameLogicLoadAllObjects0038F7B0.cpp defines this pointer as a plain void *.
extern "C" void *__identifier("?g_Va012F7090@@3PAXA");

class Glo012F1028Sub
{
public:
	void consume(AsciiString *campaignName);
};

class LivingWorldRegionManager
{
public:
	void rva003CA0E0(Xfer *xfer);
	LivingWorldRegion *rva003C8A50(const AsciiString &regionName);
	void rva003C8D50(Xfer *xfer);
	void transfer003C9EF0(Xfer *xfer);

private:
	void *m_vtable;
	LivingWorldRegionCampaign *m_currentCampaign;
	LivingWorldRegion *m_selectedRegion;
	int m_unmodelled0c;
	UnsignedByte m_enabled;
	char m_unmodelled11[3];
	LivingWorldRegionVector m_regions;
	int m_nextHandle;
	void *m_resource;
	void *m_campaignBegin;
	void *m_campaignEnd;
};

typedef void (LivingWorldRegion::*RegionAsciiCall)(const AsciiString &);

static __forceinline void regionAsciiCall(LivingWorldRegion *region, void (*raw)(),
	const AsciiString &value)
{
	union { void (*plain)(); RegionAsciiCall member; } call;
	call.plain = raw;
	(region->*call.member)(value);
}

// ?rva003CA0E0@LivingWorldRegionManager@@QAEXPAVXfer@@@Z
void LivingWorldRegionManager::rva003CA0E0(Xfer *xfer)
{
	XferVersion version;
	version.m_version = 1;
	version.m_currentVersion = 2;
	xfer->xferVersion(&version);
	xfer->xferByte(&m_enabled);
	xfer->xferInt(&m_nextHandle);

	if (version.m_currentVersion >= 2 && xfer->isLoading() && Glo012F1028 != 0
		&& (Glo012F1028->isActive() || Glo012F1028->isActive())
		&& !Glo012F1028->isActivePaused())
	{
		m_enabled = 0;
	}

	AsciiString campaignName;
	if (xfer->isLoading())
	{
		m_currentCampaign = 0;
		xfer->xferAsciiString(&campaignName);
		((Glo012F1028Sub *)this)->consume(&campaignName);
	}
	else
	{
		campaignName = m_currentCampaign->m_name;
		xfer->xferAsciiString(&campaignName);
	}

	if (xfer->isLoading())
	{
		xfer->xferAsciiString(&campaignName);
		m_selectedRegion = rva003C8A50(campaignName);

		if (version.m_currentVersion >= 2 && m_selectedRegion == 0)
		{
			Glo012F1028Type *logic = Glo012F1028;
			if (logic != 0 && logic->m_flag2c
				&& !livingWorldFlagTest(logic))
			{
				const AsciiString &source = logic->m_field30;
				campaignName = source;
				m_selectedRegion = rva003C8A50(campaignName);
			}
		}

		rva003C8D50(xfer);

		LivingWorldRegion *region = m_selectedRegion;
		if (region != 0)
		{
			Rva003C0110Owner::Rva003C0110ElementResult *found = 0;
			if (region->m_armyEnd - region->m_armyBegin != 0
				&& Glo012F1028 != 0 && Glo012F1028->isActive()
				&& !livingWorldFlagTest(Glo012F1028))
			{
				const AsciiString &source = region->m_fieldB8;
				AsciiString key(source);
				found = ((Rva003C0110Owner *)Glo012F1028)->findByName(&key);
			}
			if (found != 0)
				regionAsciiCall(m_selectedRegion, __identifier("?rva0061B500@Rva0061A0F0Owner@@QAEXABVAsciiString@@@Z"), found->m_name);
			else
				regionAsciiCall(m_selectedRegion, __identifier("?rva0061B500@Rva0061A0F0Owner@@QAEXABVAsciiString@@@Z"), AsciiString::TheEmptyString);

			if (__identifier("?g_Va012F7090@@3PAXA") != 0)
			{
				const char *mapName = m_selectedRegion->m_mapName.str();
				AsciiString path;
				path.format("maps\\%s\\%s.map", mapName, mapName);
				((GameInfo *)__identifier("?g_Va012F7090@@3PAXA"))->setMap(path);
			}
		}
	}
	else if (xfer->isSaving())
	{
		if (m_selectedRegion != 0)
			campaignName = m_selectedRegion->m_name;
		else
			campaignName = "";
		xfer->xferAsciiString(&campaignName);
		rva003C8D50(xfer);
	}

	transfer003C9EF0(xfer);
}
