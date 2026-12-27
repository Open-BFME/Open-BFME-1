// cl: /DNDEBUG /MD
// Retail 0x000EFB00: cdecl xfer of a pointer-header int set (BfmeObjectIDTree).
// Strings: "std::set" at 0x01085E5C and "Set must be empty on load" at 0x01085E3C.

struct XferVersion
{
	unsigned char m_version;
	unsigned char m_currentVersion;
};

struct BfmeInsertResult
{
	void *m_iterator;
	bool m_inserted;
};

struct RbNode
{
	int m_color;
	RbNode *m_parent;
	RbNode *m_left;
	RbNode *m_right;
	int m_value;
};

class BfmeObjectIDTree
{
public:
	RbNode *m_header;
	unsigned int m_size;
};

// insertUnique is reached through ILT 0x000499F9, the ledger's 5-byte row
// ?j_000499f9@@YAXXZ. The call names the matched body behind it
// through a raw pointer bridge that keeps the thiscall shape.
extern "C" void __identifier("?insert_unique@?$_Rb_tree@W4Rva000EEC50Key@@W41@U?$_Identity@W4Rva000EEC50Key@@@_STL@@U?$less@W4Rva000EEC50Key@@@3@V?$allocator@W4Rva000EEC50Key@@@3@@_STL@@QAE?AU?$pair@U?$_Rb_tree_iterator@W4Rva000EEC50Key@@U?$_Nonconst_traits@W4Rva000EEC50Key@@@_STL@@@_STL@@_N@2@ABW4Rva000EEC50Key@@@Z")();
typedef BfmeInsertResult (BfmeObjectIDTree::*BfmeObjectIDTreeInsertUnique)(const int &id);

class Xfer
{
public:
	virtual ~Xfer();
	virtual bool IsLoading();
	virtual bool IsStoring();
	virtual void slot03();
	virtual void slot04();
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
};

namespace _STL {
struct _Rb_tree_node_base;
template <class T>
struct _Rb_global
{
	static _Rb_tree_node_base *_M_increment(_Rb_tree_node_base *);
};
}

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
 class MidVirtualSlot90Receiver;
Xfer & Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *context);

Xfer *xferObjectIDSet(Xfer *xfer, BfmeObjectIDTree *tree)
{
	Xfer *x = xfer;
	BfmeObjectIDTree *t = tree;

	XferVersion version;
	version.m_version = 1;
	version.m_currentVersion = 1;
	x->xferVersion(&version);

	unsigned int count = t->m_size;
	x->xferTypeName("std::set").xferUnsignedInt(&count);

	if (x->IsStoring())
	{
		RbNode *sent = t->m_header;
		RbNode *node = sent->m_left;
		while (node != sent)
		{
			Rva0010C3C0((MidVirtualSlot90Receiver *)x, &node->m_value);
			node = (RbNode *)_STL::_Rb_global<bool>::_M_increment(
				(_STL::_Rb_tree_node_base *)node);
		}
	}
	else
	{
		if (t->m_size != 0)
		{
			THROW_XFER_EXCEPTION((4, "Set must be empty on load"));
		}
		union { void (*raw)(void); BfmeObjectIDTreeInsertUnique typed; } insertUnique;
		insertUnique.raw = &__identifier("?insert_unique@?$_Rb_tree@W4Rva000EEC50Key@@W41@U?$_Identity@W4Rva000EEC50Key@@@_STL@@U?$less@W4Rva000EEC50Key@@@3@V?$allocator@W4Rva000EEC50Key@@@3@@_STL@@QAE?AU?$pair@U?$_Rb_tree_iterator@W4Rva000EEC50Key@@U?$_Nonconst_traits@W4Rva000EEC50Key@@@_STL@@@_STL@@_N@2@ABW4Rva000EEC50Key@@@Z");
		while (count)
		{
			--count;
			int value;
			Rva0010C3C0((MidVirtualSlot90Receiver *)x, &value);
			(t->*insertUnique.typed)(value);
		}
	}
	return x;
}
