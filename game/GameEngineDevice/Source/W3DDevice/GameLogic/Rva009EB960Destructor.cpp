// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Include/Precompiled /Igame/GameEngine/Source/Common/System /Igame/Libraries/Source/WWVegas/WWLib

// BFME's base here is SubsystemInterface itself, not Zero Hour's Snapshot: the
// base destructor call goes to the 14-byte body at 0x009A1A40, which is
// ??1SubsystemInterface@@UAE@XZ.  SubsystemInterface is vptr + m_name, i.e.
// eight bytes, so the render object this body deletes sits at +0x08.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
#include "PreRTS.h"

#include "../../../../Libraries/Source/subsystem/SubsystemInterface.h"
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva009EBA10Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva009EBA20Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva009EBA30@@QAEXXZ")() throw(...);
extern "C" void __identifier("?forward@Rva009EBA00Forward@@QAEXXZ")() throw(...);

class AssetManagerImpl
{
public:
	~AssetManagerImpl();
};

class Rva009EB960 : public SubsystemInterface
{
public:
	virtual ~Rva009EB960();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( init, Rva009EB960, "?Rva009EBA10Noop@@YAXXZ" )
	BFME_TABLE_SLOT( reset, Rva009EB960, "?Rva009EBA20Noop@@YAXXZ" )
	BFME_TABLE_SLOT( update, Rva009EB960, "?invoke@Rva009EBA30@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot09, Rva009EB960, "?forward@Rva009EBA00Forward@@QAEXXZ" )

private:
	AssetManagerImpl *m_renderObject;			// +0x08
};

Rva009EB960::~Rva009EB960()
{
	delete m_renderObject;
}