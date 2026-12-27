// ?copyMembersToList@Rva00237FB0Owner@@QAEXPAV?$list@PAVObject@@V?$allocator@PAVObject@@@_STL@@@_STL@@@Z
//
// Retail 0x00237FB0 (413 bytes, ret 4): appends to the caller's list every contained member and
// then every live object whose ID is in the set at +0x30. After that it calls slot 40 of this
// interface for each contained member, walking a copy of the member list because that call may
// change it.
//
// The body sits among HordeContain's methods. ECX arrives at an interface 0xC4 bytes past the
// contain interface, whose slot 65 returns the member list, so this is the +0xE4 interface of
// that class. No caller proves the owner or a name; both keep the address.
//
// The list base destructor is visible but stays a call. That keeps the copy unaliased, as in
// retail. STLport's own node allocator is what keeps the exception state store before that call.
// stlport
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#include <hash_map>
#include <list>
#include <set>

class Object;

namespace _STL
{
template <> inline __declspec(noinline) _List_base<Object *, allocator<Object *> >::~_List_base()
{
	clear();
	_M_node.deallocate( _M_node._M_data, 1 );
}
}

typedef _STL::list<Object *> ObjectList;
typedef _STL::hash_map<unsigned int, Object *, _STL::hash<unsigned int>, _STL::equal_to<unsigned int> > ObjectPtrHash;

class GameLogic
{
public:
	__forceinline Object *findObjectByID( unsigned int id )
	{
		if( id == 0 )
			return 0;
		ObjectPtrHash::iterator it = m_objHash.find( id );
		if( it == m_objHash.end() )
			return 0;
		return (*it).second;
	}

	unsigned char m_head[ 0xb0 ];
	ObjectPtrHash m_objHash;
};
extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")

template <int N> class SlotRun : public SlotRun<N - 1>
{
public:
	virtual void unused( char (*)[ N ] ) = 0;
};
template <> class SlotRun<0>
{
};

class Rva00237FB0MemberSource : public SlotRun<65>
{
public:
	virtual const ObjectList &getMemberList() const = 0;	// slot 65
};

class Rva00237FB0Owner : public SlotRun<40>
{
public:
	virtual void applyMember( Object *member ) = 0;			// slot 40
	void copyMembersToList( ObjectList *output );

private:
	unsigned char m_unmodelled_04[ 0x30 - 0x04 ];
	_STL::set<int> m_memberIDs;								// +0x30
};

void Rva00237FB0Owner::copyMembersToList( ObjectList *output )
{
	const ObjectList &members = ((Rva00237FB0MemberSource *)((char *)this - 0xC4))->getMemberList();
	for( ObjectList::const_iterator it = members.begin(); it != members.end(); ++it )
		output->push_back( *it );

	for( _STL::set<int>::iterator id = m_memberIDs.begin(); id != m_memberIDs.end(); ++id )
	{
		Object *object = TheBfmeGameLogic->findObjectByID( *id );
		if( object != 0 )
			output->push_back( object );
	}

	ObjectList copy;
	for( ObjectList::const_iterator it = members.begin(); it != members.end(); ++it )
		copy.push_back( *it );
	for( ObjectList::iterator it = copy.begin(); it != copy.end(); ++it )
		applyMember( *it );
}
