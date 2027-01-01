// cl: /O1 /MD /GX-
// Leaf methods for D3DXShader::CTokenize and D3DXShader::CPreProcessor from Summer 2003 d3dx9.lib.

extern "C" int __cdecl tolower(int);

namespace D3DXShader
{
	struct D3DXTOKEN
	{
		unsigned int m_uType;
		unsigned int m_pad[7];
	};

	class CTokenize
	{
	public:
		CTokenize();
		int SkipToEOL();

	protected:
		unsigned int LexStringChar(const char *pCur, unsigned int *pVal);
		unsigned int LexChar(const char *pCur, unsigned int *pVal);
		unsigned int LexFloatSuffix(const char *pCur, D3DXTOKEN *pTok);

	private:
		const char *m_pCur;       // +0x00
		const char *m_pEnd;       // +0x04
		unsigned int m_pad08[4];  // +0x08..0x17
		unsigned int m_uCol;      // +0x18
		unsigned int m_uLine;     // +0x1C
		unsigned int m_pad20[3];  // +0x20..0x2B
		unsigned int m_u2C;       // +0x2C
		unsigned int m_u30;       // +0x30
	};

	CTokenize::CTokenize()
		: m_pCur(0)
		, m_pEnd(0)
		, m_uCol(0)
		, m_uLine(1)
		, m_u2C(0)
		, m_u30(0)
	{
	}

	unsigned int CTokenize::LexChar(const char *pCur, unsigned int *pVal)
	{
		if (pCur < m_pEnd && *pCur == '\'')
		{
			const char *pNext = pCur + 1;
			unsigned int nLen = LexStringChar(pNext, pVal);
			if (nLen)
			{
				pNext += nLen;
				if (pNext < m_pEnd && *pNext == '\'')
					return (unsigned int)(pNext - pCur) + 1;
			}
		}
		return 0;
	}

	unsigned int CTokenize::LexFloatSuffix(const char *pCur, D3DXTOKEN *pTok)
	{
		const char *pNext = pCur;
		unsigned int uType = 5;
		if (pCur >= m_pEnd)
			return 0;
		switch (tolower(*pCur))
		{
		case 'f':
			uType = 7;
			pNext = pCur + 1;
			break;
		case 'h':
			uType = 6;
			pNext = pCur + 1;
			break;
		default:
			break;
		}
		if (pTok)
			pTok->m_uType = uType;
		return (unsigned int)(pNext - pCur);
	}

	int CTokenize::SkipToEOL()
	{
		while (m_pCur < m_pEnd)
		{
			if (*m_pCur == '\n')
				return 1;
			if (*m_pCur == '\\' && m_pCur + 1 < m_pEnd && m_pCur[1] == '\n')
			{
				m_pCur += 2;
				m_uLine++;
			}
			else if (*m_pCur == '\\' && m_pCur + 2 < m_pEnd && m_pCur[1] == '\r' && m_pCur[2] == '\n')
			{
				m_pCur += 3;
				m_uLine++;
			}
			else
			{
				m_pCur++;
			}
		}
		return 0;
	}

	class CTErrors
	{
	public:
		long __cdecl Error(D3DXTOKEN *pTok, unsigned int uFlags, const char *pszFormat, ...);
	private:
		unsigned int m_pad[0x0B];
	};

	struct CPPConditional
	{
		CPPConditional(int bCond, int bParent);
		virtual ~CPPConditional();

		int m_bState;           // +0x04
		int m_b8;               // +0x08
		CPPConditional *m_pNext; // +0x0C
	};

	struct SPreProcBuffer
	{
		unsigned int m_pad00[0x0E]; // +0x00..0x37
		CPPConditional *m_pCond;    // +0x38
	};

	struct SPreProcState
	{
		unsigned long m_dwFlags;  // +0x00
		SPreProcState *m_pNext;   // +0x04
		int m_bActive;            // +0x08

		SPreProcState(unsigned long dwFlags)
			: m_dwFlags(dwFlags), m_pNext(0), m_bActive(1)
		{
		}
		~SPreProcState();
	};

	class CPreProcessor
	{
	public:
		long Begin(unsigned long dwFlags);
		long End();
		long GetToken(D3DXTOKEN *pTok);

	protected:
		long DoIf(int bCond);
		long DoEndif();

	private:
		unsigned int m_pad00[6];          // +0x00..0x17
		CTErrors m_errors;                // +0x18..0x43
		int m_bError;                     // +0x44
		unsigned int m_pad48[2];          // +0x48..0x4F
		int m_bActive;                    // +0x50
		int m_bSkipping;                  // +0x54
		unsigned int m_pad58[4];          // +0x58..0x67
		SPreProcState *m_pState;          // +0x68
		unsigned int m_pad6C[0x7F];       // +0x6C..0x267
		SPreProcBuffer *m_pBuffer;        // +0x268
		unsigned int m_pad26C[3];         // +0x26C..0x277
		D3DXTOKEN m_token;                // +0x278..0x297
		unsigned long m_dwFlags;          // +0x298
	};

	long CPreProcessor::Begin(unsigned long dwFlags)
	{
		SPreProcState *pState = new SPreProcState(dwFlags);
		if (!pState)
			return (long)0x8007000EL;
		pState->m_pNext = m_pState;
		m_pState = pState;
		m_dwFlags = dwFlags;
		return 0;
	}

	long CPreProcessor::DoIf(int bCond)
	{
		CPPConditional *pCond = new CPPConditional(bCond, m_bActive);
		if (!pCond)
			return (long)0x8007000EL;
		pCond->m_pNext = m_pBuffer->m_pCond;
		m_pBuffer->m_pCond = pCond;
		m_bSkipping = (m_bActive && bCond) ? 1 : 0;
		return 0;
	}
}
