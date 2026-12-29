// cl: /MD /D_STLP_USE_STATIC_LIB
// stlport
#include <vector>

// Nine small __thiscall members that walk a half-open pointer pair held in the
// object and call one member function on every element.  They fall into six
// shapes, and the shapes differ from each other in ways the bytes fix exactly:
//
//   A  0x003D0F60  0x003D0FA0  0x003D0FE0   45 bytes, ret 4
//        mov al,[ecx+0x34] / test al,al / jne out      <- Bool guard, returns
//        esi = [ecx+0x0C], edi = [ecx+0x10]            <- END READ ONCE
//        ebx = the argument, then per element: mov ecx,[esi] / push ebx / call
//        Three bodies, three different callees, otherwise identical.

//
//   B  0x003CFC60  0x003D2410                          36 bytes, ret 0
//        esi = [ecx+0x18], end RE-READ from [edi+0x1C] every iteration
//        per element: mov ecx,[esi] / call, no argument
//
//   C  0x003CD260                                      48 bytes, ret 8
//        esi = [ecx+0x08], end re-read from [edi+0x0C]; stride 0x3C, so the
//        elements are OBJECTS, not pointers, and ecx is the element address
//        itself.  Two pointer arguments are pushed in reverse order.

//
//   D  0x003CDE60                                      43 bytes, ret 0
//        same 0x3C-stride object walk, no arguments, and each iteration stores
//        zero to the element's dword at +0x30 AFTER the call.

//
//   E  0x003D2EE0                                      38 bytes, ret 0
//        end read once from [ebx+0x10]; after the loop, `mov byte [ebx+0x34],0`

//
//   F  0x003D0EE0                                      95 bytes, ret 0
//        a shape-B walk nested inside an outer walk, described where it sits

//
// WHAT THE BYTES DECIDE, AND WHAT THEY DO NOT.
//
// CACHED-vs-RELOADED END IS A SOURCE FACT.  MSVC 7.1 cannot keep a member in a
// register across a call to a function it cannot see, so shapes B, C and D --
// which reload the end pointer from the object after every call -- were written
// against the member, and shapes A and E, which compare against a register
// loaded once, hoisted the end into a local first.  That is why this file
// spells the two forms differently rather than picking one and hoping.

//
// The trailing stores are source order for the same reason: `mov [esi+0x30],0`
// in D sits after the call, and `mov byte [ebx+0x34],0` in E sits after the
// loop, and no MSVC 7.1 pass moves a store across a call.
//

// STRIDE IS THE ELEMENT SIZE.  `add esi,4` walks an array of pointers and the
// call takes `[esi]` in ecx; `add esi,0x3C` walks an array of 0x3C-byte objects
// and the call takes esi itself.  Only the offsets that appear are declared: the
// padding ahead of each member places it and asserts nothing else about the
// layout.

//
// THE CALLEES STAY DECLARATIONS.  Retail encodes a `call` at every one of these
// sites, so in retail the callee was NOT visible to the compiler here; defining
// any of them in this translation unit would inline it and destroy the loop.
// Each is named for the incremental-link thunk the call site encodes, and each
// such name is pinned in targets/game/reverse/symbols.csv at that thunk -- the same
// convention the 981 Gen<RVA> pins already in that file use.
//

// IDENTITY REMAINS OPEN FOR THE OTHER GEN TYPES.  The Gen000135B1 body below is
// named by Rva003CD260 and uses the BFME seed slots at vtable offsets 0x78,
// 0x88 and 0x8C.

class Gen0003C2E5;
class Gen00008E68;
class Y1WrappedContext;

