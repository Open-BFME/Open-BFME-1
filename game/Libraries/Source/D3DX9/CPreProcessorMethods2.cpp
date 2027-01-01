// cl: /O1 /MD /GX- /Ob0
// Additional methods for D3DXShader::CPreProcessor from Summer 2003 d3dx9.lib.

#include <string.h>

#pragma intrinsic(strcmp)

namespace D3DXShader
{
	struct D3DXTOKEN
	{
		unsigned int m_uType;       // 0x00
		unsigned int m_pad04;       // 0x04
		const char *m_pszName;      // 0x08
		unsigned int m_pad0C[2];    // 0x0C..0x13
		unsigned int m_uLine;       // 0x14
		unsigned int m_pad18[2];    // 0x18..0x1F
	};

	class CNode
	{
	public:
		unsigned int m_pad00[3];    // 0x00..0x0B
		CNode *m_pNext;             // 0x0C
		int m_uType;                // 0x10
		unsigned int m_pad14;       // 0x14
		const char *m_pszName;      // 0x18
	};

	class CTErrors
	{
	public:
		long __cdecl Error(D3DXTOKEN *pTok, unsigned int uFlags, const char *pszFormat, ...);

	private:
		unsigned int m_pad[0x0A];
	};

	class CTokenize
	{
	public:
		long GetToken(unsigned long uFlags, D3DXTOKEN *pTok);
		int SkipToEOL();
	};

	class CPreProcessor
	{
	protected:
		int FindDefine(const char *pszName, CNode **ppArgs, CNode **ppTokens);
		long DoPragma();
		long DoPragmaPackMatrix();
		long DoPragmaWarning();
		long DoPragmaDef();
		unsigned int UintDefine(const char *pszName);

	private:
		unsigned int m_pad00[6];          // 0x00..0x17
		CTErrors m_errors;                // 0x18..0x3F
		int m_bWarning;                   // 0x40
		unsigned int m_pad44[0x8A];       // 0x44..0x26B
		CTokenize *m_pCurFile;            // 0x26C
		unsigned int m_pad270[2];         // 0x270..0x277
		D3DXTOKEN m_token;                // 0x278..0x297
		unsigned long m_uTokenFlags;      // 0x298
	};

	long CPreProcessor::DoPragma()
	{
		long hr = m_pCurFile->GetToken(m_uTokenFlags, &m_token);
		if (hr >= 0)
		{
			if (m_token.m_uType == 9)
			{
				if (!strcmp(m_token.m_pszName, "pack_matrix"))
					return DoPragmaPackMatrix();
				if (!strcmp(m_token.m_pszName, "warning"))
					return DoPragmaWarning();
				if (!strcmp(m_token.m_pszName, "def"))
					return DoPragmaDef();
			}
			if (m_token.m_uType != 0xc && m_token.m_uType != 0xd)
				m_pCurFile->SkipToEOL();
			hr = 0;
		}
		m_bWarning = 1;
		return hr;
	}

	unsigned int CPreProcessor::UintDefine(const char *pszName)
	{
		if (!strcmp("__LINE__", pszName))
			return m_token.m_uLine;
		CNode *pArgs, *pTokens;
		if (!FindDefine(pszName, &pArgs, &pTokens))
			return 0;
		if (pArgs)
		{
			m_errors.Error(&m_token, 0x5ed, "functional defines in preprocessor expressions not yet implemented");
			return 1;
		}
		if (!pTokens || pTokens->m_pNext || pTokens->m_uType < 2 || pTokens->m_uType > 4)
		{
			m_errors.Error(&m_token, 0x5ee, "invalid or unsupported integer constant expression");
			return 0;
		}
		return (unsigned int)pTokens->m_pszName;
	}
}
