// Twenty-one bodies at the two OUTERMOST layers of an introsort: thirteen
// drivers and eight of the final-insertion passes they hand off to.  Seven of
// the eight are called directly by a driver in this same file, which is why
// they share a translation unit.
//
// WHAT THE BYTES SHOW -- the driver (74 bytes, thirteen copies).
//
//   if ( first != last )
//   {
//       // k = floor(log2(last - first)), spelled as the SGI __lg loop:
//       // for ( k = 0; n != 1; n >>= 1 ) ++k;
//       introsortLoop( first, last, (T *)0, k * 2, comp );
//       finalInsertionSort( first, last, comp );
//   }
//
// Both calls are cdecl and the frame is cleaned ONCE for both (add esp,0x20 =
// 5 + 3 dwords), so neither callee pops.  The third argument to the first
// callee is a literal zero pushed between `last` and the depth -- a null type
// tag, exactly where SGI's `__introsort_loop` takes its `_Tp*`.  `comp` is the
// driver's THIRD parameter, read once into ebx and pushed to both callees.
//
// WHAT THE BYTES SHOW -- the final-insertion pass (72 bytes, eight copies).
//
//   if ( last - first > 16 )
//   {
//       insertionSort( first, first + 16, comp );
//       unguardedInsertionSort( first + 16, last, (T *)0, comp );
//   }
//   else
//       insertionSort( first, last, comp );
//
// The SAME callee is reached from both arms (identical REL32 target at two call
// sites), so the two arms are one function called twice, not two functions --
// that is SGI's `__insertion_sort`, and 16 is its `__stl_threshold`.  The
// second callee again takes a null type tag in third position.  `and ecx,-4`
// before `cmp ecx,0x40` is the compiler's rounding for a signed
// element-difference compared against 16; it is not a byte count in the source.
//
// AXES.  The driver has THREE: the introsort callee, the final-insertion
// callee, and one displacement byte that is the element width -- `sar eax,2`,
// `sar eax,3`, `sar eax,4` for four-, eight- and sixteen-byte elements.
// Thirteen rows, thirteen distinct introsort targets, thirteen distinct
// final-insertion targets: no callee is reused at a second width, so the width
// axis is not absorbing a callee that would otherwise repeat.  The
// final-insertion pass has TWO axes, both callees, and no width axis at all --
// all eight are four-byte, `lea esi,[eax+0x40]` in every copy.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address.  Callee
// pins are address-derived and additive; each target was read from the REL32 at
// its call site and followed through its ILT thunk where one was in the way.
//
// A NOTE ON THE SEVEN OVERLAPS.  Seven of the eight final-insertion passes are
// the exact target a driver in this file calls.  They are still reached through
// a separate address-derived DECLARATION rather than by naming the definition
// next to them: pointed at the local definition, MSVC inlines the callee and
// the driver grows from 74 bytes to 111.  Retail's `call` says it did not.
//
// WHAT THE BYTES CANNOT DECIDE.  The element TYPE, beyond its width -- the
// drivers never dereference it.  The comparator, beyond being one dword passed
// by value and never invoked here; a single stand-in struct is used for all
// twenty-one, since nothing distinguishes them.  What the null type-tag
// arguments actually are is unobservable past their position and count.

class BfmeRecAT
{
public:
	int m_bfmeHead[12];
	int m_bfmeRank;
	char m_bfmePad[5];
	char m_bfmeFlag;
};

class BfmeCompAT
{
public:
	bool operator()(const BfmeRecAT *left, const BfmeRecAT *right) const
	{
		if (left->m_bfmeRank > right->m_bfmeRank)
			return true;
		if (left->m_bfmeRank < right->m_bfmeRank)
			return false;
		return left->m_bfmeFlag < right->m_bfmeFlag;
	}

	int m_bfmeState;
};

extern "C" __declspec(dllimport) void * __cdecl memmove(void *destination,
	const void *source, unsigned int bytes);

void __cdecl bfmeUnguardedInsertAT(BfmeRecAT **last, BfmeRecAT *value,
	BfmeCompAT comp);

