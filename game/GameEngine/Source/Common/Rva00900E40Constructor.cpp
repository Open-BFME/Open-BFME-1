// cl: /Igame/Libraries/Source/WWVegas/WWLib /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// The 0x00900E40 body is the alternate Rva00900FF0 constructor shape.  Its
// vtable, member offsets, and call-site stack layout are witnessed by the
// adjacent constructor/destructor and by d_00901b00.

#include <string.h>
#include <vector>

#include "wwstring.h"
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

extern "C" void __identifier("??1?$vector@UBfmeDtorMemberBElement@@V?$allocator@UBfmeDtorMemberBElement@@@_STL@@@_STL@@QAE@XZ")() throw(...);
#define j_0000b109 __identifier("??1?$vector@UBfmeDtorMemberBElement@@V?$allocator@UBfmeDtorMemberBElement@@@_STL@@@_STL@@QAE@XZ")
class Rva00900FF0VecOfVec;
static __forceinline void destroyVec00900E40(Rva00900FF0VecOfVec &value);
class Rva00900FF0VecOfVec
{
public:
	Rva00900FF0VecOfVec(int allocator);
	Rva00900FF0VecOfVec(const Rva00900FF0VecOfVec &source);
	~Rva00900FF0VecOfVec() { destroyVec00900E40(*this); }

	char *m_start;
	char *m_finish;
	char *m_endOfStorage;
};
static __forceinline void destroyVec00900E40(Rva00900FF0VecOfVec &value)
{
	typedef void (Rva00900FF0VecOfVec::*Operation)();
	union { void *address; Operation method; } call;
	call.address = reinterpret_cast<void *>(j_0000b109);
	(value.*call.method)();
}


#include "../../../Libraries/Include/Lib/ICoord2D.h"

typedef _STL::vector<ICoord2D> Rva00900E40InnerVector;
typedef _STL::vector<Rva00900E40InnerVector> Rva00900E40VecOfVec;

struct Rva00900E40Elem4
{
	char m_bytes[4];
};

// Retail calls the CRT memmove import (IAT slot VA 0x0135945C,
// __imp__BfmeMemMove), as the matched Bfme5 clear units do.
extern "C" __declspec(dllimport) void *__cdecl memmove(void *destination, const void *source, unsigned int bytes);

inline Rva00900E40Elem4 *Rva00900E40CopyRange(
	Rva00900E40Elem4 *destination,
	Rva00900E40Elem4 *first,
	Rva00900E40Elem4 *last)
{
	if (first == last)
		return destination;

	unsigned int bytes = (char *)last - (char *)first;
	return (Rva00900E40Elem4 *)((char *)memmove(destination, first, bytes) + bytes);
}

struct Rva00900E40VectorHolder
{
	Rva00900E40VectorHolder()
		: m_start(0), m_finish(0), m_endOfStorage(0)
	{
	}

	void clear(void)
	{
		m_finish = Rva00900E40CopyRange(m_start, m_finish, m_finish);
	}

	~Rva00900E40VectorHolder()
	{
		Rva00900E40Elem4 *start = m_start;
		if (start)
		{
			unsigned int bytes = (m_endOfStorage - start) * sizeof(Rva00900E40Elem4);
			_STL::__node_alloc<true, 0>::deallocate(start, bytes);
		}
	}

	Rva00900E40Elem4 *m_start;
	Rva00900E40Elem4 *m_finish;
	Rva00900E40Elem4 *m_endOfStorage;
};

class Rva00900FF0 : public GenBase009EB7D0
{
public:
	Rva00900FF0(
		const char *first,
		const char *second,
		int field64,
		int field68,
		Rva00900FF0VecOfVec vec1,
		Rva00900FF0VecOfVec vec2,
		Rva00900FF0VecOfVec vec3,
		int field6c);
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
	Rva00900E40VecOfVec m_vec40;
	Rva00900E40VecOfVec m_vec4c;
	Rva00900E40VectorHolder m_vector58;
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
	Rva00900FF0VecOfVec vec1,
	Rva00900FF0VecOfVec vec2,
	Rva00900FF0VecOfVec vec3,
	int field6c)
	: GenBase009EB7D0(),
	  m_str14(first),
	  m_str18(second),
	  m_vec1c(vec1),
	  m_vec28(vec2),
	  m_vec34(vec3),
	  m_vec40(),
	  m_vec4c(),
	  m_vector58(),
	  m_field64(field64),
	  m_field68(field68),
	  m_field6c(field6c),
	  m_countedPtr70(0)
{
	m_vec40.clear();
	m_vec4c.clear();
	m_vector58.clear();
}
