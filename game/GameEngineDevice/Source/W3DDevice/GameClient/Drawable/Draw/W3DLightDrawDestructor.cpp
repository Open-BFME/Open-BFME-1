// cl: /DNDEBUG /MD /EHsc
// W3DLightDraw::~W3DLightDraw, retail RVA 0x00758580.
//
// The primary vtable at VA 0x01122B20 has 59 entries.  Its slot-zero
// deleting destructor (RVA 0x00758860) reaches this complete-object
// destructor through ILT 0x0004B62D.  DrawModule's 59-entry primary table is
// VA 0x01121BA8.  The declarations below are TU-local ABI reconciliation for
// those complete tables; unresolved lexical identities stay RVA-derived.

#include "../../../../../../GameEngine/Include/Common/ScalarTypes.h"

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva007500B0@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00750170GetFloat@@YAMXZ")() throw(...);
extern "C" void __identifier("?Rva007501B0Ret4@@YGXH@Z")() throw(...);
extern "C" void __identifier("?Rva007501C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00758550Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00758560Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00758570Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeCondition4Callback@DrawModule@@QAEXXZ")() throw(...);
extern "C" void __identifier("?callTwo@Rva00750010@@QAEXPAX0@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva0074FF70Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?setHidden@DrawModule@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001139d0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00758520Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00758670@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@W3DLightDraw@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?rva00758530@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeReset@Gen_00758630@@QAEX_N@Z")() throw(...);
extern "C" void __identifier("?body@Rva00758540Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0074ffa0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?noop@Rva0074FFD0Object@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?noop@Rva00750080Owner@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?rva007501D0@DrawModule@@QAEXII@Z")() throw(...);




class ChunkLoadClass;
class ChunkSaveClass;
struct Coord3D;
class Matrix3D;
class MemoryPool;
class PersistFactoryClass;
class Xfer;

// The light hierarchy is RefCountClass -> RenderObjClass -> LightClass ->
// W3DDynamicLight.  RenderObjClass's two secondary bases are material here:
// they keep RefCountClass (and therefore NumRefs at +4) as the primary base.
class RefCountClass
{
public:
	virtual void Delete_This();

	void Release_Ref() const
	{
		--m_numRefs;
		if (m_numRefs == 0)
			const_cast<RefCountClass *>(this)->Delete_This();
	}

protected:
	virtual ~RefCountClass();

private:
	mutable int m_numRefs;                 // +0x04
};

class PostLoadableClass
{
public:
	virtual ~PostLoadableClass();
	virtual void On_Post_Load();

private:
	Bool m_isPostLoadRegistered;
};

class PersistClass : public PostLoadableClass
{
public:
	virtual const PersistFactoryClass &Get_Factory() const = 0;
	virtual Bool Save(ChunkSaveClass &save);
	virtual Bool Load(ChunkLoadClass &load);
};

class MultiListObjectClass
{
public:
	virtual ~MultiListObjectClass();

private:
	void *m_listNode;
};

class RenderObjClass : public RefCountClass, public PersistClass, public MultiListObjectClass
{
protected:
	virtual ~RenderObjClass();
};

class LightClass : public RenderObjClass
{
protected:
	virtual ~LightClass();
	char m_renderAndLightState[0x124 - sizeof(RenderObjClass)];
};

typedef char LightClass_size_must_be_0x124[(sizeof(LightClass) == 0x124) ? 1 : -1];

class W3DDynamicLight : public LightClass
{
public:
	virtual ~W3DDynamicLight();

	void setEnabled(Bool enabled)
	{
		m_enabled = enabled;
		m_decayRange = false;
		m_decayFrameCount = 0;
		m_decayColor = false;
		m_increaseFrameCount = 0;
	}

private:
	Bool m_priorEnable;                    // +0x124
	Bool m_processMe;                      // +0x125
	int m_prevMinX;                        // +0x128
	int m_prevMinY;
	int m_prevMaxX;
	int m_prevMaxY;
	int m_minX;
	int m_minY;
	int m_maxX;
	int m_maxY;
	Bool m_enabled;                        // +0x148
	Bool m_decayRange;                     // +0x149
	Bool m_decayColor;                     // +0x14A
	UnsignedInt m_curDecayFrameCount;      // +0x14C
	UnsignedInt m_curIncreaseFrameCount;   // +0x150
	UnsignedInt m_decayFrameCount;         // +0x154
	UnsignedInt m_increaseFrameCount;      // +0x158
};

typedef char W3DDynamicLight_enabled_must_be_0x148[
	(sizeof(W3DDynamicLight) >= 0x15C) ? 1 : -1];

// The primary DrawModule table is indexed explicitly below.  Each neutral
// name records the retail implementation RVA, and each argument records only
// an observed four-byte ABI word where its public type is not yet proved.
class MemoryPoolObject
{
protected:
	BFME_TABLE_BASE
	virtual ~MemoryPoolObject();                                      // 00 -> 0x00750350
	BFME_TABLE_SLOT( getObjectMemoryPool, MemoryPoolObject, "?m@Gen_001139d0@@QAEXXZ" )                        // 01 -> 0x001139D0
	BFME_TABLE_SLOT( rva0074FF70, MemoryPoolObject, "?name@Rva0074FF70Named@@QBEPBDXZ" )                          // 02 -> 0x0074FF70
};

