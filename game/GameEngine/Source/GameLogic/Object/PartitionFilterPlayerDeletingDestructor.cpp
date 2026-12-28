// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructor for PartitionFilterPlayer.
// Vtable 0x00C9688C slots name this class (?Allow@PartitionFilterPlayer@@MBE_NABVObject@@@Z); its slot zero routes
// through ILT 0x00003EB8 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00016D5B reaches cleanup body 0x00160CD0.

class Object;
class PartitionFilterPlayer
{
public:
	virtual ~PartitionFilterPlayer();
protected:
	virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;
private:
	friend void forcePartitionFilterPlayerDeletingDestructor();
};

void forcePartitionFilterPlayerDeletingDestructor()
{
	PartitionFilterPlayer value;
}
