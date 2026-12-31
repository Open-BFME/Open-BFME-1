#ifndef RETAIL_OVERRIDABLE_H
#define RETAIL_OVERRIDABLE_H

// Include before PreRTS.h, which reaches Common/Overridable.h itself. This takes
// its include guard, as subsystem_nine_slots.h does for SubsystemInterface.
//
// The reference defines the destructor and deleteOverrides inline, through
// MemoryPoolObject::deleteInstance and so the undefined MemoryPool::freeBlock.
// Both are only declared here: calls reach the matched bodies, 0x00094940 for
// the destructor and 0x000E6CC0 for deleteOverrides.

#ifdef _OVERRIDABLE_H_
#error retail_overridable.h must come before Common/Overridable.h
#endif
#define _OVERRIDABLE_H_

// PreRTS.h's own order up to GameMemory.h.
#include <windows.h>
#include "Lib/BaseType.h"
#include "Common/STLTypedefs.h"
#include "Common/Errors.h"
#include "Common/Debug.h"
#include "Common/AsciiString.h"
#include "Common/GameMemory.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable : public MemoryPoolObject
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( Overridable, "Overridable" )

private:
	Overridable *m_nextOverride;
	Bool m_isOverride;

public:
	Overridable() : m_nextOverride( NULL ), m_isOverride( false ) {}

	const Overridable *getNextOverride( void ) const { return m_nextOverride; }

	const Overridable *getFinalOverride( void ) const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	void setNextOverride( Overridable *nextOverridable ) { m_nextOverride = nextOverridable; }

	Overridable *friend_getNextOverride( void ) { return m_nextOverride; }

	Overridable *friend_getFinalOverride( void )
	{
		if (m_nextOverride)
			return m_nextOverride->friend_getFinalOverride();
		return this;
	}

	const Overridable *friend_getFinalOverride( void ) const
	{
		if (m_nextOverride)
			return m_nextOverride->friend_getFinalOverride();
		return this;
	}

	void markAsOverride( void ) { m_isOverride = true; }

	Overridable *deleteOverrides( void );
};

#endif
