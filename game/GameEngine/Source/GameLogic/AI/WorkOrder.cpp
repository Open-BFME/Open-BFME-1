// cl: /DNDEBUG /MD /EHsc
// WorkOrder, one entry of an AIPlayer's TeamInQueue (Zero Hour AIPlayer.h).
//
// The constructor 0x001611A0 stores the four-slot table at 0x01096964. Its slots are the
// ILT entries 0x0002AA72, 0x0002D8E4, 0x00021152 and 0x00035D41, and tools/ilt_oracle.py
// confirms each of this class's names there: the deleting destructor 0x001611F0,
// LoadPostProcess 0x001611D0, GetSnapshotName 0x001611E0 (it returns "WorkOrder") and
// DoXfer 0x00161080. Evidence: identity_evidence/01096964-work-order.md.

#include "../../../../Libraries/Source/xfer/xfer.h"
#include "../../Common/System/snapshot.h"

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/ObjectID.h"

class ThingTemplate;

class BfmeSeedTarget;
// Transfers a template by its name (ILT 0x000353C8).
void bfmeHandOver_000353C8(BfmeSeedTarget *target, void *item);
class MidVirtualSlot90Receiver;
// Transfers an ObjectID (ILT 0x0000C9B4).
Xfer &Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *value);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPlayer.h
class WorkOrder : public Snapshot
{
public:
	WorkOrder();
	virtual ~WorkOrder();

protected:
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer(Xfer &xfer);

public:
	const ThingTemplate *m_thing;		// +0x04
	ObjectID m_factoryID;				// +0x08
	WorkOrder *m_next;					// +0x0C
	Int m_numCompleted;					// +0x10
	Int m_numRequired;					// +0x14
	Bool m_required;					// +0x18
	Bool m_isResourceGatherer;			// +0x19
};

struct XferVersion : public Xfer::Version
{
	XferVersion(unsigned char v)
	{
		data[0] = v;
		data[1] = v;
	}
};

// ??0WorkOrder@@QAE@XZ
WorkOrder::WorkOrder()
	: m_thing(0), m_factoryID(INVALID_ID), m_next(0), m_numCompleted(0), m_numRequired(1),
	  m_isResourceGatherer(false)
{
}

// ??1WorkOrder@@UAE@XZ
WorkOrder::~WorkOrder()
{
}

// ?LoadPostProcess@WorkOrder@@MAEXXZ
void WorkOrder::LoadPostProcess()
{
}

// ?GetSnapshotName@WorkOrder@@MAEPBDXZ
const char *WorkOrder::GetSnapshotName()
{
	return "WorkOrder";
}

// ?DoXfer@WorkOrder@@MAEXAAVXfer@@@Z
void WorkOrder::DoXfer(Xfer &xfer)
{
	if (xfer.IsLightCRC())
		return;

	XferVersion version(1);
	xfer == version;

	bfmeHandOver_000353C8((BfmeSeedTarget *)&xfer, &m_thing);
	Rva0010C3C0((MidVirtualSlot90Receiver *)&xfer, &m_factoryID);
	xfer == m_numCompleted;
	xfer == m_numRequired;
	xfer == m_required;
	xfer == m_isResourceGatherer;
}
