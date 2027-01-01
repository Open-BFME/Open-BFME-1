// cl: /O1 /MD /Ob0 /GX-
// Additional reconstructed D3DXShader::CPreProcessor methods from Summer 2003 d3dx9.lib.

#include <string.h>

#pragma intrinsic(strcmp, memcmp)

#define LC_NUMERIC 4
#define _MCW_PC    0x00030000
#define _PC_53     0x00010000

extern "C"
{
	char *__cdecl setlocale(int, const char *);
	void __cdecl free(void *);
	unsigned int __cdecl _controlfp(unsigned int, unsigned int);
}

class Rva00A3CA3CSizeOptDeleting
{
public:
	~Rva00A3CA3CSizeOptDeleting();
	unsigned int m_pad00;                   // 0x00
	int m_bActive;                          // 0x04
	unsigned int m_pad08;                   // 0x08
	Rva00A3CA3CSizeOptDeleting *m_pNext;    // 0x0C
};

class Rva00A3CD76SizeOptDeleting
{
public:
	~Rva00A3CD76SizeOptDeleting();
	unsigned int m_uIncludeDepth;           // 0x00
	Rva00A3CD76SizeOptDeleting *m_pNext;    // 0x04
};

class Rva00A3CAE0SizeOptDeleting
{
public:
	~Rva00A3CAE0SizeOptDeleting();
	unsigned int m_pad00[0x0E];             // 0x00..0x37
	Rva00A3CA3CSizeOptDeleting *m_pCond;    // 0x38
};

class Rva00A3CDB1SizeOptDeleting
{
public:
	~Rva00A3CDB1SizeOptDeleting();
};

class Rva00A3E088SizeOptDeleting
{
public:
	~Rva00A3E088SizeOptDeleting();
};

namespace D3DXCore
{
	class CAlloc
	{
	public:
		~CAlloc();

	private:
		unsigned int m_pad[6]; // 0x00..0x17
	};
}

namespace D3DXShader
{
	struct D3DXTOKEN
	{
		unsigned int m_uType;
		unsigned int m_pad04;
		const char *m_pszName;
		unsigned int m_pad0C[5];
	};

	class CTErrors
	{
	public:
		~CTErrors();
		long __cdecl Error(D3DXTOKEN *pTok, unsigned int uFlags, const char *pszFormat, ...);
		long __cdecl Warning(D3DXTOKEN *pTok, unsigned int uFlags, const char *pszFormat, ...);

		unsigned int m_pad00[9];        // 0x00..0x23 (0x18..0x3B in CPreProcessor)
		Rva00A3CDB1SizeOptDeleting *m_pErrList; // 0x24 (0x3C in CPreProcessor)
		unsigned int m_pad28;           // 0x28 (0x40 in CPreProcessor)
	};

	class CPPDefine
	{
	public:
		const char *m_pszName;          // 0x00
		void *m_pArgs;                  // 0x04
		void *m_pTokens;                // 0x08
		CPPDefine *m_pNext;             // 0x0C
		int m_bEvaluating;              // 0x10
	};

	class CPreProcessor : public D3DXCore::CAlloc
	{
	public:
		~CPreProcessor();
		void LeaveCriticalSection();

	protected:
		unsigned int Hash(const char *psz);
		int AreDefinesIdentical(CPPDefine *pA, CPPDefine *pB);
		long DoEndif();
		long DoUndef(const char *pszName);
		long AddDefine(CPPDefine *pDef);

	private:
		CTErrors m_errors;                      // 0x18..0x43
		int m_bError;                           // 0x44
		int m_bFatal;                           // 0x48
		int m_bReportCmd;                       // 0x4C
		int m_bReportErrors;                    // 0x50
		int m_bActive;                          // 0x54
		unsigned int m_pad58[4];                // 0x58..0x67
		Rva00A3CD76SizeOptDeleting *m_pScope;   // 0x68
		CPPDefine *m_ppDefines[0x7F];           // 0x6C..0x267
		Rva00A3CAE0SizeOptDeleting *m_pBuffer;  // 0x268
		unsigned int m_pad26C[3];               // 0x26C..0x277
		D3DXTOKEN m_token;                      // 0x278..0x297
		unsigned int m_uIncludeDepth;           // 0x298
		char *m_pszSavedLocale;                 // 0x29C
		unsigned int m_uSavedFP;                // 0x2A0
		int m_bInCriticalSection;               // 0x2A4
		CPreProcessor *m_pPrevCS;               // 0x2A8
	};

	CPreProcessor::~CPreProcessor()
	{
		if (m_errors.m_pErrList)
			delete m_errors.m_pErrList;
		if (m_pScope)
			delete m_pScope;
		if (m_pBuffer)
			delete m_pBuffer;
		for (int i = 0; i < 0x7F; i++)
		{
			if (m_ppDefines[i])
				delete (Rva00A3E088SizeOptDeleting *)m_ppDefines[i];
		}
		if (m_pszSavedLocale && strcmp(m_pszSavedLocale, "C") != 0)
			setlocale(LC_NUMERIC, m_pszSavedLocale);
		if (m_pszSavedLocale)
			free(m_pszSavedLocale);
		_controlfp(m_uSavedFP, _MCW_PC);
		if (m_bInCriticalSection)
			LeaveCriticalSection();
	}

	long CPreProcessor::DoEndif()
	{
		Rva00A3CA3CSizeOptDeleting *pCond = m_pBuffer->m_pCond;
		if (!pCond)
		{
			m_errors.Error(&m_token, 0x5e6, "unexpected #endif");
			m_bError = 1;
			return 0x80004005;
		}
		m_bActive = pCond->m_bActive;
		m_pBuffer->m_pCond = pCond->m_pNext;
		pCond->m_pNext = 0;
		delete pCond;
		return 0;
	}

	long CPreProcessor::DoUndef(const char *pszName)
	{
		CPPDefine **ppDef = &m_ppDefines[Hash(pszName)];
		while (*ppDef)
		{
			int nCmp = strcmp(pszName, (*ppDef)->m_pszName);
			if (nCmp < 0)
				break;
			if (nCmp == 0)
			{
				CPPDefine *pDel = *ppDef;
				*ppDef = pDel->m_pNext;
				pDel->m_pNext = 0;
				delete (Rva00A3E088SizeOptDeleting *)pDel;
				break;
			}
			ppDef = &(*ppDef)->m_pNext;
		}
		return 0;
	}

	long CPreProcessor::AddDefine(CPPDefine *pDef)
	{
		CPPDefine **ppDef = &m_ppDefines[Hash(pDef->m_pszName)];
		while (*ppDef)
		{
			int nCmp = strcmp(pDef->m_pszName, (*ppDef)->m_pszName);
			if (nCmp < 0)
				break;
			if (nCmp == 0)
			{
				if (!AreDefinesIdentical(*ppDef, pDef))
					m_errors.Warning(&m_token, 0x5ef, "'%s' : macro redefinition", pDef->m_pszName);
				CPPDefine *pDel = *ppDef;
				*ppDef = pDel->m_pNext;
				pDel->m_pNext = 0;
				delete (Rva00A3E088SizeOptDeleting *)pDel;
				break;
			}
			ppDef = &(*ppDef)->m_pNext;
		}
		pDef->m_pNext = *ppDef;
		*ppDef = pDef;
		return 0;
	}
}