class Y1ForEachArg
{
public:
	virtual void bfmeSlot0(void);
	virtual bool bfmeSlot1(void);
	virtual bool bfmeSlot2(void);
	virtual void bfmeSlot3(void);
	virtual void bfmeSlot4(void);
	virtual void bfmeSlot5(void);
	virtual void bfmeSlot6(void);
	virtual void bfmeSlot7(void);
	virtual void bfmeSlot8(void);
	virtual void bfmeSlot9(void);
	virtual void bfmeSlot10(void);
	virtual void bfmeSlot11(void);
	virtual void bfmeSlot12(void);
	virtual void bfmeSlot13(void);
	virtual void bfmeSlot14(void);
	virtual void bfmeSlot15(void);
	virtual void bfmeSlot16(void);
	virtual void bfmeSlot17(void);
	virtual void bfmeSlot18(void);
	virtual void bfmeSlot19(void);
	virtual void bfmeSlot20(void *item);
	virtual void bfmeSlot21(void);
	virtual void bfmeSlot22(void);
	virtual void bfmeSlot23(void);
	virtual void bfmeSlot24(void);
	virtual void bfmeSlot25(void);
	virtual void bfmeSlot26(void);
	virtual void bfmeSlot27(void);
	virtual void bfmeSlot28(void);
	virtual void bfmeSlot29(void);
	virtual void bfmeTakeAt78(void *item);
	virtual void bfmeSlot31(void);
	virtual void bfmeSlot32(void);
	virtual void bfmeSlot33(void);
	virtual void bfmeTakeAt88(void *item);
	virtual void bfmeTakeAt8C(void *item);

};

class Gen0003C2E5
{
public:
	bool test( void *low, void *high );
};

class Gen00008E68
{
public:
	bool test( void *low, void *high );
};

class Gen00003B1B
{
public:
	bool check( int mode );
};

extern void j_00023f6a();
extern void j_00006d20();
extern void j_00025c75();

class Y1WrappedContext
{
public:
	char m_lead[ 0x90 ];
	Gen00008E68 m_second;
	char m_mid[ 0x7F ];
	Gen0003C2E5 m_first;
};

class Y1CallContext
{
public:
	char m_lead[ 8 ];
	Y1WrappedContext *m_context;
	char m_pad0C[ 0x24 ];
	Gen0003C2E5 *getInlineFirst() const
	{
		return reinterpret_cast<Gen0003C2E5 *>(
			reinterpret_cast<char *>( const_cast<Y1CallContext *>( this ) ) + 0x30 );
	}
	char m_pad34[ 0x24 ];
	Gen00008E68 *getInlineSecond() const
	{
		return reinterpret_cast<Gen00008E68 *>(
			reinterpret_cast<char *>( const_cast<Y1CallContext *>( this ) ) + 0x58 );
	}
	char m_pad5C[ 0x10 ];
	unsigned char m_contextFlag;

	Y1WrappedContext *getContext() const { return m_context; }
};

class BfmeSeedTarget;

class AsciiString;

class AudioEventRTS
{
public:
	AudioEventRTS(const AsciiString &name, int extra);
	virtual ~AudioEventRTS();
	char m_bfmeStorage[ 0x6C ];
};

class BfmeSubAccept_0002C41C
{
public:
	void bfmeAccept(BfmeSeedTarget *target);
};

extern "C" AsciiString __identifier("?TheEmptyString@AsciiString@@2V1@A");
#define TheBfmeCrateNameDefault __identifier("?TheEmptyString@AsciiString@@2V1@A")
extern "C" unsigned char __identifier("??_7DynamicAudioEventRTS@@6B@")[];
#define bfmeVftBTB __identifier("??_7DynamicAudioEventRTS@@6B@")

class BfmeThingBaseBTB
{
public:
	BfmeThingBaseBTB()
	{
		m_bfmeVft = bfmeVftBTB;
	}

	void *m_bfmeVft;
};

class BfmeThingBTB : public BfmeThingBaseBTB
{
public:
	BfmeThingBTB(const AsciiString &name, int extra) :
		m_bfmeAudio(name, extra)
	{
	}

	AudioEventRTS m_bfmeAudio;
};

