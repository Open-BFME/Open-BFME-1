// The Gen_00168910::bfmeSeed caller reaches this body through ILT 0x0004B53D.
// The body transfers two TeamInQueue lists and the remaining object fields.

#include "../../../Include/Common/ScalarTypes.h"





struct BfmeXferVersion
{
	BfmeXferVersion(UnsignedByte version, UnsignedByte currentVersion) :
		m_version(version), m_currentVersion(currentVersion)
	{
	}

	UnsignedByte m_version;
	UnsignedByte m_currentVersion;
};

struct BfmeXferException
{
	char *m_text;
	Int m_tag;
};

struct BfmeNode_00161220
{
	void *m_vptr;
	BfmeNode_00161220 *m_next04;
	BfmeNode_00161220 *m_previous08;
	BfmeNode_00161220 *m_next0C;
	BfmeNode_00161220 *m_previous10;
	UnsignedInt m_value14;
	UnsignedByte m_value18;
	UnsignedByte m_pad19[3];
	UnsignedInt m_value1C;
	UnsignedInt m_value20;
	UnsignedInt m_value24;
	UnsignedByte m_value28;
	UnsignedByte m_value29;
	UnsignedByte m_value2A;
	UnsignedByte m_pad2B;
	UnsignedInt m_value2C;

	Bool isInList04(BfmeNode_00161220 **head) const
	{
		return *head == this || m_next04 != 0 || m_previous08 != 0;
	}

	void prepend04(BfmeNode_00161220 **head)
	{
		m_previous08 = *head;
		if (*head)
			(*head)->m_next04 = this;
		*head = this;
	}

	Bool isInList0C(BfmeNode_00161220 **head) const
	{
		return *head == this || m_next0C != 0 || m_previous10 != 0;
	}

	void prepend0C(BfmeNode_00161220 **head)
	{
		m_previous10 = *head;
		if (*head)
			(*head)->m_next0C = this;
		*head = this;
	}
};

struct BfmeContext_00168910
{
	UnsignedByte m_pad00[0x24];
	UnsignedInt m_value24;
};

class BfmeSeedTarget
{
public:
	virtual void slot00();
	virtual Bool isLoading();
	virtual Bool isStoring();
	virtual void slot03();
	virtual Bool skipTransfer();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void xferVersion(BfmeXferVersion *version);
	virtual void slot11();
	virtual void xferSnapshot(void *snapshot);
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
	virtual void xferObjectID(void *value);
	virtual void slot25();
	virtual void slot26();
	virtual void xferString(void *value);
	virtual void slot28();
	virtual void xferInt(Int *value);
	virtual void xferUnsignedInt(UnsignedInt *value);
	virtual void xferUnsignedShort(UnsignedShort *value);
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void xferBool(Bool *value);
};

class Xfer; class MidVirtualSlot90Receiver;
extern Xfer & Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *value);
class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};

// The XferException throw record at VA 0x011DFE5C is recorded as
// ?g_guardTargetTypeThrowInfo@@3HA. A throw expression would mint the compiler's
// private name for it, so the exception is built in eight bytes of stack
// storage and thrown through the recorded name.
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;
struct XferErrorStorage { char *text; int tag; };
#define THROW_XFER_EXCEPTION(args) do { XferErrorStorage xferErrorStorage; \
	((XferException *)&xferErrorStorage)->XferException::XferException args; \
	_CxxThrowException(&xferErrorStorage, &g_guardTargetTypeThrowInfo); } while (0)
// Retail TeamInQueue vftable (0x01096940); clearNode stamps it into each node.
// Named directly, so no stand-in spelling can hide a wrong reference.
extern "C" void *__identifier("??_7TeamInQueue@@6B@")[];
extern void j_0002fee6();
extern "C" void __identifier("?Rva0010BDE0@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z")() throw(...);

typedef void (__cdecl *BfmeFieldXfer)(BfmeSeedTarget *target, void *value);

