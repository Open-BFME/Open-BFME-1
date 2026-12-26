// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for TurretStateMachine, 0x0018CF30.
// Slot zero of the vtable the matched constructor (0x0018DB60) installs. Zero
// Hour's pool glue makes this destructor protected; retail's thunk order confirms
// the public spelling and contradicts the protected one.
// Evidence: targets/game/reverse/identity_evidence/0018c2d0-turretstatemachine-dtor.md

class TurretStateMachine
{
public:
	virtual ~TurretStateMachine();
};

void forceTurretStateMachineDeletingDestructor()
{
	TurretStateMachine value;
}