// ---------------------------------------------------------------- shape A ---
#define Y1_FOREACH_PTR_GUARDED_ARG( NAME, ELEM )                              \
	class ELEM                                                                \
	{                                                                         \
	public:                                                                   \
		void call( Y1ForEachArg *arg );                                       \
	};                                                                        \
	class NAME                                                                \
	{                                                                         \
	public:                                                                   \
		char m_lead[ 0x0C ];                                                  \
		ELEM **m_begin;                                                       \
		ELEM **m_end;                                                         \
		char m_mid[ 0x20 ];                                                   \
		bool m_done;                                                          \
		void run( Y1ForEachArg *arg );                                        \
	};                                                                        \
	void NAME::run( Y1ForEachArg *arg )                                       \
	{                                                                         \
		if ( m_done )                                                         \
			return;                                                           \
		ELEM **end = m_end;                                                   \
		for ( ELEM **it = m_begin; it != end; ++it )                          \
			( *it )->call( arg );                                             \
	}

class Gen0001C184
{
public:
	char m_lead[ 0x18 ];
	void **m_begin;
	void **m_end;
	char m_pad20[ 4 ];
	char m_lowA[ 0x28 ];
	char m_highA[ 0x28 ];
	char m_lowB[ 0x0C ];
	char m_highB[ 0x16 ];
	unsigned char m_gate;

	void call( Y1ForEachArg *arg );
};

class Rva003D0F60
{
public:
	char m_lead[ 0x0C ];
	Gen0001C184 **m_begin;
	Gen0001C184 **m_end;
	char m_mid[ 0x20 ];
	bool m_done;

	void run( Y1ForEachArg *arg );
};

void Rva003D0F60::run( Y1ForEachArg *arg )
{
	if ( m_done )
		return;
	Gen0001C184 **end = m_end;
	for ( Gen0001C184 **it = m_begin; it != end; ++it )
		( *it )->call( arg );
}

class Y1DispatchItem
{
};

typedef void ( Y1DispatchItem::*Y1Callback )( Y1ForEachArg * );

void Gen0001C184::call( Y1ForEachArg *arg )
{
	Y1CallContext *context = reinterpret_cast<Y1CallContext *>( arg );
	bool first = context->getContext()->m_first.test( m_lowA, m_highA )
			&& context->getContext()->m_second.test( m_lowB, m_highB );
	bool second = context->getInlineFirst()->test( m_lowA, m_highA )
			&& context->getInlineSecond()->test( m_lowB, m_highB );

	if ( m_gate )
	{
		if ( reinterpret_cast<Gen00003B1B *>( context->getContext() )->check( 0 ) )
			first = false;
		if ( context->m_contextFlag )
			second = false;
	}

	union
	{
		void ( *raw )();
		Y1Callback member;
	} callback;
	callback.raw = 0;
	if ( first )
	{
		if ( second )
			callback.raw = j_00023f6a;
		else
			callback.raw = j_00006d20;
	}
	else if ( second )
		callback.raw = j_00025c75;

	if ( callback.raw == 0 )
		return;
	for ( Y1DispatchItem **it = (Y1DispatchItem **)m_begin;
		it != (Y1DispatchItem **)m_end; ++it )
		( ( *it )->*callback.member )( arg );
}

Y1_FOREACH_PTR_GUARDED_ARG( Rva003D0FA0, Gen00041FE7 )
Y1_FOREACH_PTR_GUARDED_ARG( Rva003D0FE0, Gen0000C4F0 )

// ---------------------------------------------------------------- shape B ---
#define Y1_FOREACH_PTR_RELOAD( NAME, ELEM, BODY )                             \
	class ELEM                                                                \
	{                                                                         \
	public:                                                                   \
		__forceinline void call()                                             \
		{                                                                     \
			union { void (*symbol)(); void (ELEM::*member)(); } body;         \
			body.symbol = &__identifier( BODY );                              \
			(this->*body.member)();                                           \
		}                                                                     \
	};                                                                        \
	class NAME                                                                \
	{                                                                         \
	public:                                                                   \
		char m_lead[ 0x18 ];                                                  \
		ELEM **m_begin;                                                       \
		ELEM **m_end;                                                         \
		void run();                                                           \
	};                                                                        \
	void NAME::run()                                                          \
	{                                                                         \
		for ( ELEM **it = m_begin; it != m_end; ++it )                        \
			( *it )->call();                                                  \
	}

