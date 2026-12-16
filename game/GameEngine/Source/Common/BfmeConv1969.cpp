// cl: /DNDEBUG /MD /EHsc
#include "../GameLogic/command_source_type.h"

class BfmeStateESE
{
public:
	virtual void bfmeSlot00ESE();
	virtual void bfmeSlot01ESE();
	virtual void bfmeSlot02ESE();
	virtual void bfmeSlot03ESE();
	virtual void bfmeSlot04ESE();
	virtual float bfmeSlot05ESE();
};

extern float g_bfmeDefaultBU;

class BfmeThingESE
{
public:
	unsigned char m_bfmeHeadESE[0x74];
	int m_bfme74ESE;
	unsigned char m_bfmeMidESE[0x188];
	BfmeStateESE *m_bfmeStateESE;
};

class BfmeActionsESE
{
public:
	char bfmeCheckESE(void *owner, BfmeThingESE *thing, void *ctx);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000338d4@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeCheckESE@BfmeActionsESE@@QAEDPAXPAVBfmeThingESE@@0@Z=?j_000338d4@@YAXXZ")
};

// The retail global at 0x012ED700 is EA's `ActionManager *TheActionManager`
// (see game/GameEngine/Source/Common/System/game_engine_subsystems.h). This TU
// previously spelled it ?g_bfmeActionsESE@@3PAVBfmeActionsESE@@A; it now
// references the one canonical spelling and reads through this TU-local view of
// the pointee.
class ActionManager;
extern ActionManager *TheActionManager;

class BfmeHostESE
{
public:
	void bfmeStepESE(BfmeThingESE *thing, void *ctx);
	void bfmeDoAESE(BfmeThingESE *thing, void *ctx);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003c8cb@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeDoAESE@BfmeHostESE@@QAEXPAVBfmeThingESE@@PAX@Z=?j_0003c8cb@@YAXXZ")
	void bfmeDoBESE(BfmeThingESE *thing, void *ctx);

	unsigned char m_bfmeHeadESE[8];
	void *m_bfme08ESE;
	unsigned char m_bfmeMidESE[0x340];
	int m_bfme34cESE;
};

void BfmeHostESE::bfmeStepESE(BfmeThingESE *thing, void *ctx)
{
	BfmeStateESE *state = thing->m_bfmeStateESE;

	if (state != 0 && state->bfmeSlot05ESE() < g_bfmeDefaultBU)
	{
		void *owner = m_bfme08ESE;

		if (((BfmeActionsESE *)TheActionManager)->bfmeCheckESE(owner, thing, ctx))
		{
			m_bfme34cESE = thing->m_bfme74ESE;

			bfmeDoAESE(thing, ctx);
		}
	}

	if (m_bfme34cESE == 0)
		bfmeDoBESE(thing, ctx);
}

// The owner at BfmeHostESE+0x08. unidentified_001BFE20 is the address-derived
// name already pinned at its ILT 0x0000D3B9 (it reads Object+0x1FC).
class Object
{
public:
	void *unidentified_001BFE20() const;
};

// The same owner as read by 0x002C4910: only the dword at +0x04 is witnessed.
struct Rva002C4910Owner
{
	void *m_field00;
	void *m_field04;
};

// 0x002C4910 calls the protected virtual 0x002734B0 directly (ILT 0x0000BA2D),
// as a qualified call; the friend declaration gives this view that access.
class AIUpdateInterface
{
	friend class BfmeHostESE;

protected:
	virtual void bfmePrivateCommand38(void *first, CommandSourceType commandSource);
};

// The 4-byte local of 0x002C4910; its real type is unknown. Its inlined
// constructor is retail's guarded store of the owner's +0x04 dword into the
// slot. The destructor is empty, so the object's EH state has a NULL action.
class Rva002C4910OwnerSlot
{
public:
	Rva002C4910OwnerSlot(Rva002C4910Owner *owner)
	{
		if (owner->m_field04)
			m_value = owner->m_field04;
	}
	// ??1Rva002C4910OwnerSlot@@QAE@XZ absent-from-retail (empty, never referenced)
	~Rva002C4910OwnerSlot() {}

	void *m_value;
};

// Destructible local of the deleted code in 0x002C4910 (see below).
class Rva002C4910DeadLocal
{
public:
	// ??0Rva002C4910DeadLocal@@QAE@XZ absent-from-retail (dead code only)
	Rva002C4910DeadLocal() : m_text(0) {}
	// ??1Rva002C4910DeadLocal@@QAE@XZ absent-from-retail (dead code only)
	~Rva002C4910DeadLocal() { delete[] m_text; }

	char *m_text;
};

// Only the deleted code below refers to it; it is never defined.
void rva002C4910DeletedUse(Rva002C4910OwnerSlot *slot);

// Retail 0x002C4910, 86 bytes through RET 8 (ILT 0x000376C8, called by
// bfmeStepESE above). The EH registration is push-first with a `push ecx` slot
// and no state store; FuncInfo 0x00E03430 holds one NULL-action state and no
// try block. Nothing reads the slot after the guarded store. The `if (0)` block
// is the EH footprint of code the optimizer deleted: taking the slot object's
// address there keeps its storage and the store, and the destructible local
// keeps the frame. The deleted code itself cannot be recovered from the bytes.
void BfmeHostESE::bfmeDoBESE(BfmeThingESE *thing, void *ctx)
{
	if (((Object *)m_bfme08ESE)->unidentified_001BFE20() != 0)
	{
		Rva002C4910OwnerSlot ownerSlot((Rva002C4910Owner *)m_bfme08ESE);
		if (0)
		{
			Rva002C4910DeadLocal local;
			rva002C4910DeletedUse(&ownerSlot);
		}

		((AIUpdateInterface *)this)->AIUpdateInterface::bfmePrivateCommand38(
			thing, (CommandSourceType)(int)ctx);
	}
}
