#ifndef BFME_UNPOOLED_DELETE_H
#define BFME_UNPOOLED_DELETE_H

// Include after GameMemory.h.
//
// The reference MemoryPoolObject::deleteInstance returns the block with
// MemoryPool::freeBlock. BFME does not pool these objects: it deletes them
// through their virtual destructor, and nothing defines freeBlock.

class __declspec( novtable ) UnpooledObject
{
public:
	virtual ~UnpooledObject();
};

inline void deleteUnpooled( MemoryPoolObject *object )
{
	delete (UnpooledObject *)(void *)object;
}

#endif