extern "C" void __identifier("?bfmeClear@Gen_003CFBA0@@QAEXXZ")() throw(...);
Y1_FOREACH_PTR_RELOAD( Rva003CFC60, Gen0000D84B, "?bfmeClear@Gen_003CFBA0@@QAEXXZ" )
extern "C" void __identifier("?processRva003D1A60@Rva003D2E00ElementCall@@QAEXXZ")() throw(...);
Y1_FOREACH_PTR_RELOAD( Rva003D2410, Gen00025603, "?processRva003D1A60@Rva003D2E00ElementCall@@QAEXXZ" )

// ---------------------------------------------------------------- shape C ---
class Gen000135B1
{
public:
	char m_pad0[ 0x0C ];
	void *m_bfmeItem;
	char m_pad1[ 0x20 ];
	char m_bfmeField0[ 4 ];
	char m_bfmeField1[ 4 ];
	char m_bfmeField2;
	char m_bfmeField3[ 1 ];
	char m_bfmeTail[ 2 ];

	void call( Y1ForEachArg *first, Y1ForEachArg *second );
};

void Gen000135B1::call( Y1ForEachArg *first, Y1ForEachArg *second )
{
	volatile unsigned char accepted = m_bfmeItem != 0;
	first->bfmeTakeAt8C( (void *)&accepted );

	if ( accepted )
	{
		if ( !m_bfmeItem )
		{
			BfmeThingBTB *item = new BfmeThingBTB( TheBfmeCrateNameDefault, 0 );
			m_bfmeItem = item;
		}
	}

	if ( accepted )
		reinterpret_cast<BfmeSubAccept_0002C41C *>( (char *)m_bfmeItem + 4 )->bfmeAccept(
			reinterpret_cast<BfmeSeedTarget *>( first ) );

	first->bfmeTakeAt78( &m_bfmeField0 );
	first->bfmeTakeAt78( &m_bfmeField1 );
	first->bfmeTakeAt88( &m_bfmeField2 );
	first->bfmeTakeAt88( &m_bfmeField3 );
}

class Rva003CD260
{
public:
	char m_lead[ 8 ];
	Gen000135B1 *m_begin;
	Gen000135B1 *m_end;

	void run( Y1ForEachArg *first, Y1ForEachArg *second );
};

void Rva003CD260::run( Y1ForEachArg *first, Y1ForEachArg *second )
{
	for ( Gen000135B1 *it = m_begin; it != m_end; ++it )
		it->call( first, second );
}

// ---------------------------------------------------------------- shape G ---
// 0x003D0720 walks four inline ranges of the same 0x3C-byte elements as
// Rva003CD260, then dispatches the owner through the 0x0000F2EA thunk twice.

struct Rva003D0560Coord
{
	float x;
	float y;
	Rva003D0560Coord() {}
	Rva003D0560Coord(const Rva003D0560Coord &other) : x(other.x), y(other.y) {}
	~Rva003D0560Coord() {}
};

struct Rva003D0560Element
{
	float x;
	float y;
	char tail[0x34];
};

// Retail calls the vector<int> growth helper pinned at ILT 0x000028C4. The vector entries hold 32-bit element addresses.
typedef _STL::vector<int> Rva003D0560Vector;

class Rva003D0560Range
{
public:
	char lead[8];
	Rva003D0560Element *begin;
	Rva003D0560Element *end;

	Rva003D0560Element *lookup(Rva003D0560Coord coord);
};

typedef Rva003D0560Element *(Rva003D0560Range::*Rva003D0560Lookup)(Rva003D0560Coord);
union Rva003D0560LookupThunk
{
	void (*raw)(void);
	Rva003D0560Lookup member;
};

extern "C" void __identifier("?lookup@Rva003D2B80Child@@QAEPAURva003D1380Elem@@URva003D2B80Coord@@@Z")() throw(...);
extern "C" void __identifier("?reserve@?$vector@UGen_t_003cf790_p4pod@@V?$allocator@UGen_t_003cf790_p4pod@@@_STL@@@_STL@@QAEXI@Z")() throw(...);

