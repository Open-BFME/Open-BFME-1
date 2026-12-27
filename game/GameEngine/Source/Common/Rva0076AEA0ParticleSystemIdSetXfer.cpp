// cl: /DNDEBUG /MD
// Retail 0x0076AEA0: byte-twin of 0x000EFB00 xferObjectIDSet (Rva000EFB00SetXfer.cpp).
// Same shape, two callees differ: the per-element xfer goes through
// BfmeParticleSystemXferHandle instead of bfmeCalcTGC, and the insert call
// goes through BfmeSub1028::bfmeFill1028 instead of BfmeObjectIDTree::insertUnique.
// Strings: "std::set" at 0x01085E5C and "Set must be empty on load" at 0x01085E3C
// (same constants as the twin -- shared string pool).

struct XferVersion
{
	unsigned char m_version;
	unsigned char m_currentVersion;
};

struct RbNode
{
	int m_color;
	RbNode *m_parent;
	RbNode *m_left;
	RbNode *m_right;
	int m_value;
};

class BfmeSub1028
{
public:
	RbNode *m_header;
	unsigned int m_size;
	void bfmeFill1028(int *result, int *value);
};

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
extern void __cdecl BfmeParticleSystemXferHandle(Xfer &, void *);
// Nothing defines this name; its pin is the five-byte ILT ?j_00008ca1@@YAXXZ, a
// matched gen-thunk that pin_consistency routes to the particle-system handle
// serialization helper the retail calls reach, so bind it there.
#pragma comment(linker, "/alternatename:?BfmeParticleSystemXferHandle@@YAXAAVXfer@@PAX@Z=?Rva0010C3E0@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z")
// Retail pushes ThrowInfo VA 0x011DFE5C, which the data ledger owns as
// ?g_guardTargetTypeThrowInfo@@3HA, before the _CxxThrowException import thunk.
// `throw XferException(4,...)` would reference a fresh __TI1?AVXferException@@
// COMDAT the DIR32 gate cannot own, so the site constructs the exception in POD
// storage and throws through the recorded name, as GameLogicDoXfer.cpp and
// MapPreviewImage.cpp do.
extern int g_guardTargetTypeThrowInfo;
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
struct Rva0076AEA0XferErrorStorage { char *text; int tag; };
#define THROW_XFER_0076AEA0(a, b) do { Rva0076AEA0XferErrorStorage e_; ((XferException *)&e_)->XferException::XferException(a, b); _CxxThrowException(&e_, &g_guardTargetTypeThrowInfo); } while (0)

Xfer *rva0076AEA0ParticleSystemIdSetXfer(Xfer *xfer, BfmeSub1028 *tree)
{
	Xfer *x = xfer;
	BfmeSub1028 *t = tree;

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
			BfmeParticleSystemXferHandle(*x, &node->m_value);
			node = (RbNode *)_STL::_Rb_global<bool>::_M_increment(
				(_STL::_Rb_tree_node_base *)node);
		}
	}
	else
	{
		if (t->m_size != 0)
		{
			THROW_XFER_0076AEA0(4, "Set must be empty on load");
		}
		while (count)
		{
			--count;
			int value;
			BfmeParticleSystemXferHandle(*x, &value);
			int result;
			t->bfmeFill1028(&result, &value);
		}
	}
	return x;
}
