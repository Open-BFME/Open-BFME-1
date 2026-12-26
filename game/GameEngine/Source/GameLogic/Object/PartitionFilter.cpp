// cl: /DNDEBUG /MD /EHsc
//
// The base of BFME's partition filters. Retail's table at VA 0x01083B5C has
// three slots: the deleting destructor (0x000C3BB0), the pure Allow, and
// AllowPlayer (0x000C3BA0), whose default lets every player through.
// Identity: targets/game/reverse/identity_evidence/01083b5c-partitionfilter-tables.md

class Object;

class PartitionFilter
{
public:
	virtual ~PartitionFilter() { }
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

protected:
	PartitionFilter *m_next;
};

unsigned int PartitionFilter::AllowPlayer() const
{
	return 0xFFFFFFFF;
}

// The inline destructor above needs one use to emit the table and its
// deleting destructor here.
// ?forcePartitionFilterDestructor@@YAXPAVPartitionFilter@@@Z absent-from-retail
void forcePartitionFilterDestructor(PartitionFilter *filter)
{
	filter->PartitionFilter::~PartitionFilter();
}
