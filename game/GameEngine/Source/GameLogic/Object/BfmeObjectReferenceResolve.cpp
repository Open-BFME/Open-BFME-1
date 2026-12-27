// cl: /DNDEBUG /MD /EHsc

class Object;

struct BfmeObjectIdValue
{
	int m_id;
};

struct BfmeObjectIdSlot
{
	BfmeObjectIdValue *m_value;
};

extern "C" void __identifier("?getAllIDs@AIGroup@@QBEABV?$vector@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@XZ")() throw(...);
class BfmeObjectReference
{
public:
	__forceinline BfmeObjectIdSlot *getObjectIdSlot()
	{
		union { void (*symbol)(); BfmeObjectIdSlot * (BfmeObjectReference::*member)(); } call;
		call.symbol = &__identifier("?getAllIDs@AIGroup@@QBEABV?$vector@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@XZ");
		return (this->*call.member)();
	}
// Nothing defines this name; its pin is the ILT ?j_00017436@@YAXXZ
// (gen-thunk thunks_010.cpp; target 0x00554ad0), so bind it there.

	Object *resolve();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	Object *findObjectByID(int id);
};

extern GameLogic *TheGameLogic;

Object *BfmeObjectReference::resolve()
{
	if (this != 0) {
		BfmeObjectIdSlot *slot = getObjectIdSlot();
		return TheGameLogic->findObjectByID(slot->m_value->m_id);
	}
	return 0;
}
