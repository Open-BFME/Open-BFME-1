// cl: /O1 /MD
// Leaf methods for D3DXShader::CPreProcessor from Summer 2003 d3dx9.lib.

namespace D3DXCore
{
	class CAlloc;
}

namespace D3DXShader
{
	void __stdcall Enter();
	void __stdcall Leave();

	class CNode
	{
	protected:
		static D3DXCore::CAlloc *s_pAlloc;
		friend class CPreProcessor;
	};

	class CPreProcessor;

	struct D3DXTOKEN
	{
		unsigned int m_uType;
	};

	class CTErrors
	{
	public:
		long __cdecl Error(D3DXTOKEN *pTok, unsigned int uFlags, const char *pszFormat, ...);

	private:
		unsigned int m_pad[0x0B];
	};

	struct SPreProcBuffer
	{
		const char *m_pData;     // 0x00
		const char *m_pEnd;      // 0x04
		unsigned int m_pad[0x19];// 0x08..0x6B
		SPreProcBuffer *m_pNext; // 0x6C
	};

	struct SPreProcFile
	{
		unsigned int m_pad[6];   // 0x00..0x17
		const char *m_pszFile;   // 0x18
		unsigned int m_uLine;    // 0x1C
	};

	class CPreProcessor
	{
	public:
		void EnterCriticalSection();
		void LeaveCriticalSection();
		long GetFileLine(const char **ppFile, unsigned int *pLine);
		long GetBufferPointer(const char **ppData, unsigned int *pSize);

	protected:
		long DoLine(unsigned int uLine, const char *pszFile);
		unsigned int Hash(const char *psz);
		CNode *NonNull(CNode *pNode);

	private:
		unsigned int m_pad00[6];          // 0x00..0x17
		CTErrors m_errors;                // 0x18..0x43
		int m_bError;                     // 0x44
		unsigned int m_pad48[0x88];       // 0x48..0x267
		SPreProcBuffer *m_pBuffer;        // 0x268
		SPreProcFile *m_pCurFile;         // 0x26C
		unsigned int m_pad270[2];         // 0x270..0x277
		D3DXTOKEN m_token;                // 0x278
		unsigned int m_pad27C[0x0A];      // 0x27C..0x2A3
		int m_bInCriticalSection;         // 0x2A4
		CPreProcessor *m_pPrevCS;         // 0x2A8
	};

	void CPreProcessor::EnterCriticalSection()
	{
		Enter();
		m_bInCriticalSection = 1;
		CPreProcessor *pPrev = (CPreProcessor *)CNode::s_pAlloc;
		CNode::s_pAlloc = (D3DXCore::CAlloc *)this;
		m_pPrevCS = pPrev;
	}

	void CPreProcessor::LeaveCriticalSection()
	{
		CNode::s_pAlloc = (D3DXCore::CAlloc *)m_pPrevCS;
		m_bInCriticalSection = 0;
		Leave();
	}

	long CPreProcessor::GetFileLine(const char **ppFile, unsigned int *pLine)
	{
		if (ppFile)
			*ppFile = m_pCurFile->m_pszFile;
		if (pLine)
			*pLine = m_pCurFile->m_uLine;
		return 0;
	}

	long CPreProcessor::GetBufferPointer(const char **ppData, unsigned int *pSize)
	{
		SPreProcBuffer *pBuf = m_pBuffer;
		while (pBuf->m_pNext)
			pBuf = pBuf->m_pNext;
		if (ppData)
			*ppData = pBuf->m_pData;
		if (pSize)
		{
			if (pBuf->m_pEnd >= pBuf->m_pData)
				*pSize = (unsigned int)(pBuf->m_pEnd - pBuf->m_pData);
			else
				*pSize = 0;
		}
		return 0;
	}

	long CPreProcessor::DoLine(unsigned int uLine, const char *pszFile)
	{
		m_pCurFile->m_uLine = uLine;
		if (m_token.m_uType != 0x0c)
			m_pCurFile->m_uLine--;
		if (pszFile)
			m_pCurFile->m_pszFile = pszFile;
		return 0;
	}

	unsigned int CPreProcessor::Hash(const char *psz)
	{
		unsigned int uHash = 0x0632d80f;
		if (!psz || !*psz)
			return 0;
		for (; *psz; psz++)
			uHash = uHash * 0x13 + *psz;
		return uHash % 0x7f;
	}

	CNode *CPreProcessor::NonNull(CNode *pNode)
	{
		if (!pNode)
		{
			if (!m_bError)
			{
				m_errors.Error(&m_token, 0, "internal error: production failed");
				m_bError = 1;
			}
			return 0;
		}
		return pNode;
	}
}
