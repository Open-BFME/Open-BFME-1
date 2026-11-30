// cl: /DNDEBUG /MD /O2 /EHsc /D_STLP_USE_STATIC_LIB
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include <list>

struct XferVersion
{
	unsigned char m_version;
	unsigned char m_currentVersion;
	unsigned short m_padding;
};

class BfmeSeedTarget;


// Retail ILT 0x000044C1 (targets/game/reverse/functions.csv, gen-thunk row
// ?j_000044c1@@YAXXZ) is a 5-byte `jmp 0x6b2080`, i.e. RVA 0x002B2080, which
// the ledger matches as
// ?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z
// (game/GameEngine/Source/GameLogic/AI/Gen002B2080Handle.cpp). Only the one
// member is spelled here, so no layout of that class is imported; the caller
// passes its own `this` and the same pointer the ILT took, exactly as retail
// does (ecx + one pushed argument, `ret 4` on the callee side).
class FlagPairTarget;

class Gen002B2080
{
public:
	void handle(FlagPairTarget *target);
};

class BfmeSubAccept_00029DAC
{
public:
	void bfmeAccept(BfmeSeedTarget *target);
// Nothing defines this name; its pin is the five-byte ILT ?j_00029dac@@YAXXZ
// (game/gen_small/thunks_020.cpp, matched gen-thunk, target 0x006d9b90), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeAccept@BfmeSubAccept_00029DAC@@QAEXPAVBfmeSeedTarget@@@Z=?j_00029dac@@YAXXZ")


private:
	unsigned char m_pad[8];
};

class Xfer
{
public:
	virtual ~Xfer();
	virtual bool isLoading();
	virtual bool isSaving();
	virtual bool isCRC();
	virtual bool isLightCRC();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual Xfer &xferVersion(XferVersion *version);
	virtual Xfer &xferTypeName(const char *const &name);
	virtual void slot12();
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
	virtual Xfer &xferUnsignedInt(unsigned int *value);
	virtual Xfer &xferInt(int *value);
};

struct BfmeFormattedText
{
	char *text;
	int tag;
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
 class MidVirtualSlot90Receiver;
Xfer & Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *context);

class BroadcastStealthUpdate
{
protected:
	virtual void xfer(Xfer *xfer);

private:
	unsigned char m_pad[0x1c];
	BfmeSubAccept_00029DAC m_bfmeSub0;
	_STL::list<void *> m_broadcastObjects;
	unsigned int m_broadcastObjectCount;
	_STL::list<int> m_pendingObjects;
};

// ?xfer@BroadcastStealthUpdate@@MAEXPAVXfer@@@Z
void BroadcastStealthUpdate::xfer(Xfer *xfer)
{
	((Gen002B2080 *)this)->handle((FlagPairTarget *)xfer);
	if (xfer->isLightCRC())
		return;

	XferVersion version;
	version.m_version = 1;
	version.m_currentVersion = 2;
	xfer->xferVersion(&version);
	if (version.m_currentVersion >= 2)
		m_bfmeSub0.bfmeAccept((BfmeSeedTarget *)xfer);

	int value;
	if (xfer->isSaving())
	{
		xfer->xferInt((int *)&m_broadcastObjectCount);
		_STL::list<void *>::_Node *node =
			(_STL::list<void *>::_Node *)m_broadcastObjects._M_node._M_data->_M_next;
		while (node != m_broadcastObjects._M_node._M_data)
		{
			value = *(int *)((char *)node->_M_data + 0x74);
			Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, &value);
			node = (_STL::list<void *>::_Node *)node->_M_next;
		}
	}
	else
	{
		if (!m_broadcastObjects.empty())
		{
			throw XferException(5, 0);
		}

		xfer->xferInt((int *)&m_broadcastObjectCount);
		for (unsigned int i = 0; i < m_broadcastObjectCount; ++i)
		{
			Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, &value);
			m_pendingObjects.push_back(value);
		}
	}
}
