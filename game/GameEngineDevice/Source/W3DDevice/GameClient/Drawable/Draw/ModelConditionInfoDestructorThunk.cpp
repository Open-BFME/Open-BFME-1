// cl: /DNDEBUG /MD /EHsc /D_STLP_NO_EXCEPTIONS /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#include "ascii_string.h"
#include <memory>
#include <bitset>
#include <vector>
// Open-BFME: ModelConditionInfo has a 0x128-byte BFME layout.  Its callers
// enter through ILT 0x0002306F at retail body RVA 0x0013C3F0; the historical
// ledger row began fourteen bytes late, after the compiler's SEH prologue.

// The final vector pointer is constructed through the allocator proxy in
// STLport _Vector_base; keeping that nested construction preserves EH scheduling.
struct Rva00776330Pointer
{
	Rva00776330Pointer(void *value) : p(value) {}
	void *p;
};
extern "C" void __identifier("?erase@?$vector@UGen_t_00065960_p4cd@@V?$allocator@UGen_t_00065960_p4cd@@@_STL@@@_STL@@QAEPAUGen_t_00065960_p4cd@@PAU3@0@Z")() throw(...);
extern "C" void __identifier("?erase@?$vector@VOpen2Elem7716A0@@V?$allocator@VOpen2Elem7716A0@@@_STL@@@_STL@@QAEPAVOpen2Elem7716A0@@PAV3@0@Z")() throw(...);
extern "C" void __identifier("?clear@?$_List_base@UZ1Elem0013BF00@@V?$allocator@UZ1Elem0013BF00@@@_STL@@@_STL@@QAEXXZ")() throw(...);

struct Gen00252DA0
{
	Gen00252DA0() : m_start(0), m_finish(0), m_end(0) {}
	~Gen00252DA0();
	void rva00774B60Clear()
	{
		union { void (*raw)(); void *(Gen00252DA0::*member)(void *, void *); } fn;
		fn.raw = __identifier("?erase@?$vector@UGen_t_00065960_p4cd@@V?$allocator@UGen_t_00065960_p4cd@@@_STL@@@_STL@@QAEPAUGen_t_00065960_p4cd@@PAU3@0@Z");
		(this->*fn.member)(m_start, m_finish);
	}

	void *m_start;
	void *m_finish;
	Rva00776330Pointer m_end;
};

class Gen_uwm_000134adBodyView {};
extern "C" void __identifier( "??1?$vector@UGen0013C200@@V?$allocator@UGen0013C200@@@_STL@@@_STL@@QAE@XZ" )() throw( ... );

struct Gen_uwm_000134ad
{
	Gen_uwm_000134ad() : m_start(0), m_finish(0), m_end(0) {}
	__declspec( noinline ) ~Gen_uwm_000134ad()
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( Gen_uwm_000134adBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1?$vector@UGen0013C200@@V?$allocator@UGen0013C200@@@_STL@@@_STL@@QAE@XZ" );
		( ( ( Gen_uwm_000134adBodyView * )( void * )this )->*call.member )();
	}
	void rva00774B60Clear()
	{
		union { void (*raw)(); void *(Gen_uwm_000134ad::*member)(void *, void *); } fn;
		fn.raw = __identifier("?erase@?$vector@VOpen2Elem7716A0@@V?$allocator@VOpen2Elem7716A0@@@_STL@@@_STL@@QAEPAVOpen2Elem7716A0@@PAV3@0@Z");
		(this->*fn.member)(m_start, m_finish);
	}

	void *m_start;
	void *m_finish;
	Rva00776330Pointer m_end;
};

struct Gen00776240Field60
{
	Gen00776240Field60() : m_start(0), m_finish(0), m_end(0) {}
	~Gen00776240Field60();
	void *m_start;
	void *m_finish;
	Rva00776330Pointer m_end;
};