struct Q3SortItem003CDC60
{
	char m_pad30[ 0x30 ];
	int m_key;
	char m_pad34[ 5 ];
	char m_tie;
};

struct Q3SortElem4
{
	Q3SortItem003CDC60 *m_item;
};

struct Q3SortElem8  { int m_a; float m_b; };

struct Q3SortCompare
{
	void *m_state;
	bool operator()( Q3SortElem4 a, Q3SortElem4 b ) const
	{
		int a_key = a.m_item->m_key;
		int b_key = b.m_item->m_key;
		if( b_key > a_key )
			return true;
		if( b_key < a_key )
			return false;
		char a_tie = a.m_item->m_tie;
		char b_tie = b.m_item->m_tie;
		return b_tie < a_tie;
	}
	bool operator()( const Q3SortElem8 &left, const Q3SortElem8 &right ) const
	{
		return left.m_b < right.m_b;
	}
};
struct Q3SortElem16 { int m_a, m_b, m_c, m_d; };

inline Q3SortElem4 *Q3CopyBackward003CEC30(Q3SortElem4 *first,
	Q3SortElem4 *last, Q3SortElem4 *result)
{
	int bytes = (char *)last - (char *)first;
	if (bytes > 0)
		memmove((char *)result - bytes, first, bytes);
	return (Q3SortElem4 *)((char *)result - bytes);
}

// Each row's unguarded-insertion callee has its own DECL / CALL macro below, so
// a callee whose real signature differs (see BFME_DECL_SORT_ZV) can be named as
// its definition names it without changing what any body here does.
#define BFME_FINAL_INSERTION( NAME, INSERT, UNGUARDED_DECL, UNGUARDED_CALL )   \
	void INSERT( Q3SortElem4 *first, Q3SortElem4 *last, Q3SortCompare comp );  \
	UNGUARDED_DECL                                                              \
	void NAME( Q3SortElem4 *first, Q3SortElem4 *last, Q3SortCompare comp )     \
	{                                                                          \
		if ( last - first > 16 )                                               \
		{                                                                      \
			INSERT( first, first + 16, comp );                                 \
			UNGUARDED_CALL;                                                    \
		}                                                                      \
		else                                                                   \
		{                                                                      \
			INSERT( first, last, comp );                                       \
		}                                                                      \
	}

// A macro argument may not contain a top-level comma, so the declaration and
// the call site are separate macros: both only wrap a bare callee name.
#define BFME_DECL_QUARTET( NAME )                                               \
	void NAME( Q3SortElem4 *first, Q3SortElem4 *last, Q3SortElem4 *,            \
		Q3SortCompare comp );
#define BFME_CALL_QUARTET( NAME )                                               \
	NAME( first + 16, last, (Q3SortElem4 *)0, comp );

// 0x0047E480 is not an anonymous body: the ledger's defining name is
// ?bfmeSortZV@@YAXPAH00P6ADHH@Z@Z, declared and defined by name in
// game/GameEngine/Source/Common/BfmeConv1886.cpp.  Its parameters are int*
// element pointers and a comparator POINTER, where the other unguarded-insertion
// callees here take Q3SortElem4* and the comparator BY VALUE; every one of them
// is still one dword in the same stack slot, so the casts below push exactly
// the same bytes.
#define BFME_DECL_SORT_ZV                                                       \
	void bfmeSortZV( int *first, int *last, int *hint,                          \
		char (__cdecl *comp)(int, int) );
#define BFME_CALL_SORT_ZV                                                       \
	bfmeSortZV( (int *)(first + 16), (int *)last, (int *)0,                    \
		*(char (__cdecl **)(int, int))&comp );

