// Fourteen __thiscall constructors that open with the vftable-plus-zeroed-dword
// head and then store their arguments straight into the members that follow it.
//
// The head is the one FunctorBindInvokers.cpp measured and
// FunctorBindWrapperCtors.cpp landed constructors for: a vftable slot at +0x00
// and one unmodelled dword at +0x04, split into a base whose own constructor
// zeroes that dword.  Every body here begins
//
//     mov eax,ecx / ... / mov [eax+4],0 / mov [eax],<vftable>
//
// -- `mov eax,ecx` with no other use of eax is a constructor returning `this`,
// and the +0x04 store landing BEFORE the +0x00 store is the base's dead vftable
// write being dropped, which a single class cannot produce (probed: it emits
// the vftable first).  What differs between the seven shapes below is only what
// is stored after that, so they are grouped by argument shape and each body is
// named for its own address. Three of them store the vftable of a filter that has
// a name (PartitionFilterPlayer, PartitionFilterGarrisonable and
// PartitionFilterUnmannedObject); for the others no class name is known.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GGen_dtor_00385ed0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva00385E70Query@@YGHHH@Z")() throw(...);

class VptrZeroHead
{
public:
	VptrZeroHead() : m_unmodelled_04( 0 ) {}

	BFME_TABLE_BASE
	// Retail 0x010EAE94 (Rva00385E50VptrZeroObject, 2 slots):
	// slot 0 -> 0x00385ED0 (??_GGen_dtor_00385ed0@@UAEPAXI@Z)
	// slot 1 -> 0x00385E70 (?Rva00385E70Query@@YGHHH@Z)
	virtual void vptrZeroAnchor() = 0;
	virtual void vptrZeroSlot1() = 0;

	unsigned int m_unmodelled_04;
};

// The retail tables are partition filters': slot 0 the deleting destructor,
// slot 1 Allow, slot 2 AllowPlayer. Only Rva00385E50's is not, it has two slots
// and keeps the unmodelled head.
class Object;

class PartitionFilter
{
public:
	PartitionFilter() : m_next( 0 ) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow( const Object &object ) const = 0;
	virtual unsigned int AllowPlayer() const;

	PartitionFilter *m_next;
};

// Retail's tables hold these classes' matched members, so the constructors'
// classes inherit them.
class __declspec(novtable) PartitionFilterPlayer : public PartitionFilter
{
protected:
	virtual bool Allow( const Object &object ) const;
	virtual unsigned int AllowPlayer() const;
};

class __declspec(novtable) PartitionFilterGarrisonable : public PartitionFilter
{
protected:
	virtual bool Allow( const Object &object ) const;
};

class __declspec(novtable) PartitionFilterUnmannedObject : public PartitionFilter
{
protected:
	virtual bool Allow( const Object &object ) const;
};

#define BFME_INHERITED_SLOTS
#define BFME_OWN_ALLOW virtual bool Allow( const Object &object ) const;
#define BFME_OWN_ALLOW_AND_PLAYER BFME_OWN_ALLOW virtual unsigned int AllowPlayer() const;

// mov dl,[esp+8] / mov eax,ecx / mov ecx,[esp+4] / <head> /
// mov [eax+8],ecx / mov [eax+0xC],dl / ret 8
#define BFME_VPTR_ZERO_PTR_BYTE_CTOR( NAME, HEAD, SLOTS )                     \
	class NAME : public HEAD                                                  \
	{                                                                         \
	public:                                                                   \
		SLOTS                                                                     \
		NAME( void *pointer, unsigned char flag );                            \
                                                                              \
		void          *m_pointer;                                             \
		unsigned char  m_flag;                                                \
	};                                                                        \
	NAME::NAME( void *pointer, unsigned char flag )                           \
		: m_pointer( pointer ), m_flag( flag ) {}

// The same body as a pick-any COMDAT, for a class whose user compiles its own copy.
#define BFME_VPTR_ZERO_PTR_BYTE_CTOR_PICK_ANY( NAME, HEAD, SLOTS )                     \
	class NAME : public HEAD                                                  \
	{                                                                         \
	public:                                                                   \
		SLOTS                                                                     \
		NAME( void *pointer, unsigned char flag );                            \
                                                                              \
		void          *m_pointer;                                             \
		unsigned char  m_flag;                                                \
	};                                                                        \
	inline __declspec(noinline) NAME::NAME( void *pointer, unsigned char flag )                           \
		: m_pointer( pointer ), m_flag( flag ) {}

