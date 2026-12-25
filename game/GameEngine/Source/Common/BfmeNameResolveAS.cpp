// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
//
// Open-BFME5: the name resolve at retail 0x002DAE80, 42 bytes.  The stored
// name is copied into the by-value argument slot the registry lookup takes,
// so the callee owns it and no unwind frame is emitted.

class StringBaseNarrowAS
{
protected:
	StringBaseNarrowAS(const StringBaseNarrowAS &other);

	~StringBaseNarrowAS(void);

	char *m_bfmeNarrowAS;
};

class AsciiStringAS : public StringBaseNarrowAS
{
public:
	AsciiStringAS(const AsciiStringAS &other) : StringBaseNarrowAS(other)
	{
	}

	~AsciiStringAS(void)
	{
	}
};

class BfmeRegistryAS
{
public:
	void *bfmeFindAS(AsciiStringAS name);
};

// Retail global at 0x012EF738 is EA's WeaponStore singleton, defined once in
// game/GameEngine/Source/GameLogic/Object/Weapon.cpp; this TU keeps its own
// BfmeRegistryAS view and applies it at the use. Only ever used as a pointee,
// so a forward declaration is enough (the definition lives in
// Common/System/game_engine_subsystems.h).
class WeaponStore;

extern WeaponStore *TheWeaponStore;

class BfmeResolverAS
{
public:
	void bfmeRefreshAS(void);

	void resolveWeaponTemplate(void);

	char m_bfmePadAAS[0x58];
	void *m_weaponTemplate;
	char m_bfmePadBAS[4];
	AsciiStringAS m_weaponName;
};

void BfmeResolverAS::resolveWeaponTemplate(void)
{
	bfmeRefreshAS();

	m_weaponTemplate = ((BfmeRegistryAS *)TheWeaponStore)->bfmeFindAS(m_weaponName);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??0StringBaseNarrowAS@@IAE@ABV0@@Z=??0?$StringBase@D@@AAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:??1StringBaseNarrowAS@@IAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeFindAS@BfmeRegistryAS@@QAEPAXVAsciiStringAS@@@Z=?findWeaponTemplate@WeaponStore@@QBEPBVWeaponTemplate@@VAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?bfmeRefreshAS@BfmeResolverAS@@QAEXXZ=?clear@Rva002DF360@@QAEXXZ")
