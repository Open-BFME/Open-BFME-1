// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME: BFME holder apply body, retail 0x0018B8B0.

#include <vector>

#include "../../../Include/Common/ObjectID.h"




struct BfmePartCDF
{
	void bfmeCopyOneCDF(BfmePartCDF *other);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000d8a5@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeCopyOneCDF@BfmePartCDF@@QAEXPAU1@@Z=?j_0000d8a5@@YAXXZ")
	int m_0, m_1, m_2;
};

class Rva0018B8B0Arg
{
public:
	BfmePartCDF *getPart();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00017436@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?getPart@Rva0018B8B0Arg@@QAEPAUBfmePartCDF@@XZ=?j_00017436@@YAXXZ")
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
