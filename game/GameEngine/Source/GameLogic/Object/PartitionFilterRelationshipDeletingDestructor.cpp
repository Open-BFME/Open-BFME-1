// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructor for PartitionFilterRelationship. It is public:
// retail's thunk table confirms ??_G...@@UAEPAXI@Z here and ??1...@@UAE@XZ at 0x000EC7A0.
// Vtable 0x00C85DC0 slots name this class (?allow@PartitionFilterRelationship@@UAE_NPAVObject@@@Z); its slot zero routes
// through ILT 0x000080B7 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00004C87 reaches cleanup body 0x000EC7A0.

class PartitionFilterRelationship
{
public:
	virtual ~PartitionFilterRelationship();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00004c87@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1PartitionFilterRelationship@@UAE@XZ=?j_00004c87@@YAXXZ")
private:
	friend void forcePartitionFilterRelationshipDeletingDestructor();
};

void forcePartitionFilterRelationshipDeletingDestructor()
{
	PartitionFilterRelationship value;
}
