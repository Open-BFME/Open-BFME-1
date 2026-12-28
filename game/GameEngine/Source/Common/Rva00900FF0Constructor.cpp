// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// The constructor at retail RVA 0x009002C0 initializes the render object
// whose destructor uses the vtable at 0x01139068.

#include <string.h>
#include <vector>
#include "../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?get@Rva008FEC20DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?Rva008FE870Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008FE880Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008FFF40@Rva00900FF0@@UAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva0044F360Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?Rva008FE8A0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008FE8B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?releaseSlot@Rva008FEC30@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bfmeGoURB@BfmeThingURB@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva009EB8A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1024E@BfmeE1024@@QAEXXZ")() throw(...);
extern "C" void __identifier("?value@Rva00900490Constant@@QBEIXZ")() throw(...);
extern "C" void __identifier("?get@Rva008FE890@@QAEHXZ")() throw(...);
extern "C" void __identifier("?bfmeGoER@BfmeThingER@@QAEPAVBfmeMadeER@@XZ")() throw(...);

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
	virtual void render15() = 0;
	GenBase009EB7D0();

private:
	char m_pad[0x10];
};

class Rva00900FF0InnerVector
{
public:
	Rva00900FF0InnerVector(int allocator);
	Rva00900FF0InnerVector(const Rva00900FF0InnerVector &source);

	char *m_start;
	char *m_finish;
	char *m_endOfStorage;
};

extern "C" void __identifier("??1?$vector@UBfmeDtorMemberBElement@@V?$allocator@UBfmeDtorMemberBElement@@@_STL@@@_STL@@QAE@XZ")() throw(...);
#define j_0000b109 __identifier("??1?$vector@UBfmeDtorMemberBElement@@V?$allocator@UBfmeDtorMemberBElement@@@_STL@@@_STL@@QAE@XZ")
class Rva00900FF0VecOfVec;
static __forceinline void destroyVec009002C0(Rva00900FF0VecOfVec &value);
class Rva00900FF0VecOfVec
{
public:
	Rva00900FF0VecOfVec(int allocator);
	Rva00900FF0VecOfVec(const Rva00900FF0VecOfVec &source);
	~Rva00900FF0VecOfVec() { destroyVec009002C0(*this); }

	char *m_start;
	char *m_finish;
	char *m_endOfStorage;
};
static __forceinline void destroyVec009002C0(Rva00900FF0VecOfVec &value)
{
	typedef void (Rva00900FF0VecOfVec::*Operation)();
	union { void *address; Operation method; } call;
	call.address = reinterpret_cast<void *>(j_0000b109);
	(value.*call.method)();
}

class Gen_ve_001f9520
{
};

typedef _STL::vector<Gen_ve_001f9520 *> Rva00900FF0SourceVector;
typedef _STL::vector<Gen_ve_001f9520 *> Rva00900FF0VectorHolder;

class Rva00900FF0 : public GenBase009EB7D0
{
public:
    Rva00900FF0(
        const char *first,
        const char *second,
        int field64,
        int field68,
        Rva00900FF0VecOfVec vec40,
        Rva00900FF0VecOfVec vec4c,
        Rva00900FF0SourceVector source);
    virtual ~Rva00900FF0();
    BFME_TABLE_SLOT( render0, GenBase009EB7D0, "?get@Rva008FEC20DwordField@@QBEHXZ" )
    BFME_TABLE_SLOT( render1, GenBase009EB7D0, "?Rva008FE870Noop@@YAXXZ" )
    BFME_TABLE_SLOT( render2, GenBase009EB7D0, "?Rva008FE880Noop@@YAXXZ" )
    BFME_TABLE_SLOT( render3, GenBase009EB7D0, "?Rva008FFF40@Rva00900FF0@@UAEXXZ" )
    BFME_TABLE_SLOT( render4, GenBase009EB7D0, "?body@Rva0044F360Body@@QAEXH@Z" )
    BFME_TABLE_SLOT( render5, GenBase009EB7D0, "?Rva008FE8A0Noop@@YAXXZ" )
    BFME_TABLE_SLOT( render6, GenBase009EB7D0, "?Rva008FE8B0Noop@@YAXXZ" )
    BFME_TABLE_SLOT( render7, GenBase009EB7D0, "?releaseSlot@Rva008FEC30@@QAEXXZ" )
    BFME_TABLE_SLOT( render8, GenBase009EB7D0, "?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ" )
    BFME_TABLE_SLOT( render10, GenBase009EB7D0, "?bfmeGoURB@BfmeThingURB@@QAEHXZ" )
    BFME_TABLE_SLOT( render11, GenBase009EB7D0, "?method@Rva009EB8A0@@QAEXXZ" )
    BFME_TABLE_SLOT( render12, GenBase009EB7D0, "?bfmeGo1024E@BfmeE1024@@QAEXXZ" )
    BFME_TABLE_SLOT( render13, GenBase009EB7D0, "?value@Rva00900490Constant@@QBEIXZ" )
    BFME_TABLE_SLOT( render14, GenBase009EB7D0, "?get@Rva008FE890@@QAEHXZ" )
    BFME_TABLE_SLOT( render15, GenBase009EB7D0, "?bfmeGoER@BfmeThingER@@QAEPAVBfmeMadeER@@XZ" )

private:
	StringClass m_str14;
	StringClass m_str18;
	Rva00900FF0VecOfVec m_vec1c;
	Rva00900FF0VecOfVec m_vec28;
	Rva00900FF0VecOfVec m_vec34;
	Rva00900FF0VecOfVec m_vec40;
    Rva00900FF0VecOfVec m_vec4c;
	Rva00900FF0VectorHolder m_vector58;
    int m_field64;
    int m_field68;
    int m_field6c;
    void *m_countedPtr70;
};

Rva00900FF0::Rva00900FF0(
    const char *first,
    const char *second,
    int field64,
    int field68,
    Rva00900FF0VecOfVec vec40,
    Rva00900FF0VecOfVec vec4c,
    Rva00900FF0SourceVector source)
    : GenBase009EB7D0(),
      m_str14(first),
      m_str18(second),
      m_vec1c(0),
      m_vec28(0),
      m_vec34(0),
      m_vec40(vec40),
      m_vec4c(vec4c),
      m_vector58(source),
      m_field64(field64),
      m_field68(field68),
      m_field6c(0),
      m_countedPtr70(0)
{
}
