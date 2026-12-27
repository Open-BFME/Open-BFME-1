// cl: /DNDEBUG /MD /EHsc /O2
// Command's constructor (retail RVA 0x000CBAF0, 30 bytes) and destructor
// (retail RVA 0x000CBB40, 7 bytes).
//
// Identity: the class's Snapshot name getter (slot 2 of its table at VA 0x01083D34)
// returns the literal "Command", and ilt_oracle confirms ??0Command@@QAE@XZ,
// ??1Command@@UAE@XZ and ??_GCommand@@UAEPAXI@Z exactly. Player holds one by
// value and its constructor 0x000DD980 installs the same table.
//
// The constructor stores the table and the fields; the destructor only
// restores Snapshot's table (VA 0x01073744). The three Snapshot overrides live
// at their own addresses and are only declared here.

#include "../System/snapshot.h"

extern "C" void __identifier("?bfmeSeed@Gen_000C7C40@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva000CBB30Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva000CBB20Noop@@YAXXZ")() throw(...);
class Command : public Snapshot
{
public:
	Command();
	virtual ~Command();

protected:
	virtual void LoadPostProcess()
	{
		union { void (*symbol)(); void (Command::*member)(); } call;
		call.symbol = &__identifier("?Rva000CBB20Noop@@YAXXZ");
		(this->*call.member)();
	}
	virtual const char *GetSnapshotName()
	{
		union { void (*symbol)(); const char * (Command::*member)(); } call;
		call.symbol = &__identifier("?name@Rva000CBB30Named@@QBEPBDXZ");
		return (this->*call.member)();
	}
	virtual void DoXfer(Xfer &xfer)
	{
		union { void (*symbol)(); void (Command::*member)(Xfer &); } call;
		call.symbol = &__identifier("?bfmeSeed@Gen_000C7C40@@QAEXPAVBfmeSeedTarget@@@Z");
		(this->*call.member)(xfer);
	}

private:
	int m_04;
	int m_08;
	int m_0C;
	int m_10;
	int m_14;
};

Command::Command()
	: m_04(100), m_08(0), m_0C(0), m_10(0), m_14(0)
{
}

Command::~Command()
{
}
