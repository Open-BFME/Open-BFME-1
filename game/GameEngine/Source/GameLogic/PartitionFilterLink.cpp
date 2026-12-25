// cl: /O2 /G7 /DNDEBUG /MD
class PartitionFilter
{
public:
    PartitionFilter *link(PartitionFilter *next);
    unsigned int m_vptr;
    PartitionFilter *m_next;
};

// ?link@PartitionFilter@@QAEPAV1@PAV1@@Z
// Open BFME 2: Code/Libraries/Source/partitionmanager/partitionmanager_filter.cpp.
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in BannerCarrierUpdateRva002850A0.cpp,
// ReplenishUnitsBehavior_update.cpp.
inline __declspec(noinline) PartitionFilter *PartitionFilter::link(PartitionFilter *next)
{
    PartitionFilter *cur;
    for (cur = this; cur->m_next; cur = cur->m_next)
        ;
    cur->m_next = next;
    return this;
}

// ?forcePartitionFilterLink@@YAPAXXZ absent-from-retail
void *forcePartitionFilterLink()
{
	PartitionFilter * (PartitionFilter::*function)(PartitionFilter *next) = &PartitionFilter::link;
	return *(void **)&function;
}
