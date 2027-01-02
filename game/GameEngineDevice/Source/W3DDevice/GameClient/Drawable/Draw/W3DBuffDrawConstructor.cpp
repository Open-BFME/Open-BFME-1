// cl: /DNDEBUG /MD /EHsc

// W3DBuffDraw's constructor, retail 0x00750240.
//
// One vftable store and one byte: DrawModule's constructor is out of line and
// leaves +0x00 to the most derived class, and the flag the derived class adds
// lands at +0x0C - immediately after DrawModule's vftable pointer and its eight
// bytes of state. Nothing else about either class is claimed here.

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/DrawModule.h
class __declspec(novtable) DrawModule
{
public:
	DrawModule( Thing *thing, const ModuleData *moduleData );

	virtual ~DrawModule();

private:
	unsigned char m_data[8];
public:
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
	virtual void tableSlot17() = 0;
	virtual void tableSlot18() = 0;
	virtual void tableSlot19() = 0;
	virtual void tableSlot20() = 0;
	virtual void tableSlot21() = 0;
	virtual void tableSlot22() = 0;
	virtual void tableSlot23() = 0;
	virtual void tableSlot24() = 0;
	virtual void tableSlot25() = 0;
	virtual void tableSlot26() = 0;
	virtual void tableSlot27() = 0;
	virtual void tableSlot28() = 0;
	virtual void tableSlot29() = 0;
	virtual void tableSlot30() = 0;
	virtual void tableSlot31() = 0;
	virtual void tableSlot32() = 0;
	virtual void tableSlot33() = 0;
	virtual void tableSlot34() = 0;
	virtual void tableSlot35() = 0;
	virtual void tableSlot36() = 0;
	virtual void tableSlot37() = 0;
	virtual void tableSlot38() = 0;
	virtual void tableSlot39() = 0;
	virtual void tableSlot40() = 0;
	virtual void tableSlot41() = 0;
	virtual void tableSlot42() = 0;
	virtual void tableSlot43() = 0;
	virtual void tableSlot44() = 0;
	virtual void tableSlot45() = 0;
	virtual void tableSlot46() = 0;
	virtual void tableSlot47() = 0;
	virtual void tableSlot48() = 0;
	virtual void tableSlot49() = 0;
	virtual void tableSlot50() = 0;
	virtual void tableSlot51() = 0;
	virtual void tableSlot52() = 0;
	virtual void tableSlot53() = 0;
	virtual void tableSlot54() = 0;
	virtual void tableSlot55() = 0;
	virtual void tableSlot56() = 0;
	virtual void tableSlot57() = 0;
	virtual void tableSlot58() = 0;
};

class W3DBuffDraw : public DrawModule
{
public:
protected:
	virtual ~W3DBuffDraw();
public:
	W3DBuffDraw( Thing *thing, const ModuleData *moduleData );

private:
	bool m_unmodelled_0C;			// +0x0C
public:
	// The deleting destructor supplies these slots.
	virtual void tableSlot01();
	virtual void tableSlot02();
	virtual void tableSlot03();
	virtual void tableSlot04();
	virtual void tableSlot05();
	virtual void tableSlot06();
	virtual void tableSlot07();
	virtual void tableSlot08();
	virtual void tableSlot09();
	virtual void tableSlot10();
	virtual void tableSlot11();
	virtual void tableSlot12();
	virtual void tableSlot13();
	virtual void tableSlot14();
	virtual void tableSlot15();
	virtual void tableSlot16();
	virtual void tableSlot17();
	virtual void tableSlot18();
	virtual void tableSlot19();
	virtual void tableSlot20();
	virtual void tableSlot21();
	virtual void tableSlot22();
	virtual void tableSlot23();
	virtual void tableSlot24();
	virtual void tableSlot25();
	virtual void tableSlot26();
	virtual void tableSlot27();
	virtual void tableSlot28();
	virtual void tableSlot29();
	virtual void tableSlot30();
	virtual void tableSlot31();
	virtual void tableSlot32();
	virtual void tableSlot33();
	virtual void tableSlot34();
	virtual void tableSlot35();
	virtual void tableSlot36();
	virtual void tableSlot37();
	virtual void tableSlot38();
	virtual void tableSlot39();
	virtual void tableSlot40();
	virtual void tableSlot41();
	virtual void tableSlot42();
	virtual void tableSlot43();
	virtual void tableSlot44();
	virtual void tableSlot45();
	virtual void tableSlot46();
	virtual void tableSlot47();
	virtual void tableSlot48();
	virtual void tableSlot49();
	virtual void tableSlot50();
	virtual void tableSlot51();
	virtual void tableSlot52();
	virtual void tableSlot53();
	virtual void tableSlot54();
	virtual void tableSlot55();
	virtual void tableSlot56();
	virtual void tableSlot57();
	virtual void tableSlot58();
};

W3DBuffDraw::W3DBuffDraw( Thing *thing, const ModuleData *moduleData )
	: DrawModule( thing, moduleData ), m_unmodelled_0C( false )
{
}
