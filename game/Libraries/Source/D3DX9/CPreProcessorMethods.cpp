// cl: /O1 /MD /GX-
// Additional methods for D3DXShader::CPreProcessor from Summer 2003 d3dx9.lib.

#include <string.h>
#pragma intrinsic(strcmp)

struct HINSTANCE__;
struct _D3DXMACRO;
struct ID3DXInclude;
enum _D3DXINCLUDE_TYPE;

namespace D3DXCore
{
	class CAlloc;
}

namespace D3DXShader
{
	struct D3DXTOKEN
	{
		unsigned int m_uType;
		unsigned int m_pad[7];
	};

	class CTErrors
	{
	public:
		long __cdecl Error(D3DXTOKEN *pTok, unsigned int uFlags, const char *pszFormat, ...);

	private:
		unsigned int m_pad[0x0B];
	};

	struct SPreProcIf
	{
		int m_bTaken;            // 0x00
		int m_bPrevSkip;         // 0x04
		int m_bElse;             // 0x08
		SPreProcIf *m_pNext;     // 0x0C
	};

	class CPPInclude
	{
	public:
		CPPInclude();
		long InitializeFromFile(const void *pSrcFile, int bUnicode, D3DXCore::CAlloc *pAlloc, CTErrors *pErrors, ID3DXInclude *pInclude, _D3DXINCLUDE_TYPE eType, const void *pParent);
		long InitializeFromResource(HINSTANCE__ *hSrcModule, const void *pSrcResource, int bUnicode, D3DXCore::CAlloc *pAlloc, CTErrors *pErrors);
		long InitializeFromMemory(const void *pSrcData, unsigned int uSrcDataLen, D3DXCore::CAlloc *pAlloc, CTErrors *pErrors);

		const char *m_pData;     // 0x00
		const char *m_pEnd;      // 0x04
		unsigned int m_pad08[4]; // 0x08..0x17
		const char *m_pszFile;   // 0x18
		unsigned int m_uLine;    // 0x1C
		unsigned int m_pad20[6]; // 0x20..0x37
		SPreProcIf *m_pIf;       // 0x38
		unsigned int m_pad3C[12];// 0x3C..0x6B
		CPPInclude *m_pNext;     // 0x6C
	};

	class CPreProcessor
	{
	public:
		long InitializeFromFile(const void *pSrcFile, int bUnicode, const _D3DXMACRO *pDefines, ID3DXInclude *pInclude);
		long InitializeFromResource(HINSTANCE__ *hSrcModule, const void *pSrcResource, int bUnicode, const _D3DXMACRO *pDefines, ID3DXInclude *pInclude);
		long InitializeFromMemory(const void *pSrcData, unsigned int uSrcDataLen, const _D3DXMACRO *pDefines, ID3DXInclude *pInclude);

	protected:
		long InitializeDefines(const _D3DXMACRO *pDefines);
		long DoElif(int bValue);
		long DoElse();
		unsigned int Escape(const char *pszIn, unsigned int uLen, char *pszOut);

	private:
		unsigned int m_pad00[6];          // 0x00..0x17
		CTErrors m_errors;                // 0x18..0x43
		int m_bError;                     // 0x44
		unsigned int m_pad48[3];          // 0x48..0x53
		int m_bSkip;                      // 0x54
		unsigned int m_pad58[0x84];       // 0x58..0x267
		CPPInclude *m_pBuffer;            // 0x268
		CPPInclude *m_pCurFile;           // 0x26C
		ID3DXInclude *m_pInclude;         // 0x270
		unsigned int m_pad274;            // 0x274
		D3DXTOKEN m_token;                // 0x278..0x297
	};

