// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Include

// Gen_006BC530 is W3DBuffLogic, the class TheBuffLogic points to. Its slots do
// nothing but call BuffLogic's; DoXfer adds a version record.

// The recorded name of its first table spells the base Snapshot.
#define BfmeSnapshotBase Snapshot
#include "GameLogic/BuffLogic.h"

Gen_006BC530::Gen_006BC530()
{
}

Gen_006BC530::~Gen_006BC530()
{
}

void Gen_006BC530::init() { GODupBase::init(); }
void Gen_006BC530::reset() { GODupBase::reset(); }
void Gen_006BC530::update() { GODupBase::update(); }
void Gen_006BC530::LoadPostProcess() { GODupBase::LoadPostProcess(); }

const char *Gen_006BC530::GetSnapshotName()
{
	return "W3DBuffLogic";
}

void Gen_006BC530::DoXfer( Xfer &xfer )
{
	XferVersionPair version;

	version.m_first = true;
	version.m_second = true;

	xfer.slot28( version );
	GODupBase::DoXfer( xfer );
}
