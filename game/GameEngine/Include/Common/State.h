#pragma once
// BFME 1's State, the base of every state machine state.
//
// Slots are those of retail's table at 0x01080770, which the matched constructor
// 0x000A19E0 installs. Names marked "thunk table" are confirmed by
// tools/ilt_oracle.py at the body's address; the others keep the address.
// Evidence: targets/game/reverse/identity_evidence/01080770-state-virtual-table.md
//
// Retail derives State from Snapshot, whose table ~State (0x000A1B30) restores.
// The first four slots are Snapshot's; they are declared here because the shared
// Snapshot header still carries Zero Hour's crc/xfer slots.

#include "Enums/StateReturnType.h"
#include "Enums/StateExitType.h"

class AsciiString;
class StateMachine;
class Xfer;

class State
{
public:
	State( StateMachine *machine, AsciiString name );
	virtual ~State();													// slot 0

protected:
	virtual void LoadPostProcess() {}									// slot 1, thunk table
	virtual const char *GetSnapshotName() = 0;							// slot 2
	virtual void DoXfer( Xfer &xfer ) = 0;								// slot 3

public:
	virtual StateReturnType onEnter() { return STATE_CONTINUE; }		// slot 4, thunk table
	virtual void onExit( StateExitType ) {}								// slot 5, thunk table
	virtual StateReturnType update() = 0;								// slot 6
	virtual bool isIdle() const { return false; }						// slot 7, thunk table
	virtual bool isAttack() const { return false; }						// slot 8, thunk table
	virtual bool isBusy() const { return false; }						// slot 9, thunk table
	virtual bool isEntering() const { return false; }					// slot 10, thunk table
	virtual bool isExiting() const { return false; }					// slot 11, thunk table
	virtual bool rva000A1AA0() const { return false; }					// slot 12
	virtual bool rva000A1AB0() const { return m_sleepTransitionPending; }	// slot 13
	virtual bool rva000A1AC0() const { return false; }					// slot 14
	virtual bool rva000A1AD0() const { return false; }					// slot 15
	virtual void rva000A1AE0() {}										// slot 16

private:
	// Three pointers of the transition vector, whose 12-byte elements ~State frees.
	class TransitionVector
	{
	public:
		TransitionVector() : m_begin( 0 ), m_end( 0 ), m_storageEnd( 0 ) {}

	private:
		void *m_begin;
		void *m_end;
		void *m_storageEnd;
	};

	unsigned int m_ID;					// +0x04
	unsigned int m_successStateID;		// +0x08
	unsigned int m_failureStateID;		// +0x0C
	TransitionVector m_transitions;		// +0x10
	StateMachine *m_machine;			// +0x1C
	bool m_sleepTransitionPending;		// +0x20
};