// mov edx,[esp+8] / mov eax,ecx / mov ecx,[esp+4] / <head> /
// mov [eax+8],ecx / mov [eax+0xC],edx / ret 8
#define BFME_VPTR_ZERO_PTR_PTR_CTOR( NAME, HEAD, SLOTS )                      \
	class NAME : public HEAD                                                  \
	{                                                                         \
	public:                                                                   \
		SLOTS                                                                     \
		NAME( void *first, void *second );                                    \
                                                                              \
		void *m_first;                                                        \
		void *m_second;                                                       \
	};                                                                        \
	NAME::NAME( void *first, void *second )                                   \
		: m_first( first ), m_second( second ) {}

// The same two stores fed by the arguments the other way round:
// mov edx,[esp+4] / mov eax,ecx / mov ecx,[esp+8] / <head> /
// mov [eax+8],ecx / mov [eax+0xC],edx / ret 8.  The stores are still in
// declaration order -- it is the initialisers that cross.
#define BFME_VPTR_ZERO_PTR_PTR_SWAPPED_CTOR( NAME, HEAD, SLOTS )              \
	class NAME : public HEAD                                                  \
	{                                                                         \
	public:                                                                   \
		SLOTS                                                                     \
		NAME( void *first, void *second );                                    \
                                                                              \
		void *m_second;                                                       \
		void *m_first;                                                        \
	};                                                                        \
	NAME::NAME( void *first, void *second )                                   \
		: m_second( second ), m_first( first ) {}

// mov dl,[esp+8] / mov eax,ecx / mov cl,[esp+4] / <head> /
// mov [eax+8],cl / mov [eax+9],dl / ret 8
#define BFME_VPTR_ZERO_BYTE_BYTE_CTOR( NAME, HEAD, SLOTS )                    \
	class NAME : public HEAD                                                  \
	{                                                                         \
	public:                                                                   \
		SLOTS                                                                     \
		NAME( unsigned char first, unsigned char second );                    \
                                                                              \
		unsigned char m_first;                                                \
		unsigned char m_second;                                                \
	};                                                                        \
	NAME::NAME( unsigned char first, unsigned char second )                   \
		: m_first( first ), m_second( second ) {}

// mov eax,ecx / mov cl,[esp+4] / <head> / mov [eax+8],cl / ret 4
#define BFME_VPTR_ZERO_BYTE_CTOR( NAME, HEAD, SLOTS )                         \
	class NAME : public HEAD                                                  \
	{                                                                         \
	public:                                                                   \
		SLOTS                                                                     \
		NAME( unsigned char flag );                                           \
                                                                              \
		unsigned char m_flag;                                                 \
	};                                                                        \
	NAME::NAME( unsigned char flag ) : m_flag( flag ) {}

// mov eax,ecx / <head> / ret 4 -- one dword argument consumed and nothing
// stored from it.
#define BFME_VPTR_ZERO_UNUSED_ARG_CTOR( NAME, HEAD, SLOTS )                   \
	class NAME : public HEAD                                                  \
	{                                                                         \
	public:                                                                   \
		SLOTS                                                                     \
		NAME( void *ignored );                                                \
	};                                                                        \
	NAME::NAME( void * ) {}

// mov dl,[esp+8] / mov eax,ecx / mov ecx,[esp+4] / mov [eax+8],ecx /
// mov ecx,[esp+0xC] / <head> / mov [eax+0xC],dl / mov [eax+0x10],ecx / ret 0xC
#define BFME_VPTR_ZERO_PTR_BYTE_PTR_CTOR( NAME, HEAD, SLOTS )                 \
	class NAME : public HEAD                                                  \
	{                                                                         \
	public:                                                                   \
		SLOTS                                                                     \
		NAME( void *first, unsigned char second, void *third );               \
                                                                              \
		void          *m_first;                                               \
		unsigned char  m_second;                                              \
		void          *m_third;                                               \
	};                                                                        \
	NAME::NAME( void *first, unsigned char second, void *third )              \
		: m_first( first ), m_second( second ), m_third( third ) {}

