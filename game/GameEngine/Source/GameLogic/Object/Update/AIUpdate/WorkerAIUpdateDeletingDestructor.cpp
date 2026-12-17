// cl: /DNDEBUG /MD /EHsc
//
// The module memory-pool declaration gives WorkerAIUpdate a protected virtual
// destructor.  The friend force function preserves that access and asks MSVC
// to emit the retail scalar deleting wrapper.

class WorkerAIUpdate;
void Force_WorkerAIUpdate_Deleting_Destructor(WorkerAIUpdate *update);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/WorkerAIUpdate.h
class WorkerAIUpdate
{
	friend void Force_WorkerAIUpdate_Deleting_Destructor(WorkerAIUpdate *update);

	// A unit-only ctor: constructing through it emits the vftable and ??_G.
	// ??0WorkerAIUpdate@@AAE@H@Z absent-from-retail
	explicit WorkerAIUpdate(int) {}

protected:
	virtual ~WorkerAIUpdate();
};

// symbols.csv pins this protected spelling at ILT 0x0003EFBD, which jumps to the
// matched ??1WorkerAIUpdate@@UAE@XZ (0x002C7A80, WorkerAIUpdateDestructorThunk.cpp).
// An empty stand-in defined here was a non-retail strong copy; bind the name
// to that row instead.
#pragma comment(linker, "/alternatename:??1WorkerAIUpdate@@MAE@XZ=??1WorkerAIUpdate@@UAE@XZ")

void Force_WorkerAIUpdate_Deleting_Destructor(WorkerAIUpdate *update)
{
	delete update;
	WorkerAIUpdate value(0);
}
