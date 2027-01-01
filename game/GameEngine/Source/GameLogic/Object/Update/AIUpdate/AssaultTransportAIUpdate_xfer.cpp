// cl: /DNDEBUG /MD /EHsc
// Retail 0x002B44E0: AssaultTransportAIUpdate's BFME Xfer override.
//
// Identity is established independently of the byte shape: the constructor
// at 0x002B46F0 installs 0x010C6120 at the primary view, and that complete
// table's slot 3 thunk 0x0001A983 jumps to 0x002B44E0.  The constructor stores
// m_currentMembers at +0x398 and the retail body serializes the object fields
// beginning at +0x344.

#include "../../../../../../Libraries/Source/xfer/xfer.h"

typedef int ObjectID;
#include "../../../../../Include/Common/ScalarTypes.h"

#include "../../../../../../Libraries/Source/WWVegas/WWMath/coord3d.h"

enum AssaultStateTypes
{
	ASSAULT_STATE_VALUE_0 = 0,
	ASSAULT_STATE_VALUE_1 = 1
};

class BfmeSeedTarget;

// The retail base serializer is called through ILT 0x00043441, the ledger's
// 5-byte row ?j_00043441@@YAXXZ (game/gen_small/thunks_032.cpp), as
// tools/callees.py 0x2b44e0 273 prints.  Nothing defines the pinned
// ?bfmeAccept@Gen_002B5250@@AAEXPAVBfmeSeedTarget@@@Z, so xfer names the
// thunk through a raw pointer bridge that keeps the thiscall shape.  This
// class has the proven 0x344-byte base span only to keep the derived
// object's field offsets honest; it emits no vtable.
void j_00043441();
class Gen_002B5250
{
private:
	friend class AssaultTransportAIUpdate;

	unsigned char m_base[0x340];

	// The constructor's primary view is the inherited polymorphic subobject;
	// keeping that vptr in this base leaves the derived fields at +0x344.
	virtual void baseSlot00() = 0;
	virtual void baseSlot01() = 0;
	virtual void baseSlot02() = 0; // xfer follows at primary slot 3
};

// Existing ILT 0x0000C9B4: canonical ObjectID transfer helper.  Its ABI is
// cdecl(receiver, pointer), and the target body calls it once per member ID and
// once for the designated target.
class Xfer; class MidVirtualSlot90Receiver;
Xfer & Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *context);

class AssaultTransportAIUpdate : public Gen_002B5250
{
protected:
	virtual void xfer(Xfer *xfer);

private:
	ObjectID m_memberIDs[10];
	bool m_memberHealing[10];
	bool m_newMember[10];
	Coord3DBase m_attackMoveGoalPos;
	ObjectID m_designatedTarget;
	AssaultStateTypes m_state;
	UnsignedInt m_framesRemaining;
	int m_currentMembers;
	bool m_isAttackMove;
	bool m_isAttackObject;
	bool m_newOccupantsAreNewMembers;
};

// ?xfer@AssaultTransportAIUpdate@@MAEXPAVXfer@@@Z
void AssaultTransportAIUpdate::xfer(Xfer *xfer)
{
	union
	{
		void (*raw)(void);
		void (Gen_002B5250::*typed)(BfmeSeedTarget *);
	} accept;
	accept.raw = &j_00043441;
	(this->*accept.typed)(reinterpret_cast<BfmeSeedTarget *>(xfer));
	if (xfer->IsLightCRC())
		return;

	{
		Xfer::Version version;
		version.data[0] = 1;
		version.data[1] = 1;
		*xfer == version;
	}
	*xfer == m_currentMembers;

	{
		for (int i = 0; i < m_currentMembers; ++i)
		{
			Rva0010C3C0(
				reinterpret_cast<MidVirtualSlot90Receiver *>(xfer), &m_memberIDs[i]);
			*xfer == m_memberHealing[i];
		}
	}

	*xfer == m_attackMoveGoalPos;
	Rva0010C3C0(
		reinterpret_cast<MidVirtualSlot90Receiver *>(xfer), &m_designatedTarget);

	int state = (int)m_state;
	*xfer == state;
	m_state = (AssaultStateTypes)state;

	*xfer == m_framesRemaining;
	*xfer == m_isAttackMove;
	*xfer == m_isAttackObject;
	*xfer == m_newOccupantsAreNewMembers;
}
