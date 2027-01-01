// cl: /O1 /MD
#include <stdarg.h>

struct ID3DXBuffer;
struct ID3DXConstantTable;

namespace D3DXShader
{
	class CNode;
	class CPreProcessor;

	class CVar
	{
	public:
		unsigned char m_pad00[0x10];    // +0x00
		unsigned int m_u10;             // +0x10
		unsigned char m_pad14[0x50];    // +0x14
		unsigned int m_uSemantic;       // +0x64
		unsigned int m_u68;             // +0x68
	};

	class CProgram
	{
	public:
		unsigned char m_pad00[0x08];    // +0x00
		unsigned int m_uNumVars;        // +0x08
		unsigned char m_pad0C[0x08];    // +0x0c
		CVar** m_ppVars;                // +0x14
	};

	class CCompiler
	{
	public:
		unsigned char m_pad00[0x08];    // +0x00
		CProgram* m_pProgram;           // +0x08
		unsigned char m_pad0C[0x0C];    // +0x0c
		unsigned int* m_puMap;          // +0x18
		unsigned char m_pad1C[0x6C];    // +0x1c
		unsigned int* m_puScratch;      // +0x88
		unsigned int m_uScratchCap;     // +0x8c

		long Compile(CPreProcessor* pPP, CNode* pNode, const char* szProfile, int bDebug, const char* szEntry, unsigned long dwFlags, ID3DXBuffer** ppShader, ID3DXConstantTable** ppConstantTable);

	protected:
		unsigned int* Scratch(unsigned int uSize);
		int IsFullySemantic(unsigned int* puIds, unsigned int uCount);
		static int __stdcall CompareSemantic(unsigned int uA, unsigned int uB, const void* pContext);
		long CompileInternal(CPreProcessor* pPP, CNode* pNode, const char* szProfile, CNode* pNode1, CNode* pNode2, CNode* pNode3, int bDebug, const char* szEntry, unsigned long dwFlags, ID3DXBuffer** ppShader, ID3DXConstantTable** ppConstantTable);
	};

	int CCompiler::IsFullySemantic(unsigned int* puIds, unsigned int uCount)
	{
		for (unsigned int i = 0; i < uCount; ++i)
		{
			unsigned int uId = puIds[i];
			CVar* pVar = (uId < m_pProgram->m_uNumVars) ? m_pProgram->m_ppVars[uId] : 0;
			if (!pVar || !pVar->m_uSemantic)
			{
				return 0;
			}
		}
		return 1;
	}

	long CCompiler::Compile(CPreProcessor* pPP, CNode* pNode, const char* szProfile, int bDebug, const char* szEntry, unsigned long dwFlags, ID3DXBuffer** ppShader, ID3DXConstantTable** ppConstantTable)
	{
		if (ppShader)
		{
			*ppShader = 0;
		}
		if (ppConstantTable)
		{
			*ppConstantTable = 0;
		}
		if (!szProfile)
		{
			return (long)0x8876086c;
		}
		return CompileInternal(pPP, pNode, szProfile, 0, 0, 0, bDebug, szEntry, dwFlags, ppShader, ppConstantTable);
	}

	int __stdcall CCompiler::CompareSemantic(unsigned int uA, unsigned int uB, const void* pContext)
	{
		const CCompiler* pCompiler = (const CCompiler*)pContext;
		const unsigned int* pMap = pCompiler->m_puMap;
		CVar** ppVars = pCompiler->m_pProgram->m_ppVars;
		CVar* pVarA = ppVars[pMap[uA]];
		CVar* pVarB = ppVars[pMap[uB]];
		if (pVarA->m_u68 < pVarB->m_u68)
		{
			return -1;
		}
		if (pVarA->m_u68 > pVarB->m_u68)
		{
			return 1;
		}
		if (pVarA->m_u10 < pVarB->m_u10)
		{
			return -1;
		}
		if (pVarA->m_u10 > pVarB->m_u10)
		{
			return 1;
		}
		if (uA < uB)
		{
			return -1;
		}
		if (uA > uB)
		{
			return 1;
		}
		return 0;
	}

	unsigned int* CCompiler::Scratch(unsigned int uSize)
	{
		if (uSize > m_uScratchCap)
		{
			unsigned int uNewCap = m_uScratchCap ? (m_uScratchCap * 2) : 16;
			while (uNewCap < uSize)
			{
				uNewCap *= 2;
			}
			unsigned int* pNew = new unsigned int[uNewCap];
			if (!pNew)
			{
				return 0;
			}
			delete[] m_puScratch;
			m_puScratch = pNew;
			m_uScratchCap = uNewCap;
		}
		return m_puScratch;
	}
}
