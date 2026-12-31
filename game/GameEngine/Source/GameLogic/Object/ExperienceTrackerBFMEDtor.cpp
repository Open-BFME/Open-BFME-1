// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

class Object;
class Xfer;
class AsciiString;

#include "../../../../Libraries/Source/string/StringBase.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../../Include/Common/bfme_table_slot.h"
// Retail table 0x0109C990: deleting destructor, 0x001B2090, 0x001B2370, xfer 0x001B2130.
extern "C" void __identifier("?bfmeForward@Gen_001B2090@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001b2370@@QAEIXZ")() throw(...);

class BfmeThingEFE
{
public:
	virtual ~BfmeThingEFE();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	virtual ~Snapshot() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void xfer(Xfer *xfer) = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ExperienceTracker.h
class ExperienceTracker : public Snapshot
{
public:
	virtual ~ExperienceTracker();
	BFME_TABLE_SLOT( tableSlot01, Snapshot, "?bfmeForward@Gen_001B2090@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Snapshot, "?m@Gen_001b2370@@QAEIXZ" )
	virtual void xfer(Xfer *xfer);

private:
	Object *m_parent;
	AsciiString m_levelName;
	float m_currentExperience;
	int m_currentLevel;
	int m_unknown14;
	int m_experienceSink;
	float m_experienceScalar;
	int m_unknown20;
	bool m_unknown24;
	unsigned char m_padding25[3];
	int m_scalarIndex;
	BfmeThingEFE *m_scalarTable;
};

ExperienceTracker::~ExperienceTracker()
{
	if (m_scalarTable)
		delete m_scalarTable;
	m_scalarTable = 0;
}