static BfmeNode_00161220 *bfmeNext04(BfmeNode_00161220 *node)
{
	typedef BfmeNode_00161220 *(BfmeNode_00161220::*Function)();
	union
	{
		void (*raw)(void);
		Function member;
	} fn;
	fn.raw = j_0002fee6;
	return (node->*fn.member)();
}

// ILT 0x00008224 is recorded as TeamInQueue::dlink_next_TeamReadyQueue; the
// node is the TeamInQueue seen through this TU's own layout.
class TeamInQueue
{
public:
	TeamInQueue *dlink_next_TeamReadyQueue() const;
};

static BfmeNode_00161220 *bfmeNext0C(BfmeNode_00161220 *node)
{
	return (BfmeNode_00161220 *)((TeamInQueue *)node)->dlink_next_TeamReadyQueue();
}

class Gen_00168910
{
private:
	void bfmeAccept(BfmeSeedTarget *target);

	void *m_vptr;
	BfmeNode_00161220 *m_list04;
	BfmeNode_00161220 *m_list08;
	BfmeContext_00168910 *m_context0C;
	UnsignedByte m_readyToBuildTeam;
	UnsignedByte m_readyToBuildStructure;
	UnsignedByte m_pad12[2];
	Int m_teamTimer;
	Int m_structureTimer;
	Int m_field1C;
	Int m_field20;
	Int m_field24;
	Int m_field28;
	Int m_field2C;
	Int m_field30;
	Int m_field34;
	UnsignedByte m_pad38[8];
	Int m_field40;
	Int m_field44;
	Int m_field48;
	Int m_field4C;
	Int m_field50;
	Int m_field54;
	UnsignedByte m_pad58[8];
	Int m_field60;
	UnsignedByte m_field64;
	UnsignedByte m_field65;
	UnsignedByte m_pad66[2];
	Int m_field68;
	Int m_field6C;
	UnsignedByte m_field70[4];
	UnsignedByte m_field74[4];
	UnsignedByte m_item78;
	UnsignedByte m_pad79[3];
	UnsignedByte m_item7C;
	UnsignedByte m_pad7D[3];
	UnsignedByte m_item80;
	UnsignedByte m_pad81[3];
	UnsignedByte m_item84;
	UnsignedByte m_pad85[3];
	UnsignedByte m_item88;
	UnsignedByte m_pad89[3];
	UnsignedByte m_item8C;
	UnsignedByte m_pad8D[3];
	UnsignedByte m_item90;
	UnsignedByte m_pad91[3];
	UnsignedByte m_item94;

	static void clearNode(BfmeNode_00161220 *node)
	{
		node->m_vptr = __identifier("??_7TeamInQueue@@6B@");
		node->m_next04 = 0;
		node->m_previous08 = 0;
		node->m_next0C = 0;
		node->m_previous10 = 0;
		node->m_value14 = 0;
		node->m_value18 = 0;
		node->m_value1C = 0;
		node->m_value20 = 0;
		node->m_value24 = 0;
		node->m_value28 = 0;
		node->m_value29 = 0;
		node->m_value2A = 0;
		node->m_value2C = 0;
	}
};

