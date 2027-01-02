// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// EmotionSystem dtor, slot 0 of vtable 0x010EA8D4. Filed as
// SupplyCenterProductionExitUpdate module data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md

#include <vector>

#include "../../../../../Include/Common/ScalarTypes/Bool.h"
#include "../../../../../../Libraries/Source/subsystem/SubsystemInterface.h"

class EmotionTrackerUpdateEntry
{
public:
	~EmotionTrackerUpdateEntry();
};

class EmotionSystem : public SubsystemInterface
{
public:
	virtual ~EmotionSystem();
	virtual void init();
	virtual void reset();
	virtual void update();

private:
	std::vector<EmotionTrackerUpdateEntry *> m_entries;
	std::vector<unsigned int> m_values;
};

// ??1EmotionSystem@@UAE@XZ
EmotionSystem::~EmotionSystem()
{
	for (std::vector<EmotionTrackerUpdateEntry *>::iterator it = m_entries.begin(); it != m_entries.end(); ++it)
		delete *it;
}
