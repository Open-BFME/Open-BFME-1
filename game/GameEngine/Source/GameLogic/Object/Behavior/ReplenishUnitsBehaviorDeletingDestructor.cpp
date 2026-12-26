// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for ReplenishUnitsBehavior.
// The exact constructor at 0x002044E0 installs dedicated vtable 0x010A5C44;
// slot zero routes through ILT 0x0000CE4B to this 30-byte wrapper, whose
// complete destructor is reached through ILT 0x0002CCB4.

class ReplenishUnitsBehavior
{
protected:
	virtual ~ReplenishUnitsBehavior();
private:
	// Retail's destructor is protected (ILT 0x0002CCB4 CONFIRMS @@MAE and
	// contradicts @@UAE), so only a friend can instantiate the class to make
	// MSVC emit the scalar-deleting destructor. A friend declaration changes
	// no code; ilt_repair.py moves the declaration to protected: itself.
	friend void forceReplenishUnitsBehaviorDeletingDestructor();
};

void forceReplenishUnitsBehaviorDeletingDestructor()
{
	ReplenishUnitsBehavior value;
}
