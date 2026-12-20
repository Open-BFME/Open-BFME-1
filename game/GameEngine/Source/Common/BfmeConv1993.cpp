struct BfmeHdrVKI
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
};

struct BfmeStringPoolVKI
{
	void *m_unused;
	void (__cdecl *free)(void *);
};

// The pool pointer at VA 0x01337A30 has one canonical global; this TU keeps its
// own view type of the {void *unused; void (*free)(void *);} table and casts at
// the use.
struct BfmeStringPool3AF0;

extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

static __forceinline BfmeStringPoolVKI *localPool()
{
	return (BfmeStringPoolVKI *)g_rva01337A30AllocPair;
}

class BfmeStrVKI
{
public:
	BfmeStrVKI(const char *text)
	{
		bfmeSetVKI(text);
	}
	void __declspec(nothrow) bfmeSetVKI(const char *text);
	~BfmeStrVKI()
	{
		BfmeHdrVKI *data = m_data;
		if (--data->m_refCount == 0)
			localPool()->free(data);
	}

	BfmeHdrVKI *m_data;
};

// The existing builder and its returned-object unwind action establish one
// counted pointer, not the old sixteen-byte return stand-in. Reuse the
// existing address-qualified owning-handle identity and declared API.
class BfmeDropObjectA;
class RefHandle008958D0
{
public:
	RefHandle008958D0();
	RefHandle008958D0(BfmeDropObjectA *p);
	RefHandle008958D0(const RefHandle008958D0 &other);
	~RefHandle008958D0();

	BfmeDropObjectA *m_bfmeAEVB;
};

// Both spellings below exist only as symbols.csv pins; no tree unit defines
// either, so this TU failed the census with `unresolved 2`. Retail binds them
// to bodies that are matched under other names, and the pins record where:
//
//   ??1BfmeResultEVB@@QAE@XZ is pinned at 0x000463AD, the ILT stub
//   ?j_000463ad@@YAXXZ (functions.csv: target=FUN_00b84a70), i.e. Ghidra VA
//   0x00B84A70 = RVA 0x00784A70 -- the matched row
//   ??1RefHandle008958D0@@QAE@XZ in Common/Rva00784A70Cleanup.cpp (35 B). Its
//   row notes the unwind funclets 0x00C570B8/0x00C570E8 "reach it via ILT
//   0x000463AD", which is this pin, so the two names are one retail body. The
//   ILT itself is not the alias target: it lives in game/gen_small/thunks_033.cpp,
//   which is itself blocked, so aliasing there would only move the blocker.
//
//   ?bfmeBuildEVB@Rva00893030Manager@@QAE?AUBfmeResultEVB@@PAVBfmeStrVKI@@@Z is
//   pinned at 0x00895A00, which is the matched row
//   ?rva00895A00@Rva00893030Manager@@QAE?AVRefHandle008958D0@@PAVBfmeStrVKI@@@Z
//   in Libraries/Source/Apt/Rva00895A00CreateHandle.cpp (274 B). One address,
//   two names: the pin is "manager build for BfmeConv1993", the row is the
//   donor-recovered body at that address.
//
// The alias is the only route here, and it is ABI-neutral rather than a
// shortcut. Respelling was refuted (re_attempts.log, verdict 59098): the
// matched row ?bfmeMakeEVB@@YA?AUBfmeResultEVB@@PBD@Z carries BfmeResultEVB as
// its return type, so renaming the view type canonicalizes that row's own name
// and the row stops matching. Linking the calls to the rows' names instead is
// impossible for the same reason -- the dtor name is spelled by the funclet
// this row already verifies against. What a link-time rebinding cannot change
// is the call shape: BfmeResultEVB is a 16-byte struct returned through a
// hidden pointer, the callee is thiscall, and the destructor is a plain
// thiscall, so neither the argument pushes nor the callee's stack cleanup move.
// tools/alias_guard.py judges both pairs ok.
#pragma comment(linker, "/alternatename:??1BfmeResultEVB@@QAE@XZ=??1RefHandle008958D0@@QAE@XZ")
#pragma comment(linker, "/alternatename:?bfmeBuildEVB@Rva00893030Manager@@QAE?AUBfmeResultEVB@@PAVBfmeStrVKI@@@Z=?rva00895A00@Rva00893030Manager@@QAE?AVRefHandle008958D0@@PAVBfmeStrVKI@@@Z")

class Rva00893030Manager
{
public:
	RefHandle008958D0 rva00895A00(BfmeStrVKI *name);
};

extern Rva00893030Manager *g_rva00893030Manager;

RefHandle008958D0 bfmeMakeEVB(const char *name)
{
	BfmeStrVKI value(name);

	return g_rva00893030Manager->rva00895A00(&value);
}
