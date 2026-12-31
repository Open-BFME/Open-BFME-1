#ifndef BFME_UNPOOLED_HOLDER_H
#define BFME_UNPOOLED_HOLDER_H

#include "bfme_unpooled_delete.h"

// Include after GameMemory.h.
//
// Scope guard like the reference MemoryPoolObjectHolder, whose destructor calls
// deleteInstance and with it the undefined MemoryPool::freeBlock.
class UnpooledObjectHolder
{
public:
	__forceinline explicit UnpooledObjectHolder( MemoryPoolObject *object = NULL ) : m_object( object ) { }
	__forceinline void hold( MemoryPoolObject *object ) { m_object = object; }
	__forceinline void release() { m_object = NULL; }
	__forceinline ~UnpooledObjectHolder() { deleteUnpooled( m_object ); }

private:
	MemoryPoolObject *m_object;
};

#endif