extern "C" void __cdecl __identifier("?s4uis00453180@@YAXPAHUS4Range00453180@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00453180 __identifier("?s4uis00453180@@YAXPAHUS4Range00453180@@@Z")
extern "C" void __cdecl __identifier("?s4uis00453090@@YAXPAHUS4Range00453090@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00453090 __identifier("?s4uis00453090@@YAXPAHUS4Range00453090@@@Z")
extern "C" void __cdecl __identifier("?s4uis007537C0@@YAXPAHUS4Range007537C0@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen007537C0 __identifier("?s4uis007537C0@@YAXPAHUS4Range007537C0@@@Z")

// These cdecl calls keep retail's full argument lists. The range-only
// helpers at 00342CE0, 003CDC60 and 00513410 ignore trailing slots.
extern "C" void __cdecl __identifier("?s4uis00342CE0@@YAXPAHUS4Range00342CE0@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00342CE0 __identifier("?s4uis00342CE0@@YAXPAHUS4Range00342CE0@@@Z")
extern "C" void __cdecl __identifier("?Gen003CDC60@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen003CDC60Pass __identifier("?Gen003CDC60@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")
extern "C" void __cdecl __identifier("??$__insertion_sort@PAHP6A_NHH@Z@_STL@@YAXPAH0P6A_NHH@Z@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00483B90 __identifier("??$__insertion_sort@PAHP6A_NHH@Z@_STL@@YAXPAH0P6A_NHH@Z@Z")
extern "C" void __cdecl __identifier("??$__unguarded_insertion_sort_aux@PAHHU?$less@H@_STL@@@_STL@@YAXPAH00U?$less@H@0@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00511B90 __identifier("??$__unguarded_insertion_sort_aux@PAHHU?$less@H@_STL@@@_STL@@YAXPAH00U?$less@H@0@@Z")
extern "C" void __cdecl __identifier("?bfmeInsertionSort@@YAXPAH0@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00513410 __identifier("?bfmeInsertionSort@@YAXPAH0@Z")

BFME_FINAL_INSERTION( Rva00453EF0, Gen004539D0, BFME_DECL_QUARTET( Gen00453090 ), BFME_CALL_QUARTET( Gen00453090 ) )
BFME_FINAL_INSERTION( Rva00453F50, Gen00453A80, BFME_DECL_QUARTET( Gen00453180 ), BFME_CALL_QUARTET( Gen00453180 ) )
BFME_FINAL_INSERTION( Rva00754740, Gen00754430, BFME_DECL_QUARTET( Gen007537C0 ), BFME_CALL_QUARTET( Gen007537C0 ) )
BFME_FINAL_INSERTION( Rva00347CD0, Gen00344970, BFME_DECL_QUARTET( Gen00342CE0 ), BFME_CALL_QUARTET( Gen00342CE0 ) )
BFME_FINAL_INSERTION( Rva003CFA00, Gen003CEC30, BFME_DECL_QUARTET( Gen003CDC60Pass ), BFME_CALL_QUARTET( Gen003CDC60Pass ) )
BFME_FINAL_INSERTION( Rva00483DA0, Gen00483B90, BFME_DECL_SORT_ZV, BFME_CALL_SORT_ZV )
BFME_FINAL_INSERTION( Rva00513980, Gen00513410, BFME_DECL_QUARTET( Gen00511B90 ), BFME_CALL_QUARTET( Gen00511B90 ) )

// ?Gen003CEC30@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z
void Gen003CEC30(Q3SortElem4 *first, Q3SortElem4 *last, Q3SortCompare comp)
{
	if (first != last)
	{
		Q3SortElem4 *cursor = first + 1;
		while (cursor != last)
		{
			Q3SortElem4 value = *cursor;
			if (comp(*first, value))
			{
				Q3CopyBackward003CEC30(first, cursor, cursor + 1);
				*first = value;
			}
			else
			{
				bfmeUnguardedInsertAT(
					reinterpret_cast<BfmeRecAT **>(cursor),
					reinterpret_cast<BfmeRecAT *>(value.m_item),
					*(BfmeCompAT *)&comp);
			}
			++cursor;
		}
	}
}

void Gen003CDC60( Q3SortElem4 *first, Q3SortElem4 *last, Q3SortCompare comp )
{
	if( first != last )
	{
		Q3SortElem4 *i = first;
		for( ;; )
		{
			Q3SortElem4 value = *i;
			Q3SortElem4 *cur = i;
			Q3SortElem4 *next = i - 1;
			while( comp( *next, value ) )
			{
				*cur = *next;
				cur = next;
				--next;
			}
			++i;
			*cur = value;
			if( i == last )
				break;
		}
	}
}

#define BFME_SORT_DRIVER( NAME, ELEM, INTRO, FINAL )                           \
	void INTRO( ELEM *first, ELEM *last, ELEM *, int depth,                    \
		Q3SortCompare comp );                                                  \
	void NAME( ELEM *first, ELEM *last, Q3SortCompare comp )                   \
	{                                                                          \
		if ( first != last )                                                   \
		{                                                                      \
			int n = last - first;                                              \
			int k;                                                             \
			for ( k = 0; n != 1; n >>= 1 )                                     \
				++k;                                                           \
			INTRO( first, last, (ELEM *)0, k * 2, comp );                      \
			FINAL( first, last, comp );                                        \
		}                                                                      \
	}

#define BFME_SORT_FINAL_DECL( NAME, ELEM )                                     \
	void NAME( ELEM *first, ELEM *last, Q3SortCompare comp );

extern "C" void __cdecl __identifier("?Rva00453EF0@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00453EF0 __identifier("?Rva00453EF0@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")
extern "C" void __cdecl __identifier("?Rva00453F50@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00453F50 __identifier("?Rva00453F50@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")
extern "C" void __cdecl __identifier("?Rva00754740@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00754740 __identifier("?Rva00754740@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")
extern "C" void __cdecl __identifier("?Rva00347CD0@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00347CD0 __identifier("?Rva00347CD0@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")
extern "C" void __cdecl __identifier("?Rva003CFA00@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen003CFA00 __identifier("?Rva003CFA00@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")
extern "C" void __cdecl __identifier("?Rva00483DA0@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare ) throw(...);
#define Gen00483DA0 __identifier("?Rva00483DA0@@YAXPAUQ3SortElem4@@0UQ3SortCompare@@@Z")
extern "C" void __cdecl __identifier("?Rva00476880@@YAXPAVRva00476880Elem@@0PAX@Z")( Q3SortElem16 *, Q3SortElem16 *, Q3SortCompare ) throw(...);
#define Gen00476880 __identifier("?Rva00476880@@YAXPAVRva00476880Elem@@0PAX@Z")
extern "C" void __identifier("?Rva009F3CE0@@YAXPAVRva009F3CE0Elem@@0PAX@Z")() throw(...);
static __forceinline void Gen009F3CE0( Q3SortElem8 *first, Q3SortElem8 *last, Q3SortCompare comp )
{
	typedef void (__cdecl *Function)( Q3SortElem8 *, Q3SortElem8 *, Q3SortCompare );
	reinterpret_cast<Function>( &__identifier("?Rva009F3CE0@@YAXPAVRva009F3CE0Elem@@0PAX@Z") )( first, last, comp );
}
extern "C" void __identifier("?Rva009F3D30@@YAXPAVRva009F3D30Elem@@0PAX@Z")() throw(...);
static __forceinline void Gen009F3D30( Q3SortElem8 *first, Q3SortElem8 *last, Q3SortCompare comp )
{
	typedef void (__cdecl *Function)( Q3SortElem8 *, Q3SortElem8 *, Q3SortCompare );
	reinterpret_cast<Function>( &__identifier("?Rva009F3D30@@YAXPAVRva009F3D30Elem@@0PAX@Z") )( first, last, comp );
}
BFME_SORT_FINAL_DECL( Gen00261A20, Q3SortElem8 )
BFME_SORT_FINAL_DECL( Gen00438270, Q3SortElem8 )
extern "C" void __cdecl __identifier("?Rva00574E70@@YAXPAVRva00574E70Elem@@0PAX@Z")( Q3SortElem16 *, Q3SortElem16 *, Q3SortCompare ) throw(...);
#define Gen00574E70 __identifier("?Rva00574E70@@YAXPAVRva00574E70Elem@@0PAX@Z")

extern "C" void __cdecl __identifier("??$__introsort_loop@PAHHHUQ4Sort004566F0@@@_STL@@YAXPAH00HUQ4Sort004566F0@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, int, Q3SortCompare ) throw(...);
#define Gen004566F0 __identifier("??$__introsort_loop@PAHHHUQ4Sort004566F0@@@_STL@@YAXPAH00HUQ4Sort004566F0@@@Z")
extern "C" void __cdecl __identifier("??$__introsort_loop@PAHHHUQ4Sort004567A0@@@_STL@@YAXPAH00HUQ4Sort004567A0@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, int, Q3SortCompare ) throw(...);
#define Gen004567A0 __identifier("??$__introsort_loop@PAHHHUQ4Sort004567A0@@@_STL@@YAXPAH00HUQ4Sort004567A0@@@Z")
extern "C" void __cdecl __identifier("??$__introsort_loop@PAHHHUQ4Sort00755050@@@_STL@@YAXPAH00HUQ4Sort00755050@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, int, Q3SortCompare ) throw(...);
#define Gen00755050 __identifier("??$__introsort_loop@PAHHHUQ4Sort00755050@@@_STL@@YAXPAH00HUQ4Sort00755050@@@Z")
extern "C" void __cdecl __identifier("??$__introsort_loop@PAHHHUQ4Sort0034BFC0@@@_STL@@YAXPAH00HUQ4Sort0034BFC0@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, int, Q3SortCompare ) throw(...);
#define Gen0034BFC0 __identifier("??$__introsort_loop@PAHHHUQ4Sort0034BFC0@@@_STL@@YAXPAH00HUQ4Sort0034BFC0@@@Z")
extern "C" void __cdecl __identifier("??$__introsort_loop@PAHHHUQ4Sort003D15A0@@@_STL@@YAXPAH00HUQ4Sort003D15A0@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, int, Q3SortCompare ) throw(...);
#define Gen003D15A0 __identifier("??$__introsort_loop@PAHHHUQ4Sort003D15A0@@@_STL@@YAXPAH00HUQ4Sort003D15A0@@@Z")
extern "C" void __cdecl __identifier("??$__introsort_loop@PAHHHUQ4Sort00483F70@@@_STL@@YAXPAH00HUQ4Sort00483F70@@@Z")( Q3SortElem4 *, Q3SortElem4 *, Q3SortElem4 *, int, Q3SortCompare ) throw(...);
#define Gen00483F70 __identifier("??$__introsort_loop@PAHHHUQ4Sort00483F70@@@_STL@@YAXPAH00HUQ4Sort00483F70@@@Z")
extern "C" void __cdecl __identifier("?Gen00575450@@YAXPAUBfmeScoreEntry@@00HUBfmeScoreEntryLess@@@Z")( Q3SortElem16 *, Q3SortElem16 *, Q3SortElem16 *, int, Q3SortCompare ) throw(...);
#define Gen00575450 __identifier("?Gen00575450@@YAXPAUBfmeScoreEntry@@00HUBfmeScoreEntryLess@@@Z")
BFME_SORT_DRIVER( Rva00456860, Q3SortElem4,  Gen004566F0, Gen00453EF0 )
BFME_SORT_DRIVER( Rva004568C0, Q3SortElem4,  Gen004567A0, Gen00453F50 )
BFME_SORT_DRIVER( Rva00477960, Q3SortElem16, __introsort_loop, Gen00476880 )
BFME_SORT_DRIVER( Rva00755820, Q3SortElem4,  Gen00755050, Gen00754740 )
BFME_SORT_DRIVER( Rva009F3F80, Q3SortElem8,  Gen009F3DC0, Gen009F3CE0 )
BFME_SORT_DRIVER( Rva009F3FD0, Q3SortElem8,  Gen009F3EA0, Gen009F3D30 )
BFME_SORT_DRIVER( Rva00261C30, Q3SortElem8,  Gen00261AE0, Gen00261A20 )
BFME_SORT_DRIVER( Rva0034C070, Q3SortElem4,  Gen0034BFC0, Gen00347CD0 )
BFME_SORT_DRIVER( Rva003D1880, Q3SortElem4,  Gen003D15A0, Gen003CFA00 )
BFME_SORT_DRIVER( Rva00438980, Q3SortElem8,  Gen004388C0, Gen00438270 )
BFME_SORT_DRIVER( Rva00484020, Q3SortElem4,  Gen00483F70, Gen00483DA0 )
BFME_SORT_DRIVER( Rva00575980, Q3SortElem16, Gen00575450, Gen00574E70 )

Q3SortElem8 *Gen009F3280( Q3SortElem8 *first, Q3SortElem8 *last,
	Q3SortElem8 value, Q3SortCompare comp );
void Gen009F3B00( Q3SortElem8 *first, Q3SortElem8 *last,
	Q3SortElem8 *middle, int zero, Q3SortCompare comp );
Q3SortElem8 *Gen009F3300( Q3SortElem8 *first, Q3SortElem8 *last,
	Q3SortElem8 value, Q3SortCompare comp );
void Gen009F3B80( Q3SortElem8 *first, Q3SortElem8 *last,
	Q3SortElem8 *middle, int zero, Q3SortCompare comp );

static __forceinline const Q3SortElem8 *Gen009F3DC0Median( const Q3SortElem8 *a,
	const Q3SortElem8 *b, const Q3SortElem8 *c, Q3SortCompare comp )
{
	if( comp( *a, *b ) )
	{
		if( comp( *b, *c ) )
			return b;
		if( comp( *a, *c ) )
			return c;
		return a;
	}
	if( comp( *a, *c ) )
		return a;
	if( comp( *b, *c ) )
		return c;
	return b;
}

void Gen009F3DC0( Q3SortElem8 *first, Q3SortElem8 *last,
	Q3SortElem8 *, int depthLimit, Q3SortCompare comp )
{
	while( last - first > 16 )
	{
		if( depthLimit == 0 )
		{
			Gen009F3B00( first, last, last, 0, comp );
			return;
		}
		--depthLimit;
		Q3SortElem8 *cut = Gen009F3280( first, last,
			*Gen009F3DC0Median( first, first + ( last - first ) / 2,
				last - 1, comp ), comp );
		Gen009F3DC0( cut, last, (Q3SortElem8 *)0, depthLimit, comp );
		last = cut;
	}
}

#define BFME_Q3_COMPARE_009F3EA0(LEFT, RIGHT) ((LEFT).m_b > (RIGHT).m_b)

static __forceinline const Q3SortElem8 *Gen009F3EA0Median(const Q3SortElem8 *a,
	const Q3SortElem8 *b, const Q3SortElem8 *c, Q3SortCompare comp)
{
	if (BFME_Q3_COMPARE_009F3EA0(*a, *b))
	{
		if (BFME_Q3_COMPARE_009F3EA0(*b, *c))
			return b;
		if (BFME_Q3_COMPARE_009F3EA0(*a, *c))
			return c;
		return a;
	}
	if (BFME_Q3_COMPARE_009F3EA0(*a, *c))
		return a;
	if (BFME_Q3_COMPARE_009F3EA0(*b, *c))
		return c;
	return b;
}

void Gen009F3EA0(Q3SortElem8 *first, Q3SortElem8 *last,
	Q3SortElem8 *, int depthLimit, Q3SortCompare comp)
{
	while (last - first > 16)
	{
		if (depthLimit == 0)
		{
			Gen009F3B80(first, last, last, 0, comp);
			return;
		}
		--depthLimit;
		Q3SortElem8 *cut = Gen009F3300(first, last,
			*Gen009F3EA0Median(first, first + (last - first) / 2,
				last - 1, comp), comp);
		Gen009F3EA0(cut, last, (Q3SortElem8 *)0, depthLimit, comp);
		last = cut;
	}
}

#undef BFME_Q3_COMPARE_009F3EA0
