// cl: /O1 /MD
// Reconstructed D3DXShader::CShaderProgram::ValidationError from Summer 2003 d3dx9.lib.

namespace D3DXShader
{
	struct D3DXTOKEN
	{
		unsigned int m_pad00[4];    // 0x00..0x0F
		const char *m_pszFile;      // 0x10
		unsigned int m_uLine;       // 0x14
		unsigned int m_pad18[2];    // 0x18..0x1F
	};

	class CTErrors
	{
	public:
		long __cdecl Error(D3DXTOKEN *pTok, unsigned int uFlags, const char *pszFormat, ...);
	};

	class CNode
	{
	public:
		unsigned int m_pad00;       // 0x00
		unsigned int m_uType;       // 0x04
		unsigned int m_pad08[0x0E]; // 0x08..0x3F
		const char *m_pszFile;      // 0x40
		unsigned int m_uLine;       // 0x44
	};

	class CInstruction
	{
	public:
		unsigned int m_pad00[0x0F]; // 0x00..0x3B
		CNode *m_pNode;             // 0x3C
	};

	class CShaderProgram
	{
	protected:
		static long __stdcall ValidationError(const char *pszFile, unsigned int uLine, unsigned long dwCode, unsigned int uMsgID, const char *pszMessage, void *pContext);

	private:
		unsigned int m_pad00[0x2F];         // 0x00..0xBB
		CTErrors *m_pErrors;                // 0xBC
		unsigned int m_padC0[3];            // 0xC0..0xCB
		int m_bError;                       // 0xCC
		unsigned int m_padD0[4];            // 0xD0..0xDF
		CInstruction *m_pCurInst;           // 0xE0
	};

	long __stdcall CShaderProgram::ValidationError(const char *pszFile, unsigned int uLine, unsigned long dwCode, unsigned int uMsgID, const char *pszMessage, void *pContext)
	{
		CShaderProgram *pThis = (CShaderProgram *)pContext;
		if (uLine == (unsigned int)-1)
		{
			if (pThis->m_pCurInst)
			{
				CNode *pNode = pThis->m_pCurInst->m_pNode;
				if (pNode && pNode->m_uType == 0x0d)
				{
					pszFile = pNode->m_pszFile;
					uLine = pNode->m_uLine;
				}
			}
			if (uLine == (unsigned int)-1)
				uLine = 0;
		}

		D3DXTOKEN tok;
		tok.m_pszFile = pszFile;
		tok.m_uLine = uLine;

		switch (dwCode & 0xFFFF)
		{
		case 2:
		case 6:
			pThis->m_pErrors->Error(&tok, uMsgID + 5000, "%s", pszMessage);
			pThis->m_bError = 1;
			break;
		}
		return 0;
	}
}
