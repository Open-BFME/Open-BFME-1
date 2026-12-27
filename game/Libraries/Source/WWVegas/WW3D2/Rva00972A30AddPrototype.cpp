// cl: /DNDEBUG /MD /EHsc

void * __cdecl operator new(unsigned int);
void Add_Prototype(void *prototype);

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?name@Rva009728A0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva009728B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva009728C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva009728D0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?body@Rva0044F360Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?Rva009728E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva009728F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00972900Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_00972930@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeGoURB@BfmeThingURB@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva009EB8A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1024E@BfmeE1024@@QAEXXZ")() throw(...);
extern "C" void __identifier("?value@Rva00972910Constant@@QBEIXZ")() throw(...);
extern "C" void __identifier("?parseNoLogOrCrash@@YAHQAPADH@Z")() throw(...);
extern "C" void __identifier("?bfmeCreateXZ@@YAPAVBfmeThingXZ@@XZ")() throw(...);

class GenBase009EB7D0
{
public:
	BFME_TABLE_BASE
	virtual void render0() = 0;
	virtual void render1() = 0;
	virtual void render2() = 0;
	virtual void render3() = 0;
	virtual void render4() = 0;
	virtual void render5() = 0;
	virtual void render6() = 0;
	virtual void render7() = 0;
	virtual void render8() = 0;
	virtual void render9() = 0;
	virtual void render10() = 0;
	virtual void render11() = 0;
	virtual void render12() = 0;
	virtual void render13() = 0;
	virtual void render14() = 0;
	virtual void render15() = 0;
	GenBase009EB7D0();

private:
	char m_pad[0x10];
};

class Rva00972880 : public GenBase009EB7D0
{
public:
	BFME_TABLE_SLOT( render0, GenBase009EB7D0, "?name@Rva009728A0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( render1, GenBase009EB7D0, "?Rva009728B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render2, GenBase009EB7D0, "?Rva009728C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render3, GenBase009EB7D0, "?Rva009728D0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render4, GenBase009EB7D0, "?body@Rva0044F360Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( render5, GenBase009EB7D0, "?Rva009728E0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render6, GenBase009EB7D0, "?Rva009728F0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render7, GenBase009EB7D0, "?Rva00972900Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render8, GenBase009EB7D0, "?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ" )
	BFME_TABLE_SLOT( render9, GenBase009EB7D0, "??_GGen_dtor_00972930@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( render10, GenBase009EB7D0, "?bfmeGoURB@BfmeThingURB@@QAEHXZ" )
	BFME_TABLE_SLOT( render11, GenBase009EB7D0, "?method@Rva009EB8A0@@QAEXXZ" )
	BFME_TABLE_SLOT( render12, GenBase009EB7D0, "?bfmeGo1024E@BfmeE1024@@QAEXXZ" )
	BFME_TABLE_SLOT( render13, GenBase009EB7D0, "?value@Rva00972910Constant@@QBEIXZ" )
	BFME_TABLE_SLOT( render14, GenBase009EB7D0, "?parseNoLogOrCrash@@YAHQAPADH@Z" )
	BFME_TABLE_SLOT( render15, GenBase009EB7D0, "?bfmeCreateXZ@@YAPAVBfmeThingXZ@@XZ" )
	Rva00972880() {}
};

void Create_Rva00972880_Prototype()
{
	Rva00972880 *prototype = new Rva00972880;
	Add_Prototype(prototype);
}
