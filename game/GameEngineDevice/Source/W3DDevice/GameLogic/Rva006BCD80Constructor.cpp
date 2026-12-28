// cl: /DNDEBUG /MD /EHsc /O2
// ??0W3DRenderObjectSnapshot@@AAE@PAVRenderObjClass@@PAUDrawableInfo@@_N@Z
// Retail 0x006BCD80: vtable 0x0111D024 names the class by literal; W3DGhostObject::snapShot allocates 12 bytes and calls it.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?loadPostProcess@W3DRenderObjectSnapshot@@MAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_006bce00@@QAEIXZ")() throw(...);
extern "C" void __identifier("?xfer@W3DRenderObjectSnapshot@@MAEXPAVXfer@@@Z")() throw(...);

class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ() { }
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class RenderObjClass;
struct DrawableInfo;

class W3DRenderObjectSnapshot : public BfmeBaseVUQ
{
private:
	virtual ~W3DRenderObjectSnapshot();

private:
	W3DRenderObjectSnapshot( RenderObjClass *parentRobj, DrawableInfo *drawInfo, bool cloneParentRobj );
	void update( RenderObjClass *robj, DrawableInfo *drawInfo, bool cloneParentRobj );

	RenderObjClass *m_robj;           ///< +0x04
	W3DRenderObjectSnapshot *m_next;  ///< +0x08
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?loadPostProcess@W3DRenderObjectSnapshot@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?m@Gen_006bce00@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?xfer@W3DRenderObjectSnapshot@@MAEXPAVXfer@@@Z" )
};

W3DRenderObjectSnapshot::W3DRenderObjectSnapshot( RenderObjClass *parentRobj, DrawableInfo *drawInfo, bool cloneParentRobj )
	: m_robj( 0 ), m_next( 0 )
{
	update( parentRobj, drawInfo, cloneParentRobj );
}