void Gen_00168910::bfmeAccept(BfmeSeedTarget *target)
{
	if (target->skipTransfer())
		return;

	BfmeXferVersion version(1, 2);

	target->xferVersion(&version);
	(void)&Rva0010C3C0((MidVirtualSlot90Receiver *)target, m_field70);

	UnsignedShort firstCount = 0;
	BfmeNode_00161220 *node;
	node = m_list04;
	while (node)
	{
		++firstCount;
		if (node == 0)
			break;
		node = bfmeNext04(node);
	}
	target->xferUnsignedShort(&firstCount);

	if (target->isStoring())
	{
		for (node = m_list04; node; )
		{
			target->xferSnapshot(node);
			if (node == 0)
				break;
			node = bfmeNext04(node);
		}
	}
	else
	{
		if (m_list04 != 0)
		{
			THROW_XFER_EXCEPTION((5, 0));
		}

		for (UnsignedShort i = 0; i < firstCount; ++i)
		{
			node = (BfmeNode_00161220 *)::operator new(0x30);
			if (node)
				clearNode(node);
			else
				node = 0;
			if (!node->isInList04(&m_list04))
				node->prepend04(&m_list04);
			target->xferSnapshot(node);
		}

		BfmeNode_00161220 *previous = 0;
		for (node = m_list04; node; )
		{
			BfmeNode_00161220 *originalNext = node->m_previous08;
			node->m_previous08 = node->m_next04;
			node->m_next04 = originalNext;
			previous = node;
			node = originalNext;
		}
		m_list04 = previous;
	}

	UnsignedShort secondCount = 0;
	node = m_list08;
	while (node)
	{
		++secondCount;
		if (node == 0)
			break;
		node = bfmeNext0C(node);
	}
	target->xferUnsignedShort(&secondCount);

	if (target->isStoring())
	{
		for (node = m_list08; node; )
		{
			target->xferSnapshot(node);
			if (node == 0)
				break;
			node = bfmeNext0C(node);
		}
	}
	else
	{
		if (m_list08 != 0)
		{
			THROW_XFER_EXCEPTION((5, 0));
		}

		for (UnsignedShort i = 0; i < secondCount; ++i)
		{
			node = (BfmeNode_00161220 *)::operator new(0x30);
			if (node)
				clearNode(node);
			else
				node = 0;
			if (!node->isInList0C(&m_list08))
				node->prepend0C(&m_list08);
			target->xferSnapshot(node);
		}

		BfmeNode_00161220 *previous = 0;
		for (node = m_list08; node; )
		{
			BfmeNode_00161220 *originalNext = node->m_previous10;
			node->m_previous10 = node->m_next0C;
			node->m_next0C = originalNext;
			previous = node;
			node = originalNext;
		}
		m_list08 = previous;
	}

	UnsignedInt contextValue = m_context0C->m_value24;
	target->xferUnsignedInt(&contextValue);
	if (contextValue != m_context0C->m_value24)
	{
		THROW_XFER_EXCEPTION((5, 0));
	}

	target->xferBool((Bool *)&m_readyToBuildTeam);
	target->xferBool((Bool *)&m_readyToBuildStructure);
	target->xferUnsignedInt((UnsignedInt *)&m_teamTimer);
	target->xferUnsignedInt((UnsignedInt *)&m_structureTimer);
	target->xferUnsignedInt((UnsignedInt *)&m_field20);
	target->xferUnsignedInt((UnsignedInt *)&m_field24);
	target->xferUnsignedInt((UnsignedInt *)&m_field1C);
	(void)&Rva0010C3C0((MidVirtualSlot90Receiver *)target, m_field74);
	target->xferUnsignedInt((UnsignedInt *)&m_field28);
	((BfmeFieldXfer)__identifier("?Rva0010BDE0@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z"))(target, &m_field2C);
	target->xferUnsignedInt((UnsignedInt *)&m_field30);
	target->xferObjectID(&m_field34);
	target->xferBool((Bool *)&m_field40);
	target->xferString(&m_field44);
	UnsignedInt *field = (UnsignedInt *)&m_field48;
	Int fieldCount = 2;
	for (; fieldCount != 0; --fieldCount)
	{
		(void)&Rva0010C3C0((MidVirtualSlot90Receiver *)target, field);
		++field;
	}
	(void)&Rva0010C3C0((MidVirtualSlot90Receiver *)target, &m_field50);
	target->xferUnsignedInt((UnsignedInt *)&m_field60);
	target->xferBool((Bool *)&m_field64);
	target->xferBool((Bool *)&m_field65);
	target->xferUnsignedInt((UnsignedInt *)&m_field68);
	target->xferObjectID(&m_field54);
	if (version.m_currentVersion >= 2)
		target->xferInt(&m_field6C);
}
