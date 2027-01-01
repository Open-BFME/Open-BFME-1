// cl: -Igame/GameEngine/Source/Common -Igame/GameEngine/Source/Common/System -Igame/Libraries/Source/WWVegas/WWLib -Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include
// GameStateMap's constructor: Zero Hour's empty body over two bases. See
// targets/game/reverse/identity_evidence/001129b0-gamestatemap-lifecycle.md.
#include "Lib/BaseType.h"
#include "../../../../../Libraries/Source/subsystem/SubsystemInterface.h"
#include "System/snapshot.h"

// The two tables under the names the DIR32 record holds, emitted with the
// destructor in BfmeConv1765.cpp. They are GameStateMap's:
// slots 1, 4 and 5 of the first reach its init, reset and update, and slot 3 of
// the second reaches its DoXfer.
extern "C" void *__identifier("??_7BfmeOwnCE@@6BSubsystemInterface@@@")[];	// 0x01089644
extern "C" void *__identifier("??_7BfmeOwnCE@@6BSnapshot@@@")[];			// 0x01089630

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameStateMap.h
class __declspec(novtable) GameStateMap : public SubsystemInterface, public Snapshot
{
public:
	GameStateMap(void);
	virtual ~GameStateMap(void);
};

// ??0GameStateMap@@QAE@XZ
GameStateMap::GameStateMap(void)
{
	*reinterpret_cast<void **>(static_cast<SubsystemInterface *>(this)) =
		__identifier("??_7BfmeOwnCE@@6BSubsystemInterface@@@");
	*reinterpret_cast<void **>(static_cast<Snapshot *>(this)) =
		__identifier("??_7BfmeOwnCE@@6BSnapshot@@@");
}
