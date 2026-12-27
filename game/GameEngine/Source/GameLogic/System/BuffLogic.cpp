// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Include

// GODupBase is BuffLogic, the base of TheBuffLogic: a Snapshot with a
// SubsystemInterface at +4 and no members of its own.

#include "GameLogic/BuffLogic.h"

GODupBase::GODupBase()
{
}

GODupBase::~GODupBase()
{
}

void GODupBase::init() {}
void GODupBase::reset() {}
void GODupBase::update() {}
void GODupBase::LoadPostProcess() {}

const char *GODupBase::GetSnapshotName()
{
	return "BuffLogic";
}

void GODupBase::DoXfer( Xfer &xfer )
{
	if( xfer.slot10() == 0 )
	{
		XferVersionPair version;

		version.m_first = true;
		version.m_second = true;

		xfer.slot28( version );
	}
}