static __forceinline void rva003D0560Reserve(void *receiver, unsigned int count)
{
	typedef void (Rva003D0560Vector::*Reserve)(unsigned int);
	union
	{
		void (*raw)(void);
		Reserve member;
	} target;
	target.raw = __identifier("?reserve@?$vector@UGen_t_003cf790_p4pod@@V?$allocator@UGen_t_003cf790_p4pod@@@_STL@@@_STL@@QAEXI@Z");
	(reinterpret_cast<Rva003D0560Vector *>(receiver)->*target.member)(count);
}

class Rva003D0560
{
public:
	char lead[0x10];
	Rva003D0560Range * volatile ranges[4];
	char mid[4];
	Rva003D0560Vector second;
	Rva003D0560Vector first;

	void method(Y1ForEachArg *, void *, Y1ForEachArg *);
};

class Rva003D0720Range
{
public:
	char m_lead[ 8 ];
	Gen000135B1 *m_begin;
	Gen000135B1 *m_end;
};

extern "C" void __identifier("?method@Rva003D0560@@QAEXPAVY1ForEachArg@@PAX0@Z")() throw(...);

class Rva003D0720
{
public:
	char m_lead[ 0x10 ];
	Rva003D0720Range *m_ranges[ 4 ];
	char m_mid[ 4 ];
	char m_x24[ 0x0C ];
	char m_x30[ 4 ];

	void run( Y1ForEachArg *, Y1ForEachArg * );
};

void Rva003D0720::run( Y1ForEachArg *first, Y1ForEachArg *second )
{
	Rva003D0720Range **range = m_ranges;
	int count = 4;
	do
	{
		Rva003D0720Range *current = *range;
		if ( current != 0 )
		{
			for ( Gen000135B1 *it = current->m_begin;
				it != current->m_end; ++it )
				it->call( first, second );
		}

		++range;
		--count;
	} while ( count != 0 );

	typedef void (Rva003D0560::*TailCall)( Y1ForEachArg *, void *, Y1ForEachArg * );
	union
	{
		void (*raw)( void );
		TailCall member;
	} tail;
	tail.raw = __identifier("?method@Rva003D0560@@QAEXPAVY1ForEachArg@@PAX0@Z");
	( reinterpret_cast<Rva003D0560 *>( this )->*tail.member )(
		first, (char *)this + 0x30, second );
	( reinterpret_cast<Rva003D0560 *>( this )->*tail.member )(
		first, (char *)this + 0x24, second );
}

void Rva003D0560::method(
	Y1ForEachArg *xfer,
	void *vector,
	Y1ForEachArg *)
{
	Rva003D0560LookupThunk lookup;
	lookup.raw = __identifier("?lookup@Rva003D2B80Child@@QAEPAURva003D1380Elem@@URva003D2B80Coord@@@Z");
	Rva003D0560Vector *items = (Rva003D0560Vector *)vector;
	int count = items->size();
	xfer->bfmeTakeAt78(&count);
	if (xfer->bfmeSlot1())
	{
		items->erase(items->begin(), items->end());
		rva003D0560Reserve(items, count);
	}

	for (int index = 0; index < count; ++index)
	{
		Rva003D0560Coord coord;
		if (xfer->bfmeSlot2())
		{
			Rva003D0560Element *element = (Rva003D0560Element *)items->begin()[index];
			coord.x = element->x;
			coord.y = element->y;
		}

		xfer->bfmeSlot20(&coord);
		if (xfer->bfmeSlot1())
		{
			for (unsigned int childIndex = 0; childIndex < 4; ++childIndex)
			{
				if (ranges[childIndex] != 0)
				{
					int element = (int)(ranges[childIndex]->*lookup.member)(coord);
					if (element != 0
						&& ((Rva003D0560Element *)element)->x == coord.x
						&& ((Rva003D0560Element *)element)->y == coord.y)
					{
						items->push_back(element);
						break;
					}
				}
			}
		}
	}
}

// ---------------------------------------------------------------- shape D ---
class Gen00036A9D
{
public:
	char m_lead[ 0x30 ];
	int m_reset;
	char m_tail[ 8 ];

	void call();
};

