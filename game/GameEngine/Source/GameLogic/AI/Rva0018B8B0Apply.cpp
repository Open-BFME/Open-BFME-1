// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME: BFME holder apply body, retail 0x0018B8B0.

#include <vector>

#include "../../../Include/Common/ObjectID.h"




extern "C" void __identifier("??4?$vector@URva00170200Elem@@V?$allocator@URva00170200Elem@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")() throw(...);
struct BfmePartCDF
{
	__forceinline void bfmeCopyOneCDF(BfmePartCDF *other)
	{
		union { void (*symbol)(); void (BfmePartCDF::*member)(BfmePartCDF *); } call;
		call.symbol = &__identifier("??4?$vector@URva00170200Elem@@V?$allocator@URva00170200Elem@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z");
		(this->*call.member)(other);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000d8a5@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	int m_0, m_1, m_2;
};

extern "C" void __identifier("?getAllIDs@AIGroup@@QBEABV?$vector@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@XZ")() throw(...);
class Rva0018B8B0Arg
{
public:
	__forceinline BfmePartCDF *getPart()
	{
		union { void (*symbol)(); BfmePartCDF * (Rva0018B8B0Arg::*member)(); } call;
		call.symbol = &__identifier("?getAllIDs@AIGroup@@QBEABV?$vector@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@XZ");
		return (this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00017436@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class Rva0018B8B0Holder
{
public:
	void apply(Rva0018B8B0Arg *arg, bool shouldClearExistingIds);

private:
	int m_vptr;
	_STL::vector<ObjectID> m_ids;
};

// ?apply@Rva0018B8B0Holder@@QAEXPAVRva0018B8B0Arg@@_N@Z
void Rva0018B8B0Holder::apply(Rva0018B8B0Arg *arg, bool shouldClearExistingIds)
{
	if (arg)
	{
		if (shouldClearExistingIds)
			m_ids.clear();

		((BfmePartCDF *)&m_ids)->bfmeCopyOneCDF(arg->getPart());
	}
}