BFME_VPTR_ZERO_PTR_BYTE_CTOR( Rva00160BB0VptrZeroObject, PartitionFilter, BFME_OWN_ALLOW )
BFME_VPTR_ZERO_PTR_BYTE_CTOR( Rva00160CA0VptrZeroObject, PartitionFilterPlayer, BFME_INHERITED_SLOTS )
BFME_VPTR_ZERO_PTR_BYTE_CTOR( Rva0016AA20VptrZeroObject, PartitionFilter, BFME_OWN_ALLOW )
BFME_VPTR_ZERO_PTR_BYTE_CTOR( Rva001F6FC0VptrZeroObject, PartitionFilter, BFME_OWN_ALLOW )
BFME_VPTR_ZERO_PTR_BYTE_CTOR_PICK_ANY( Rva00204360VptrZeroObject, PartitionFilter, BFME_OWN_ALLOW )
// No code here uses the class, so a derived constructor emits the body.
class ForceRva00204360VptrZeroObject : public Rva00204360VptrZeroObject
{
public:
	ForceRva00204360VptrZeroObject( void *pointer );
};
// ??0ForceRva00204360VptrZeroObject@@QAE@PAX@Z absent-from-retail
ForceRva00204360VptrZeroObject::ForceRva00204360VptrZeroObject( void *pointer ) : Rva00204360VptrZeroObject( pointer, 0 ) {}
BFME_VPTR_ZERO_PTR_BYTE_CTOR( Rva00297440VptrZeroObject, PartitionFilter, BFME_OWN_ALLOW )

BFME_VPTR_ZERO_PTR_PTR_CTOR( Rva0015B940VptrZeroObject, PartitionFilter, BFME_OWN_ALLOW )
BFME_VPTR_ZERO_PTR_PTR_CTOR( Rva0016D590VptrZeroObject, PartitionFilter, BFME_OWN_ALLOW_AND_PLAYER )

BFME_VPTR_ZERO_PTR_PTR_SWAPPED_CTOR( Rva00264A70VptrZeroObject, PartitionFilter, BFME_OWN_ALLOW )

BFME_VPTR_ZERO_BYTE_BYTE_CTOR( Rva00149F20VptrZeroObject, PartitionFilter, BFME_OWN_ALLOW )

BFME_VPTR_ZERO_BYTE_CTOR( Rva002ED590VptrZeroObject, PartitionFilterGarrisonable, BFME_INHERITED_SLOTS )
BFME_VPTR_ZERO_PTR_BYTE_PTR_CTOR( Rva002ED5C0VptrZeroObject, PartitionFilter, BFME_OWN_ALLOW )
BFME_VPTR_ZERO_BYTE_CTOR( Rva002ED600VptrZeroObject, PartitionFilterUnmannedObject, BFME_INHERITED_SLOTS )

BFME_VPTR_ZERO_UNUSED_ARG_CTOR( Rva00385E50VptrZeroObject, VptrZeroHead,
	BFME_TABLE_SLOT( vptrZeroAnchor, VptrZeroHead, "??_GGen_dtor_00385ed0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( vptrZeroSlot1, VptrZeroHead, "?Rva00385E70Query@@YGHHH@Z" ) )

// The slots of retail's tables hold these ILTs, see the pins. The bodies are
// rowed under members of other classes, which no slot of these can name.
#pragma comment(linker, "/alternatename:?Allow@Rva00149F20VptrZeroObject@@UBE_NABVObject@@@Z=?j_00034752@@YAXXZ")
#pragma comment(linker, "/alternatename:?Allow@Rva0016D590VptrZeroObject@@UBE_NABVObject@@@Z=?j_000455a7@@YAXXZ")
#pragma comment(linker, "/alternatename:?AllowPlayer@Rva0016D590VptrZeroObject@@UBEIXZ=?j_000437bb@@YAXXZ")
#pragma comment(linker, "/alternatename:?Allow@Rva001F6FC0VptrZeroObject@@UBE_NABVObject@@@Z=?j_00004c50@@YAXXZ")
#pragma comment(linker, "/alternatename:?Allow@Rva00297440VptrZeroObject@@UBE_NABVObject@@@Z=?j_000355b7@@YAXXZ")
#pragma comment(linker, "/alternatename:?Allow@Rva002ED5C0VptrZeroObject@@UBE_NABVObject@@@Z=?j_0001923b@@YAXXZ")
#pragma comment(linker, "/alternatename:?Allow@Rva0015B940VptrZeroObject@@UBE_NABVObject@@@Z=?j_0004b3f8@@YAXXZ")
#pragma comment(linker, "/alternatename:?Allow@Rva00160BB0VptrZeroObject@@UBE_NABVObject@@@Z=?j_00027273@@YAXXZ")
#pragma comment(linker, "/alternatename:?Allow@Rva0016AA20VptrZeroObject@@UBE_NABVObject@@@Z=?j_0003d569@@YAXXZ")
#pragma comment(linker, "/alternatename:?Allow@Rva00264A70VptrZeroObject@@UBE_NABVObject@@@Z=?j_00005afb@@YAXXZ")