class Rva003CDE60
{
public:
	char m_lead[ 8 ];
	Gen00036A9D *m_begin;
	Gen00036A9D *m_end;

	void run();
};

void Rva003CDE60::run()
{
	for ( Gen00036A9D *it = m_begin; it != m_end; ++it )
	{
		it->call();
		it->m_reset = 0;
	}
}

extern "C" void __identifier("?refresh@Rva003D2E00@@QAEXXZ")() throw(...);
// ---------------------------------------------------------------- shape E ---
class Gen00018BF1
{
public:
	__forceinline void call()
	{
		union { void (*symbol)(); void (Gen00018BF1::*member)(); } call;
		call.symbol = &__identifier("?refresh@Rva003D2E00@@QAEXXZ");
		(this->*call.member)();
	}
};

class Rva003D2EE0
{
public:
	char m_lead[ 0x0C ];
	Gen00018BF1 **m_begin;
	Gen00018BF1 **m_end;
	char m_mid[ 0x20 ];
	bool m_done;

	void run();
};

void Rva003D2EE0::run()
{
	Gen00018BF1 **end = m_end;
	for ( Gen00018BF1 **it = m_begin; it != end; ++it )
		( *it )->call();

	m_done = false;
}

// ---------------------------------------------------------------- shape F ---
// 0x003D0EE0, 95 bytes, ret 0.  The same walk one level deeper: a leading
// member call on `this`, then an outer walk whose end is read ONCE, and inside
// it an inner walk over the element's own pointer pair at +0x18/+0x1C whose end
// is RE-READ -- the inner loop is shape B, inlined.  Its callee is the same
// 0x0000D84B the shape-B body at 0x003CFC60 calls, which is why the element
// type is reused here rather than minted again.

//
// The two outer loads are in source order: retail reads +0x0C before +0x10, and
// writing the end into a local ahead of the iterator reverses them.  Hence the
// iterator is declared first and the loop header left empty.
//
// The trailing `mov byte [?+0x34],1` is duplicated into both arms, once through
// esi and once through the spilled `this` -- the compiler's tail duplication,
// not two stores in the source.

extern "C" void __identifier( "?bfmeRelease@Gen_003CFC90@@QAEXXZ" )() throw( ... );
class Gen0004A5A7
{
public:
	__forceinline void pre(  )
	{
		union { void (*symbol)(); void (Gen0004A5A7::*member)(  ); } call;
		call.symbol = &__identifier( "?bfmeRelease@Gen_003CFC90@@QAEXXZ" );
		(this->*call.member)(  );
	}
};

class Rva003D0EE0
{
public:
	char m_lead[ 0x0C ];
	Rva003CFC60 **m_begin;
	Rva003CFC60 **m_end;
	char m_mid[ 0x20 ];
	bool m_done;

	void run();
};

void Rva003D0EE0::run()
{
	( (Gen0004A5A7 *)this )->pre();

	Rva003CFC60 **it = m_begin;
	Rva003CFC60 **end = m_end;
	for ( ; it != end; ++it )
	{
		Rva003CFC60 *group = *it;
		for ( Gen0000D84B **e = group->m_begin; e != group->m_end; ++e )
			( *e )->call();
	}

	m_done = true;
}

// ---------------------------------------------------- LargeGroupAudio ---
// 0x003D2440, 61 bytes.  GameLogic phase 5 calls this through the
// LargeGroupAudio subsystem vtable.  Its inner loop is the already matched
// 0x003D2410 shape above, inlined here; the shared 0x00025603 callee thunk
// fixes the element call identity.

class LargeGroupAudio
{
public:
	virtual void update();

	char m_lead[ 8 ];
	Rva003D2410 **m_begin;
	Rva003D2410 **m_end;
	char m_mid[ 0x20 ];
	bool m_done;
};

void LargeGroupAudio::update()
{
	if ( m_done )
		return;

	Rva003D2410 **it = m_begin;
	Rva003D2410 **end = m_end;
	for ( ; it != end; ++it )
	{
		Rva003D2410 *group = *it;
		for ( Gen00025603 **e = group->m_begin; e != group->m_end; ++e )
			( *e )->call();
	}
}
