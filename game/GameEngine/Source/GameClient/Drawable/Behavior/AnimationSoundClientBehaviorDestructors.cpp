// cl: /DNDEBUG /MD /EHsc
// Complete destructor 0x00604B40 and emitted scalar wrapper 0x00604E60.
// Constructor 0x00605380, module factories, and the installed vtables prove
// identity. This family already has its data/global sources in GameClient.
// Retail stores its two vtables (primary at +0, interface at +0x0C),
// calls a method on the global at 0x012F10D0 with this when non-null, then
// runs the middle base dtor (vtable store) and calls the out-of-line root
// base dtor, all under an SEH frame.

class AnimationSoundClientBehavior;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva00113990Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00113E50Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00113E70Caller@@QAEXPAVRva00113E70Target@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00121CD0Ret12@@YGXPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00121CE0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00121D00Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00121CF0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00604F70Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00604bc0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00604F40CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@AnimationSoundClientBehavior@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?Rva00604ED0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?reactToTransformChange@Rva00604EE0Module@@QAEXPAXPBVCoord3D@@M@Z" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?n@Gen_00604be0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?detach@U4Inner00604C00@@QAEXXZ" )() throw( ... );

class AnimationSoundClientBehaviorGlobal
{
public:
    void unregister(AnimationSoundClientBehavior *);
};

class AnimationSoundModuleManager;
extern AnimationSoundModuleManager *TheAnimationSoundModuleManager;

// Retail 0x00113E60 (via ILT 0x0002B8C8) is ??1Rva0002B8C8TailBase@@UAE@XZ
// (game/GameEngine/Source/GameClient/Drawable/Behavior/Rva0002B8C8TailBaseDestructor.cpp).
class Rva0002B8C8TailBase
{
public:
    virtual ~Rva0002B8C8TailBase();

private:
    unsigned char m_pad[8];
public:
	BFME_TABLE_BASE
	virtual void aSCB_RootBaseSlot01() = 0;
	virtual void aSCB_RootBaseSlot02() = 0;
	virtual void aSCB_RootBaseSlot03() = 0;
	virtual void aSCB_RootBaseSlot04() = 0;
	virtual void aSCB_RootBaseSlot05() = 0;
	virtual void aSCB_RootBaseSlot06() = 0;
	virtual void aSCB_RootBaseSlot07() = 0;
	virtual void aSCB_RootBaseSlot08() = 0;
	virtual void aSCB_RootBaseSlot09() = 0;
	virtual void aSCB_RootBaseSlot10() = 0;
	virtual void aSCB_RootBaseSlot11() = 0;
	virtual void aSCB_RootBaseSlot12() = 0;
};

class ASCB_Iface
{
public:
    virtual void ascbIfaceVslot() = 0;
public:
	BFME_TABLE_BASE
	virtual void aSCB_IfaceSlot01() = 0;
};

class ASCB_MiddleBase : public Rva0002B8C8TailBase
{
public:
    virtual ~ASCB_MiddleBase() {}
public:
	BFME_TABLE_SLOT( aSCB_RootBaseSlot01, Rva0002B8C8TailBase, "?Rva00113990Noop@@YAXXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot02, Rva0002B8C8TailBase, "?name@Rva00113E50Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot03, Rva0002B8C8TailBase, "?invoke@Rva00113E70Caller@@QAEXPAVRva00113E70Target@@@Z" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot05, Rva0002B8C8TailBase, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot06, Rva0002B8C8TailBase, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot07, Rva0002B8C8TailBase, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot08, Rva0002B8C8TailBase, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot09, Rva0002B8C8TailBase, "?Rva00121CD0Ret12@@YGXPAX00@Z" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot10, Rva0002B8C8TailBase, "?Rva00121CE0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot11, Rva0002B8C8TailBase, "?Rva00121D00Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot12, Rva0002B8C8TailBase, "?Rva00121CF0Zero@@YAHXZ" )
};

class AnimationSoundClientBehavior : public ASCB_MiddleBase, public ASCB_Iface
{
protected:
    virtual ~AnimationSoundClientBehavior();
public:
	BFME_TABLE_SLOT( ascbIfaceVslot, ASCB_Iface, "?n@Gen_00604be0@@QAEXXZ" )
	BFME_TABLE_SLOT( aSCB_IfaceSlot01, ASCB_Iface, "?detach@U4Inner00604C00@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( aSCB_RootBaseSlot01, Rva0002B8C8TailBase, "?Rva00604F70Noop@@YAXXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot02, Rva0002B8C8TailBase, "?m@Gen_00604bc0@@QAEIXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot03, Rva0002B8C8TailBase, "?invoke@Rva00604F40CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot04, Rva0002B8C8TailBase, "?getModuleNameKey@AnimationSoundClientBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot05, Rva0002B8C8TailBase, "?Rva00604ED0@@YAXXZ" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot09, Rva0002B8C8TailBase, "?reactToTransformChange@Rva00604EE0Module@@QAEXPAXPBVCoord3D@@M@Z" )
	BFME_TABLE_SLOT( aSCB_RootBaseSlot10, Rva0002B8C8TailBase, "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )
};

// ??1AnimationSoundClientBehavior@@MAE@XZ
AnimationSoundClientBehavior::~AnimationSoundClientBehavior()
{
    if (TheAnimationSoundModuleManager) {
        ((AnimationSoundClientBehaviorGlobal *)TheAnimationSoundModuleManager)->unregister(this);
    }
}
