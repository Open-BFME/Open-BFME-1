// cl: /DNDEBUG /MD /EHsc
#include <string.h>
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?get@Rva0090BCC0DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?Rva0090BB60Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Load_Animation@Rva0090BD60Proto@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva0090BB70Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?body@Rva0044F360Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?Rva0090BBA0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?releaseSlot@Rva0090BCD0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Rva0090BBB0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bfmeGoURB@BfmeThingURB@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva009EB8A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1024E@BfmeE1024@@QAEXXZ")() throw(...);
extern "C" void __identifier("?value@Rva0090BCB0Constant@@QBEIXZ")() throw(...);
extern "C" void __identifier("?call@Rva0090BB80@@QAEHXZ")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/wwstring.h
class StringClass
{
public:
	StringClass(const char *string);
	~StringClass();
	const StringClass &operator=(const char *string);

private:
	static char *m_EmptyString;
	char *m_Buffer;
	void Get_String(int length, bool is_temp);
};

inline StringClass::StringClass(const char *string)
	: m_Buffer(m_EmptyString)
{
	int len = string ? (int)strlen(string) : 0;
	if (len > 0)
		Get_String(len + 1, false);
	*this = string;
}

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
	virtual ~GenBase009EB7D0();
	virtual void render10() = 0;
	virtual void render11() = 0;
	virtual void render12() = 0;
	virtual void render13() = 0;
	virtual void render14() = 0;
	GenBase009EB7D0();

private:
	char m_pad[0x10];
};

class Rva0090BD60Proto : public GenBase009EB7D0
{
public:
	BFME_TABLE_SLOT( render0, GenBase009EB7D0, "?get@Rva0090BCC0DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( render1, GenBase009EB7D0, "?Rva0090BB60Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render2, GenBase009EB7D0, "?Load_Animation@Rva0090BD60Proto@@UAEXXZ" )
	BFME_TABLE_SLOT( render3, GenBase009EB7D0, "?Rva0090BB70Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render4, GenBase009EB7D0, "?body@Rva0044F360Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( render5, GenBase009EB7D0, "?Rva0090BBA0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render6, GenBase009EB7D0, "?releaseSlot@Rva0090BCD0@@QAEXXZ" )
	BFME_TABLE_SLOT( render7, GenBase009EB7D0, "?Rva0090BBB0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render8, GenBase009EB7D0, "?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ" )
	BFME_TABLE_SLOT( render10, GenBase009EB7D0, "?bfmeGoURB@BfmeThingURB@@QAEHXZ" )
	BFME_TABLE_SLOT( render11, GenBase009EB7D0, "?method@Rva009EB8A0@@QAEXXZ" )
	BFME_TABLE_SLOT( render12, GenBase009EB7D0, "?bfmeGo1024E@BfmeE1024@@QAEXXZ" )
	BFME_TABLE_SLOT( render13, GenBase009EB7D0, "?value@Rva0090BCB0Constant@@QBEIXZ" )
	BFME_TABLE_SLOT( render14, GenBase009EB7D0, "?call@Rva0090BB80@@QAEHXZ" )
	Rva0090BD60Proto(const char *name, int first, int second);

private:
	void *m_ptr;
	StringClass m_name;
	int m_first;
	int m_second;
};

Rva0090BD60Proto::Rva0090BD60Proto(const char *name, int first, int second)
	: m_ptr(0),
	  m_name(name),
	  m_first(first),
	  m_second(second)
{
}
