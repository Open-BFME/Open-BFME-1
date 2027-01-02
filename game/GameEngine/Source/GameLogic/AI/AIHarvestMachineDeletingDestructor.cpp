// cl: /DNDEBUG /MD /EHsc
//
// AIHarvestMachine is allocated through the state-machine pool-glue path,
// which gives it a protected virtual destructor. Its exact constructor at
// 0x0015FE90 installs vtable 0x01096650; slot-zero ILT 0x00014EC5 reaches
// wrapper 0x0015FA60, which calls complete-dtor ILT 0x000289FC.

class AIHarvestMachine
{
protected:
	virtual ~AIHarvestMachine();

private:
	friend void forceAIHarvestMachineDeletingDestructor();
public:
	// AIHarvestMachine.cpp supplies these entries of 0x01096650.
	virtual void stateMachineSlot01();
	virtual void stateMachineSlot02();
	virtual void stateMachineSlot03();
	virtual void stateMachineSlot04();
	virtual void stateMachineSlot05();
	virtual void stateMachineSlot06();
	virtual void stateMachineSlot07();
	virtual void stateMachineSlot08();
	virtual void stateMachineSlot09();
	virtual void stateMachineSlot10();
	virtual void stateMachineSlot11();
	virtual void stateMachineSlot12();
	virtual void stateMachineSlot13();
	virtual void stateMachineSlot14();
	virtual void stateMachineSlot15();
};

void forceAIHarvestMachineDeletingDestructor()
{
	AIHarvestMachine value;
}
