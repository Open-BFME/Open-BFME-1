// cl: /DNDEBUG /MD /EHsc

#include <new>

// Retail frees these four blocks through operator delete[]
// (??_V@YAXPAX@Z, 0x00881EF0), not the scalar operator delete at
// 0x00881EB0 -- a different 21-byte body.
void __cdecl operator delete[](void *block);
#include "../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?dup_007af1f0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?deleteInstance@Campaign@@QAEXXZ" )() throw( ... );

class BfmeShadowBufferOwnerBase
{
public:
	virtual ~BfmeShadowBufferOwnerBase() {}
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeShadowBufferOwnerBaseSlot01, BfmeShadowBufferOwnerBase, "?dup_007af1f0@@YAXXZ" )
	virtual void bfmeShadowBufferOwnerBaseSlot02() = 0;
};

class BfmeShadowRefCount
{
public:
	virtual void Delete_This();
	int m_refCount;

	void Release_Ref()
	{
		if (--m_refCount == 0)
			Delete_This();
	}
};

struct BfmeShadowBufferEntry
{
	BfmeShadowRefCount *resource;
	void *allocation0;
	void *allocation1;
	void *allocation2;
	unsigned int unreconstructed10;
	unsigned int unreconstructed14;
};

class BfmeVolumetricShadowBufferOwner : public BfmeShadowBufferOwnerBase
{
	unsigned char m_unreconstructed_004[ 0x64 ];
	BfmeVolumetricShadowBufferOwner **m_prevLink;
	BfmeVolumetricShadowBufferOwner *m_next;
	unsigned int m_unreconstructed_070;
	BfmeShadowRefCount *m_resource;
	int m_entryCount;
	BfmeShadowBufferEntry *m_entries;

public:
	virtual ~BfmeVolumetricShadowBufferOwner();
public:
	BFME_TABLE_SLOT( bfmeShadowBufferOwnerBaseSlot02, BfmeShadowBufferOwnerBase, "?deleteInstance@Campaign@@QAEXXZ" )
};

BfmeVolumetricShadowBufferOwner::~BfmeVolumetricShadowBufferOwner()
{
	if (m_next != 0)
		m_next->m_prevLink = m_prevLink;
	*m_prevLink = m_next;

	if (m_resource != 0)
		m_resource->Release_Ref();

	for (int i = 0; i < m_entryCount; ++i)
	{
		m_entries[i].resource->Release_Ref();
		::operator delete[](m_entries[i].allocation0);
		::operator delete[](m_entries[i].allocation1);
		::operator delete[](m_entries[i].allocation2);
	}

	::operator delete[](m_entries);
}