extern "C" void __identifier( "?_M_deallocate@?$__node_alloc@$00$0A@@_STL@@CAXPAXI@Z" )(void *node, unsigned int size) throw( ... );
#define Gen0082E5F0 __identifier( "?_M_deallocate@?$__node_alloc@$00$0A@@_STL@@CAXPAXI@Z" )
// Existing address-derived binding: retail directly calls RVA 0x0082E540.
// The vendored __new_alloc::allocate instead inlines global operator new.
extern "C" void * __cdecl __identifier("?_M_allocate@?$__node_alloc@$00$0A@@_STL@@CAPAXI@Z")(unsigned int size) throw(...);
#define Rva0082E540NodeAllocate __identifier("?_M_allocate@?$__node_alloc@$00$0A@@_STL@@CAPAXI@Z")

// RVA 0x00776330 allocates 44 bytes and self-links the first two pointers.
struct Rva00776330Node
{
	Rva00776330Node *next;
	Rva00776330Node *prev;
	char data[0x24];
};
struct BfmeTreeAt9C
{
	BfmeTreeAt9C() : m_header(0)
	{
		Rva00776330Node *node = (Rva00776330Node *)
			Rva0082E540NodeAllocate(sizeof(Rva00776330Node));
		node->next = node;
		node->prev = node;
		m_header = node;
	}
	__forceinline void clear()
	{
		union { void (*symbol)(); void (BfmeTreeAt9C::*member)(); } call;
		call.symbol = &__identifier("?clear@?$_List_base@UZ1Elem0013BF00@@V?$allocator@UZ1Elem0013BF00@@@_STL@@@_STL@@QAEXXZ");
		(this->*call.member)();
	}
	void rva00774B60Clear()
	{
		union { void (*raw)(); void (BfmeTreeAt9C::*member)(); } fn;
		fn.raw = __identifier("?clear@?$_List_base@UZ1Elem0013BF00@@V?$allocator@UZ1Elem0013BF00@@@_STL@@@_STL@@QAEXXZ");
		(this->*fn.member)();
	}
	__forceinline ~BfmeTreeAt9C()
	{
		clear();
		if (m_header != 0) {
			Gen0082E5F0(m_header, 0x2C);
		}
	}
	void *m_header;
};

// The constructor clears ten words before constructing its other members.
struct Rva00776330Words
{
	_STL::bitset<320> words;
};
struct Rva00774B60Turret
{
	unsigned word00, word04, word08, word0C, word10, word14;
	void rva00774B60Reset()
	{
		word00 = 0;
		word04 = 0;
		word08 = 0;
		word0C = 0;
		word10 = 0;
		word14 = 0;
	}
};
// The remaining scalar fields retain offsets until independently named.
struct Rva00774B60Tail
{
	unsigned wordC0, wordC4, wordC8, wordCC, wordD0, wordD4, wordD8;
	unsigned wordDC, wordE0, wordE4;
	float wordE8;
	unsigned char byteEC, byteED, byteEE, byteEF;

};
extern "C" void __identifier("?clear@ModelConditionInfo@@QAEXXZ")() throw(...);
struct ModelConditionInfo
{
public:
	~ModelConditionInfo();
	ModelConditionInfo();
	ModelConditionInfo(const ModelConditionInfo &);
	void clear();

private:
	Rva00776330Words m_at00;
	Gen00252DA0 m_at28;
	AsciiString m_at34;
	unsigned char m_byte38;
	char m_pad39[3];
	AsciiString m_at3C;
	Gen00252DA0 m_at40;
	AsciiString m_names4C[4];
	AsciiString m_names5C[4];
	AsciiString m_names6C[4];
	AsciiString m_names7C[4];
	AsciiString m_names8C[4];
	BfmeTreeAt9C m_at9C;
	Gen_uwm_000134ad m_atA0;
	Gen00776240Field60 m_atAC;
	unsigned short m_wordB8;
	char m_padBA[2];
	AsciiString m_atBC;
	Rva00774B60Tail m_atC0;
	Rva00774B60Turret m_turrets[2];
	unsigned m_word120;
	unsigned char m_byte124;
	char m_pad125[3];
};

ModelConditionInfo::~ModelConditionInfo()
{
}

