// cl: /DNDEBUG /MD /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME5: ResourceGatheringManager's virtual destructor.

#define _STLP_NO_EXCEPTIONS 1
#include <list>

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@ResourceGatheringManager@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva000E6130Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_000E6910@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );

class ResourceGatheringManagerBase
{
public:
	virtual ~ResourceGatheringManagerBase() {}
public:
	BFME_TABLE_BASE
	virtual void resourceGatheringManagerBaseSlot01() = 0;
	virtual void resourceGatheringManagerBaseSlot02() = 0;
	virtual void resourceGatheringManagerBaseSlot03() = 0;
};

// Retail's table 0x00C84C40 holds this destructor's scalar wrapper and then
// three implemented slots (0x000E6120, 0x000E6130, 0x000E6910), none of them
// pure. BFME2-Rebuild's ResourceGatheringManager.h puts Snapshot's
// loadPostProcess, GetSnapshotName and xfer overrides there; their BFME 1
// names are not established, so this view declares slot zero only.
class ResourceGatheringManager : public ResourceGatheringManagerBase
{
public:
	virtual ~ResourceGatheringManager();

private:
	_STL::list<int> m_supplyWarehouses;
	_STL::list<int> m_supplyCenters;
public:
	BFME_TABLE_SLOT( resourceGatheringManagerBaseSlot01, ResourceGatheringManagerBase, "?loadPostProcess@ResourceGatheringManager@@MAEXXZ" )
	BFME_TABLE_SLOT( resourceGatheringManagerBaseSlot02, ResourceGatheringManagerBase, "?name@Rva000E6130Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( resourceGatheringManagerBaseSlot03, ResourceGatheringManagerBase, "?bfmeSeed@Gen_000E6910@@QAEXPAVBfmeSeedTarget@@@Z" )
};

// ??1ResourceGatheringManager@@UAE@XZ
ResourceGatheringManager::~ResourceGatheringManager()
{
	m_supplyWarehouses.erase(m_supplyWarehouses.begin(), m_supplyWarehouses.end());
	m_supplyCenters.erase(m_supplyCenters.begin(), m_supplyCenters.end());
}
