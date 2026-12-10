// cl: /DNDEBUG /MD /O2 /EHsc
// Clean C++ reconstruction of PlayerList::xfer().

#include "../../../Include/Common/ScalarTypes.h"
// ?_CxxThrowException@@YGXPAX0@Z is pinned at 0x009F6D00 (symbols.csv), the 6-byte ILT that game/gen_small/imports_000.cpp already defines as ?ji_009f6d00@@YAXXZ (matched gen-thunk, route 0x009F6D00 = 6 B ?ji_009f6d00@@YAXXZ); nothing defines the name. Bind the call there.
#pragma comment(linker, "/alternatename:?_CxxThrowException@@YGXPAX0@Z=?ji_009f6d00@@YAXXZ")


struct XferVersion
{
	UnsignedByte m_version;
	UnsignedByte m_currentVersion;
};

class Snapshot;

class Xfer
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void xferVersion(XferVersion *);
	virtual void slot11();
	virtual void xferSnapshot(Snapshot *);
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void xferInt(int *);
};

class Player;

class PlayerList
{
public:
	virtual void xfer(Xfer *xfer);

private:
	Player *m_local;
	int m_playerCount;
	Player *m_players[32];
};

struct BfmeFormattedText
{
	char *m_text;
	int m_tag;
};

union PlayerListXferLocal
{
	XferVersion version;
	BfmeFormattedText error;
};

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;

void PlayerList::xfer(Xfer *xfer)
{
	PlayerListXferLocal local;
	local.version.m_version = 1;
	local.version.m_currentVersion = 1;
	xfer->xferVersion(&local.version);

	int playerCount = m_playerCount;
	xfer->xferInt(&playerCount);
	if (playerCount != m_playerCount)
	{
		((XferException *)&local.error)->XferException::XferException(5, 0);
		_CxxThrowException(&local.error, &g_guardTargetTypeThrowInfo);
	}

	for (int i = 0; i < playerCount; ++i)
		xfer->xferSnapshot(reinterpret_cast<Snapshot *>(m_players[i]));
}