	long CPreProcessor::InitializeFromFile(const void *pSrcFile, int bUnicode, const _D3DXMACRO *pDefines, ID3DXInclude *pInclude)
	{
		m_pBuffer = new CPPInclude();
		if (!m_pBuffer)
			return 0x8007000E;

		long hr = m_pBuffer->InitializeFromFile(pSrcFile, bUnicode, (D3DXCore::CAlloc *)this, &m_errors, pInclude, (_D3DXINCLUDE_TYPE)0, 0);
		if (hr < 0)
			return hr;

		hr = InitializeDefines(pDefines);
		if (hr < 0)
			return hr;

		m_pCurFile = m_pBuffer;
		m_pInclude = pInclude;
		return 0;
	}

	long CPreProcessor::InitializeFromResource(HINSTANCE__ *hSrcModule, const void *pSrcResource, int bUnicode, const _D3DXMACRO *pDefines, ID3DXInclude *pInclude)
	{
		m_pBuffer = new CPPInclude();
		if (!m_pBuffer)
			return 0x8007000E;

		long hr = m_pBuffer->InitializeFromResource(hSrcModule, pSrcResource, bUnicode, (D3DXCore::CAlloc *)this, &m_errors);
		if (hr < 0)
			return hr;

		hr = InitializeDefines(pDefines);
		if (hr < 0)
			return hr;

		m_pCurFile = m_pBuffer;
		m_pInclude = pInclude;
		return 0;
	}

	long CPreProcessor::InitializeFromMemory(const void *pSrcData, unsigned int uSrcDataLen, const _D3DXMACRO *pDefines, ID3DXInclude *pInclude)
	{
		m_pBuffer = new CPPInclude();
		if (!m_pBuffer)
			return 0x8007000E;

		long hr = m_pBuffer->InitializeFromMemory(pSrcData, uSrcDataLen, (D3DXCore::CAlloc *)this, &m_errors);
		if (hr < 0)
			return hr;

		hr = InitializeDefines(pDefines);
		if (hr < 0)
			return hr;

		m_pCurFile = m_pBuffer;
		m_pInclude = pInclude;
		return 0;
	}

	long CPreProcessor::DoElif(int bValue)
	{
		SPreProcIf *pIf = m_pBuffer->m_pIf;
		if (!pIf)
		{
			m_errors.Error(&m_token, 0x5e4, "unexpected #elif");
			m_bError = 1;
			return 0x80004005;
		}
		if (pIf->m_bElse)
		{
			m_errors.Error(&m_token, 0x5e9, "unexpected #elif following #else");
			m_bError = 1;
			return 0x80004005;
		}

		m_bSkip = bValue && !pIf->m_bTaken && pIf->m_bPrevSkip;
		if (bValue)
			pIf->m_bTaken = 1;
		return 0;
	}

	long CPreProcessor::DoElse()
	{
		SPreProcIf *pIf = m_pBuffer->m_pIf;
		if (!pIf)
		{
			m_errors.Error(&m_token, 0x5e5, "unexpected #else");
			m_bError = 1;
			return 0x80004005;
		}
		if (pIf->m_bElse)
		{
			m_errors.Error(&m_token, 0x5ea, "unexpected #else following #else");
			m_bError = 1;
			return 0x80004005;
		}

		m_bSkip = !pIf->m_bTaken && pIf->m_bPrevSkip;
		pIf->m_bTaken = 1;
		pIf->m_bElse = 1;
		return 0;
	}

	unsigned int CPreProcessor::Escape(const char *pszIn, unsigned int uLen, char *pszOut)
	{
		unsigned int uOut = 0;
		int bEscaped = 0;
		int bInString = 0;

		for (; uLen; uLen--, pszIn++)
		{
			if (*pszIn == '"')
			{
				if (pszOut)
					pszOut[uOut] = '\\';
				uOut++;
				if (!bEscaped)
					bInString = !bInString;
			}
			bEscaped = 0;
			if (bInString && *pszIn == '\\')
			{
				if (pszOut)
					pszOut[uOut] = '\\';
				uOut++;
				bEscaped = 1;
			}
			if (pszOut)
				pszOut[uOut] = *pszIn;
			uOut++;
		}
		return uOut;
	}
}
