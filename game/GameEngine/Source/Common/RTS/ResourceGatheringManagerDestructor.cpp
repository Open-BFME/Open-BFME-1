// cl: /DNDEBUG /MD /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME5: ResourceGatheringManager's virtual destructor.

#define _STLP_NO_EXCEPTIONS 1
#include <list>

class ResourceGatheringManagerBase
{
public:
	virtual ~ResourceGatheringManagerBase() {}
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
};

// ??1ResourceGatheringManager@@UAE@XZ
ResourceGatheringManager::~ResourceGatheringManager()
{
	m_supplyWarehouses.erase(m_supplyWarehouses.begin(), m_supplyWarehouses.end());
	m_supplyCenters.erase(m_supplyCenters.begin(), m_supplyCenters.end());
}
