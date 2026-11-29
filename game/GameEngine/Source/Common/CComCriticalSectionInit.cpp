// ATL 7.1 CComCriticalSection::Init recovered at retail RVA 0x007E5860.

#include "../../Include/Common/ScalarTypes/Win32/HRESULT.h"

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(
	void *section);
extern "C" unsigned long __cdecl _exception_code(void);

#define GetExceptionCode _exception_code

#define STATUS_NO_MEMORY ((unsigned long)0xC0000017)
#define E_OUTOFMEMORY ((HRESULT)0x8007000E)
#define E_FAIL ((HRESULT)0x80004005)

namespace ATL
{
class CComCriticalSection
{
public:
	HRESULT Init() throw();

	unsigned long m_sec[6];
};

// The AtlWinModule unit and this one both compile a copy of this body with the
// same reloc-masked COMDAT digest; a strong definition beside retail-identical
// pick-any copies is a duplicate the link rejects, and the first copy in link
// order is not the ledger owner (link_queue #128). Keep every definition a COMDAT.
inline __declspec(noinline) HRESULT CComCriticalSection::Init() throw()
{
	HRESULT hRes = 0;
	__try
	{
		InitializeCriticalSection(m_sec);
	}
	__except (1)
	{
		if (STATUS_NO_MEMORY == GetExceptionCode())
			hRes = E_OUTOFMEMORY;
		else
			hRes = E_FAIL;
	}
	return hRes;
}
}

// An inline body is emitted only where something references it; this keeper is
// what keeps the row's copy in this object (external linkage so it is not dropped).
namespace ATL
{
HRESULT bfmeKeepCComCriticalSectionInit(CComCriticalSection *section)
{
	return section->Init();
}
}
