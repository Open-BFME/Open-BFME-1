// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS

// Open-BFME5: STLport vector<W3DRopeDraw::SegInfo> reallocating insert, retail
// 0x0075A330, 271 bytes. The name sat on the 5-byte incremental-link thunk at
// 0x0000AE93 and the body it jumps to carried only a machine byte-dump row.
//
// The address settles which of the five names sharing that thunk owns the body:
// vector<SegInfo>::erase is at 0x0075A280 and vector<SegInfo>::clear at
// 0x0075A300, both already matched out of W3DRopeDraw.cpp, and this body is the
// next one along. The other four names on the thunk are identical-code aliases
// and keep their thunk rows.
//
// The element is 16 bytes and trivially copied, so the size arithmetic shifts
// the byte distance by four and the single-element insert opens into four dword
// moves. The bulk phases stay out of line -- __uninitialized_copy through the
// ILT at 0x00017765 and __uninitialized_fill_n through the ILT at 0x00042334 --
// and both take a trailing dispatch tag. Retail hands that empty tag the
// address of its own trailing bool argument rather than spending a frame slot
// on it, which is the only way the function comes out with one local dword
// instead of two.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DRopeDraw.h
class W3DRopeDraw
{
public:
	// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DRopeDraw.h
	struct SegInfo
	{
		unsigned char m_data[16];
	};
};

inline void *__cdecl operator new(unsigned int, void *where)
{
	return where;
}

namespace _STL
{
// The node allocator's pool entry points are private STLport members
// (_STL::__node_alloc<true, 0>::_M_allocate at 0x0082E540, _M_deallocate at
// 0x0082E5F0); these TU-local helpers reach them under their real names.
template <bool __threads, int __inst> class __node_alloc;
static void *vectorSmallAllocate(unsigned int bytes);
static void vectorSmallDeallocate(void *block, unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void *vectorSmallAllocate(unsigned int);
	friend void vectorSmallDeallocate(void *, unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
	static void __cdecl _M_deallocate(void *__p, unsigned int __n);
};
static inline void *vectorLargeAllocate(unsigned int bytes) { return ::operator new(bytes); }
static inline void *vectorSmallAllocate(unsigned int bytes) { return __node_alloc<true, 0>::_M_allocate(bytes); }
static inline void vectorLargeDeallocate(void *block) { ::operator delete(block); }
static inline void vectorSmallDeallocate(void *block, unsigned int bytes) { __node_alloc<true, 0>::_M_deallocate(block, bytes); }

struct __false_type
{
};

template <class Type>
class allocator
{
};

// Both reach retail's shared 16-byte-element helpers through their link thunks;
// naming them apart from the _STL spellings keeps those names on their real
// bodies at 0x00759FB0 and 0x0075A000.
extern "C" W3DRopeDraw::SegInfo * __cdecl __identifier("??$__uninitialized_copy@PBV?$BitFlags@$0HF@@@PAV1@@_STL@@YAPAV?$BitFlags@$0HF@@@PBV1@0PAV1@ABU__false_type@0@@Z")(
	const W3DRopeDraw::SegInfo *first, const W3DRopeDraw::SegInfo *last,
	W3DRopeDraw::SegInfo *result, const __false_type &) throw(...);
#define BfmeSegInfoUninitializedCopy __identifier("??$__uninitialized_copy@PBV?$BitFlags@$0HF@@@PAV1@@_STL@@YAPAV?$BitFlags@$0HF@@@PBV1@0PAV1@ABU__false_type@0@@Z")

extern "C" void __identifier( "??$__uninitialized_fill_n@PAUSegInfo@W3DRopeDraw@@IU12@@_STL@@YAPAUSegInfo@W3DRopeDraw@@PAU12@IABU12@ABU__false_type@0@@Z" )() throw( ... );
__forceinline W3DRopeDraw::SegInfo * BfmeSegInfoUninitializedFillN( W3DRopeDraw::SegInfo * result, unsigned int count, const W3DRopeDraw::SegInfo & value, const __false_type & a3 )
{
	union { void (*symbol)(); W3DRopeDraw::SegInfo * (__cdecl *function)( W3DRopeDraw::SegInfo *, unsigned int, const W3DRopeDraw::SegInfo &, const __false_type & ); } call;
	call.symbol = &__identifier( "??$__uninitialized_fill_n@PAUSegInfo@W3DRopeDraw@@IU12@@_STL@@YAPAUSegInfo@W3DRopeDraw@@PAU12@IABU12@ABU__false_type@0@@Z" );
	return call.function( result, count, value, a3 );
}

template <class Type, class Allocator>
class vector
{
protected:
	void _M_insert_overflow(Type *position, const Type &value,
		const __false_type &, unsigned int fillLength, bool atEnd);

	Type *_M_start;
	Type *_M_finish;
	Type *_M_end_of_storage;
};

template <class Type, class Allocator>
void vector<Type, Allocator>::_M_insert_overflow(
	Type *position, const Type &value, const __false_type &,
	unsigned int fillLength, bool atEnd)
{
	unsigned int oldSize = (unsigned int)(_M_finish - _M_start);
	const unsigned int &growth = oldSize < fillLength ? fillLength : oldSize;
	unsigned int length = growth + oldSize;

	Type *newStart;
	if (length)
	{
		unsigned int bytes = length * sizeof(Type);
		if (bytes > 128)
			newStart = (Type *)vectorLargeAllocate(bytes);
		else
			newStart = (Type *)vectorSmallAllocate(bytes);
	}
	else
	{
		newStart = 0;
	}

	Type *newFinish = BfmeSegInfoUninitializedCopy(_M_start, position, newStart,
		reinterpret_cast<const __false_type &>(atEnd));

	if (fillLength == 1)
	{
		new (newFinish) Type(value);
		++newFinish;
	}
	else
	{
		newFinish = BfmeSegInfoUninitializedFillN(newFinish, fillLength, value,
			reinterpret_cast<const __false_type &>(atEnd));
	}

	if (!atEnd)
		newFinish = BfmeSegInfoUninitializedCopy(position, _M_finish, newFinish,
			reinterpret_cast<const __false_type &>(atEnd));

	if (_M_start)
	{
		unsigned int bytes = (unsigned int)(_M_end_of_storage - _M_start) * sizeof(Type);
		if (bytes > 128)
			vectorLargeDeallocate(_M_start);
		else
			vectorSmallDeallocate(_M_start, bytes);
	}

	_M_start = newStart;
	_M_finish = newFinish;
	_M_end_of_storage = newStart + length;
}

template class vector<W3DRopeDraw::SegInfo, allocator<W3DRopeDraw::SegInfo> >;
}
