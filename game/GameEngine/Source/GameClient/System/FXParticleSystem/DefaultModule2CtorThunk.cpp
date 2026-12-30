// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /O2 /Ob2

// The retail ILT at 0x0003331B is the named
// DefaultModule2CtorShim::construct route and jumps to 0x005FFDB0.  Its
// callers include the real DefaultModule2Allocation constructor at
// 0x005EB510 and ConcreteModuleTemplate<DefaultModuleTag<1>>::createModule
// at 0x005EBFB0.  The semantic owner is therefore the DefaultModule2
// constructor route. Full262B ends5FFEB6CC afterret8; allocationcaller
// reserves60B. Holderbase20B plus4Bsecondary/category slices put the
// updateinfo base at1C; five12B records copy sourceC..47 tothis20..5B
// and the scalar source48 tothis5C. Constructor identity staysRVA-derived.

#include <new>
#include "../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?handle@Rva005EC920@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E75E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E75F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7600@@WBM@AEXXZ")() throw(...);


extern "C" void __identifier("??_GRva005E4E40@@UAEPAXI@Z")() throw(...);
#include "../../../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005EC9F0Deleting, "?bfmeGoDJE@@YIXPAUBfmeThingDJE@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005EC9F0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E75D0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005ff8d0@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);


class BfmeListCU;

template <class T>
class TrackingPtr
{
};

namespace FXParticleSystem
{

class ParticleSystem;

struct RandomVariableImage
{
	unsigned int value0;
	unsigned int value1;
	unsigned int value2;
};

class DefaultUpdateModuleInfo
{
public:
	BFME_TABLE_BASE
	DefaultUpdateModuleInfo();
	~DefaultUpdateModuleInfo();
	// Retail 0x01113174: 0x005EC920, 0x005E75E0, 0x005E75F0, 0x005E7600.
	BFME_TABLE_SLOT( infoSlot00, DefaultUpdateModuleInfo, "?handle@Rva005EC920@@WBM@AEXXZ" )
	BFME_TABLE_SLOT( infoSlot01, DefaultUpdateModuleInfo, "?Rva005E75E0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( infoSlot02, DefaultUpdateModuleInfo, "?name@Rva005E75F0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( infoSlot03, DefaultUpdateModuleInfo, "?handle@Rva005E7600@@WBM@AEXXZ" )

	RandomVariableImage var0;
	RandomVariableImage var1;
	RandomVariableImage var2;
	RandomVariableImage var3;
	RandomVariableImage var4;
	unsigned int extra;
};

}

class BfmeHolderCU
{
public:
	BfmeHolderCU(BfmeListCU **list, void *user);
	BFME_TABLE_BASE
	virtual void module0() = 0;

	unsigned int m_storage[4];
};

namespace FXParticleSystem
{

struct DefaultModule2SourceImage
{
	unsigned char prefix[0x0c];
	RandomVariableImage var0;
	RandomVariableImage var1;
	RandomVariableImage var2;
	RandomVariableImage var3;
	RandomVariableImage var4;
	unsigned int extra;
};

class DefaultModule2SecondarySlice
{
public:
	BFME_TABLE_BASE
	virtual void secondary0() = 0;
	__declspec(nothrow) ~DefaultModule2SecondarySlice() {}
};

class DefaultModule2CategorySlice
{
public:
	BFME_TABLE_BASE
	virtual void category0() = 0;
	__declspec(nothrow) ~DefaultModule2CategorySlice() {}
};

}

class DefaultModule2Base
	: public BfmeHolderCU,
	  public FXParticleSystem::DefaultModule2SecondarySlice,
	  public FXParticleSystem::DefaultModule2CategorySlice
{
public:
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_GRva005E4E40@@UAEPAXI@Z" )
	virtual void module1() = 0;
	virtual void module2() = 0;
	virtual void module3() = 0;
	virtual void secondary0() = 0;
	virtual void category0() = 0;
	DefaultModule2Base(TrackingPtr<FXParticleSystem::ParticleSystem> &system,
		const void *source)
		: BfmeHolderCU((BfmeListCU **)&system, (void *)source)
	{
	}
};

class Rva005FFDB0DefaultModule2
	: public DefaultModule2Base,
	  public FXParticleSystem::DefaultUpdateModuleInfo
{
	public:
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "?destroy@?$Rva005EC9F0Deleting@$0A@@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( module1, BfmeHolderCU, "?Rva005E75D0Noop@@YAXXZ" )
	virtual void module2() = 0;
	BFME_TABLE_SLOT( module3, BfmeHolderCU, "?bfmeRefresh@Gen_005ff8d0@@QAEXPAVBfmeFlagTarget@@@Z" )
	virtual void secondary0() = 0;
	virtual void category0() = 0;
	Rva005FFDB0DefaultModule2(
		TrackingPtr<FXParticleSystem::ParticleSystem> &system,
		const void *source);
};

Rva005FFDB0DefaultModule2::Rva005FFDB0DefaultModule2(
	TrackingPtr<FXParticleSystem::ParticleSystem> &system,
	const void *source)
	: DefaultModule2Base(system, source)
	, FXParticleSystem::DefaultUpdateModuleInfo()
{
	const FXParticleSystem::DefaultModule2SourceImage *sourceImage =
		(const FXParticleSystem::DefaultModule2SourceImage *)source;
	var0 = sourceImage->var0;
	var1 = sourceImage->var1;
	var2 = sourceImage->var2;
	var3 = sourceImage->var3;
	var4 = sourceImage->var4;
	extra = sourceImage->extra;
}