class Module : public MemoryPoolObject
{
protected:
	BFME_TABLE_SLOT( rva001139A0, Module, "?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )                             // 03 -> 0x001139A0

public:
	BFME_TABLE_BASE
	virtual void getModuleNameKey() = 0;                 // 04 -> purecall
	BFME_TABLE_SLOT( rva00113B40, Module, "?m@Gen_00113b40@@QAEXXZ" )                                      // 05 -> 0x00113B40
	BFME_TABLE_SLOT( rva00113B50, Module, "?Rva00113B50Noop@@YAXXZ" )                                      // 06 -> 0x00113B50
	virtual void rva00113B60();                                      // 07 -> 0x00113B60
	BFME_TABLE_SLOT( rva00113B70, Module, "?b_00113b70@@YAXXZ" )                                      // 08 -> 0x00113B70

protected:
	const void *m_moduleData;                                         // +0x04
};

class DrawableModule : public Module
{
protected:
	virtual ~DrawableModule();
	void *m_drawable;                                                  // +0x08
};

class ObjectDrawInterface;
class DebrisDrawInterface;
class RopeDrawInterface;
class LaserDrawInterface;

class DrawModule : public DrawableModule
{
protected:
	// The authentic DrawModule destructor is empty and inline; its compiler-
	// generated vptr transition is the retail store at RVA 0x007585E8.
	virtual ~DrawModule() {}

public:
	BFME_TABLE_BASE
	virtual void doDrawModule(const Matrix3D *transform) = 0;          // 09 -> purecall
	virtual void setShadowsEnabled() = 0;                  // 10 -> purecall
	virtual void releaseShadows() = 0;                                // 11 -> purecall
	virtual void allocateShadows() = 0;                               // 12 -> purecall
	virtual void rva0074FF80();                                       // 13 -> 0x0074FF80
	BFME_TABLE_SLOT( setHidden, DrawModule, "?setHidden@DrawModule@@UAEX_N@Z" )                              // 14 -> 0x0074FF90
	BFME_TABLE_SLOT( rva0074FFA0, DrawModule, "?m@Gen_0074ffa0@@QAE_NXZ" )                                 // 15 -> 0x0074FFA0
	virtual void rva0074FFC0(UnsignedInt);                            // 16 -> 0x0074FFC0
	virtual void rva0074FFB0(UnsignedInt);                            // 17 -> 0x0074FFB0
	BFME_TABLE_SLOT( rva0074FFD0, DrawModule, "?noop@Rva0074FFD0Object@@QAEXHH@Z" )               // 18 -> 0x0074FFD0
	virtual void setTerrainDecalOpacity(Real opacity);                 // 19 -> 0x0074FFE0
	virtual void rva0074FFF0(UnsignedInt);                            // 20 -> 0x0074FFF0
	virtual void rva00750000(UnsignedInt);                            // 21 -> 0x00750000
	BFME_TABLE_SLOT( rva00750010, DrawModule, "?callTwo@Rva00750010@@QAEXPAX0@Z" )               // 22 -> 0x00750010
	virtual void rva00750020(UnsignedInt);                            // 23 -> 0x00750020
	virtual void rva00750030(UnsignedInt, UnsignedInt);               // 24 -> 0x00750030
	virtual void rva00750040();                                       // 25 -> 0x00750040
	virtual void rva00750050(UnsignedInt);                            // 26 -> 0x00750050
	virtual void rva00750060(UnsignedInt);                            // 27 -> 0x00750060
	virtual void rva00750070(UnsignedInt);                            // 28 -> 0x00750070
	BFME_TABLE_SLOT( rva00750080, DrawModule, "?noop@Rva00750080Owner@@QAEXPAX@Z" )                            // 29 -> 0x00750080
	virtual void rva00750090(UnsignedInt, UnsignedInt, UnsignedInt);  // 30 -> 0x00750090
	virtual void rva007500A0();                                       // 31 -> 0x007500A0
	virtual void setFullyObscuredByShroud() = 0;         // 32 -> purecall
	BFME_TABLE_SLOT( rva007500B0, DrawModule, "?Rva007500B0@@YAXXZ" )                                       // 33 -> 0x007500B0
	virtual Bool isVisible() const;                                   // 34 -> 0x007500C0
	virtual void reactToTransformChange(const Matrix3D *oldTransform,
		const Coord3D *oldPosition, Real oldAngle) = 0;                 // 35 -> purecall
	virtual void reactToGeometryChange() = 0;                         // 36 -> purecall
	virtual Bool isLaser() const;                                     // 37 -> 0x007500D0
	virtual ObjectDrawInterface *getObjectDrawInterface(); // slot 39 -> 0x007500E0
	virtual const ObjectDrawInterface *getObjectDrawInterface() const; // slot 38 -> 0x007500F0
	virtual DebrisDrawInterface *getDebrisDrawInterface(); // slot 41 -> 0x00750100
	virtual const DebrisDrawInterface *getDebrisDrawInterface() const; // slot 40 -> 0x00750110
	virtual RopeDrawInterface *getRopeDrawInterface(); // slot 43 -> 0x00750120
	virtual const RopeDrawInterface *getRopeDrawInterface() const; // slot 42 -> 0x00750130
	virtual LaserDrawInterface *getLaserDrawInterface(); // slot 45 -> 0x00750140
	virtual const LaserDrawInterface *getLaserDrawInterface() const; // slot 44 -> 0x00750150
	virtual void *rva00750160();                                      // 46 -> 0x00750160
	BFME_TABLE_SLOT( rva00750170, DrawModule, "?Rva00750170GetFloat@@YAMXZ" )                                 // 47 -> 0x00750170
	virtual void rva00750180(UnsignedInt);                            // 48 -> 0x00750180
	virtual void rva00750190(UnsignedInt, UnsignedInt);               // 49 -> 0x00750190
	virtual Bool rva007501A0() const;                                 // 50 -> 0x007501A0
	BFME_TABLE_SLOT( rva007501B0, DrawModule, "?Rva007501B0Ret4@@YGXH@Z" )                            // 51 -> 0x007501B0
	BFME_TABLE_SLOT( rva007501C0, DrawModule, "?Rva007501C0Noop@@YAXXZ" )                                       // 52 -> 0x007501C0
	BFME_TABLE_SLOT( rva007501D0, DrawModule, "?rva007501D0@DrawModule@@QAEXII@Z" )               // 53 -> 0x007501D0
	virtual void rva007501E0();                                       // 54 -> 0x007501E0
	virtual void rva007501F0(UnsignedInt);                            // 55 -> 0x007501F0
	virtual void rva00750200(UnsignedInt);                            // 56 -> 0x00750200
	virtual Bool rva00750210() const;                                 // 57 -> 0x00750210
	BFME_TABLE_SLOT( bfmeCondition4Callback, DrawModule, "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )                            // 58 -> 0x00750220
};

class W3DLightDraw : public DrawModule
{
private:
	virtual ~W3DLightDraw();
public:                                          // 00 -> 0x00758860

protected:
	BFME_TABLE_SLOT( getObjectMemoryPool, W3DLightDraw, "?m@Gen_001139d0@@QAEXXZ" )                        // 01 -> 0x001139D0
	BFME_TABLE_SLOT( rva0074FF70, W3DLightDraw, "?name@Rva00758520Named@@QBEPBDXZ" )                          // 02 -> 0x00758520
	BFME_TABLE_SLOT( rva001139A0, W3DLightDraw, "?bfmeSeed@Gen_00758670@@QAEXPAVBfmeSeedTarget@@@Z" )                             // 03 -> 0x00758670

public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( getModuleNameKey, W3DLightDraw, "?getModuleNameKey@W3DLightDraw@@UBE?AW4NameKeyType@@XZ" )                     // 04 -> 0x007586F0
	virtual void rva00113B60();                                      // 07 -> 0x00113B60
	virtual void doDrawModule(const Matrix3D *transform);             // 09 -> 0x00758890
	BFME_TABLE_SLOT( setShadowsEnabled, W3DLightDraw, "?rva00758530@@YGXH@Z" )                     // 10 -> 0x00758530
	BFME_TABLE_SLOT( releaseShadows, W3DLightDraw, "?Rva00758560Noop@@YAXXZ" )                                    // 11 -> 0x00758560
	BFME_TABLE_SLOT( allocateShadows, W3DLightDraw, "?Rva00758570Noop@@YAXXZ" )                                   // 12 -> 0x00758570
	BFME_TABLE_SLOT( setHidden, W3DLightDraw, "?bfmeReset@Gen_00758630@@QAEX_N@Z" )                              // 14 -> 0x00758630
	BFME_TABLE_SLOT( setFullyObscuredByShroud, W3DLightDraw, "?body@Rva00758540Body@@QAEXH@Z" )             // 32 -> 0x00758540
	virtual void reactToTransformChange(const Matrix3D *oldTransform,
		const Coord3D *oldPosition, Real oldAngle);                     // 35 -> 0x00758AC0
	BFME_TABLE_SLOT( reactToGeometryChange, W3DLightDraw, "?Rva00758550Noop@@YAXXZ" )                             // 36 -> 0x00758550

private:
	W3DDynamicLight *m_light;                                         // +0x0C
};

typedef char W3DLightDraw_light_must_be_at_0x0C[(sizeof(DrawModule) == 0x0C) ? 1 : -1];

Bool DrawModule::rva00750210() const
{
	return true;
}

void DrawModule::rva00750020(UnsignedInt)
{
}

void DrawModule::rva00750190(UnsignedInt, UnsignedInt)
{
}

void W3DLightDraw::rva00113B60()
{
}

W3DLightDraw::~W3DLightDraw()
{
	m_light->setEnabled(false);
	if (m_light)
	{
		m_light->Release_Ref();
		m_light = 0;
	}
}