// Zero Hour's inline constructor calls clear(). BFME's corresponding call
// enters ILT 0x0003AB11 -> RVA 0x00774B60 (thiscall, no stack arguments).
ModelConditionInfo::ModelConditionInfo()
{
	union {
		void (*raw)();
		void (ModelConditionInfo::*member)();
	} fn;
	fn.raw = __identifier("?clear@ModelConditionInfo@@QAEXXZ");
	(this->*fn.member)();
}

// ZH ModelConditionInfo::clear is the constructor's sole body call.
// BFME also clears its additional model-condition fields and fifth string array.
void ModelConditionInfo::clear()
{
	m_at00.words.reset();
	m_at28.rva00774B60Clear();
	m_at34.clear();
	m_at40.rva00774B60Clear();
	m_at9C.rva00774B60Clear();
	m_atA0.rva00774B60Clear();
	m_at3C.clear();
	m_byte38 = 0;
	for (int i = 0; i < 4; ++i) {
		m_names4C[i].clear();
		m_names5C[i].clear();
		m_names6C[i].clear();
		m_names7C[i].clear();
		m_names8C[i].clear();
	}
	for (int i = 0; i < 2; ++i)
		m_turrets[i].rva00774B60Reset();
	m_byte124 = 0;
	m_atBC.clear();
	m_wordB8 = 0;
	m_atC0.wordC0 = 0;
	m_atC0.wordC4 = 0;
	m_atC0.wordC8 = 0;
	m_atC0.wordCC = 0;
	m_atC0.wordD0 = 0;
	m_atC0.wordD4 = 0;
	m_atC0.wordDC = 0;
	m_atC0.wordE0 = 0;
	m_atC0.wordE4 = 0;
	m_atC0.byteEC = 0;
	m_atC0.byteED = 0;
	m_atC0.wordD8 = 255;
	m_atC0.wordE8 = 20.0f;
	m_atC0.byteEE = 1;
}

// Existing ILT bindings; typed ABIs and native STLport specialization are
// documented in identity_evidence/0x0077C000-vector.md.
extern void j_00039676();
extern void j_00043937();
extern void j_0000cf04();
namespace _STL {
template<>
__forceinline void _Construct(ModelConditionInfo *destination, const ModelConditionInfo &value)
{
	union { void (*raw)(); void (*typed)(ModelConditionInfo *, const ModelConditionInfo &); } call;
	call.raw = j_00039676;
	call.typed(destination, value);
}
template<>
__forceinline void vector<ModelConditionInfo>::_M_clear()
{
	union { void (*raw)(); void (vector<ModelConditionInfo>::*typed)(); } call;
	call.raw = j_0000cf04;
	(this->*call.typed)();
}
}

namespace _STL {
// Native _vector.h algorithm, with retail's outlined suffix-copy call.
template<>
void vector<ModelConditionInfo>::_M_insert_overflow(pointer position,
	const ModelConditionInfo &value, const __false_type &, size_type fillLength, bool atEnd)
{
	const size_type oldSize = size();
	const size_type newSize = oldSize + (max)(oldSize, fillLength);
	pointer newStart = this->_M_end_of_storage.allocate(newSize);
	pointer newFinish = newStart;
	newFinish = __uninitialized_copy(this->_M_start, position, newStart, __false_type());
	if (fillLength == 1) {
		_Construct(newFinish, value);
		++newFinish;
	} else {
		newFinish = __uninitialized_fill_n(newFinish, fillLength, value, __false_type());
	}
	if (!atEnd) {
		// The empty dispatch tag has no value to initialize.
		__false_type tag;
		union { void (*raw)(); ModelConditionInfo *(*typed)(ModelConditionInfo *, ModelConditionInfo *, ModelConditionInfo *, const __false_type &); } call;
		call.raw = j_00043937;
		newFinish = call.typed(position, this->_M_finish, newFinish, tag);
	}
	_M_clear();
	_M_set(newStart, newFinish, newStart + newSize);
}
}

void ModelConditionInfoVectorInsertOverflowAnchor(
	_STL::vector<ModelConditionInfo> &items, const ModelConditionInfo &value)
{
	items.insert(items.begin(), value);
}
