// cl: /O1 /MD
#include <stdarg.h>
#include <string.h>

#pragma intrinsic(memcpy)

extern "C" int _vsnprintf(char *buffer, size_t count, const char *format, va_list argptr);
extern "C" int __cdecl _isnan(double x);
extern "C" int __cdecl _strcmpi(const char* s1, const char* s2);

namespace D3DXShader
{
	struct D3DXTARGET_DESC;
}
extern "C" long __stdcall D3DXGetTargetDescByName(const char* szName, unsigned int uFlags, D3DXShader::D3DXTARGET_DESC* pDesc);

struct ID3DXBuffer;
struct ID3DXConstantTable;

namespace D3DXShader
{
	struct D3DXTOKEN
	{
		unsigned int m_pad00[4];
	};

	struct D3DXPRAGMADEF
	{
		const char* m_szTarget;         // +0x00
		const char* m_szName;           // +0x04
		double m_dValues[4];            // +0x08
		D3DXPRAGMADEF* m_pNext;         // +0x28
	};

	struct D3DXTARGET_DESC
	{
		unsigned int m_u00;             // +0x00
		unsigned int m_dwVersion;       // +0x04
		unsigned int m_u08;             // +0x08
	};

	struct _D3DXRANGE
	{
		double m_dMin;
		double m_dMax;
	};

	struct CBaseInfo
	{
		unsigned char m_pad00[0x18];    // +0x00
		unsigned int m_u18;             // +0x18
	};

	class CNode
	{
	public:
		unsigned char m_pad00[0x04];    // +0x00
		unsigned int m_type;            // +0x04
		CNode* m_p08;                   // +0x08
		CNode* m_p0c;                   // +0x0c
		union
		{
			CNode* m_p10;
			int m_i10;
		};                              // +0x10
		union
		{
			CNode* m_p14;
			unsigned int m_u14;
		};                              // +0x14
		union
		{
			CNode* m_p18;
			unsigned int m_u18;
		};                              // +0x18
		CNode* m_p1c;                   // +0x1c
		CNode* m_p20;                   // +0x20
		unsigned char m_pad24[0x0c];    // +0x24
		D3DXTOKEN m_token;              // +0x30
	};

	class CPreProcessor;

	class CTErrors
	{
	public:
		long __cdecl Error(D3DXTOKEN* pToken, unsigned int uCode, const char* szFormat, ...);
		long __cdecl Warning(D3DXTOKEN* pToken, unsigned int uCode, const char* szFormat, ...);
	};

	class CCompileParent
	{
	public:
		unsigned char m_pad00[0x18];    // +0x00
		CTErrors m_errors;              // +0x18
		unsigned char m_pad1c[0x20];    // +0x1c
		D3DXPRAGMADEF* m_pPragmaDefs;   // +0x3c
	};

	class CVar
	{
	public:
		unsigned int m_u00;             // +0x00
		unsigned int m_u04;             // +0x04
		unsigned int m_u08;             // +0x08
		unsigned char m_pad0c[0x04];    // +0x0c
		unsigned int m_u10;             // +0x10
		unsigned int m_u14;             // +0x14
		unsigned char m_pad18[0x08];    // +0x18
		double m_d20;                   // +0x20
		unsigned char m_pad28[0x10];    // +0x28
		unsigned int m_u38;             // +0x38
		unsigned char m_pad3c[0x14];    // +0x3c
		unsigned int m_u50;             // +0x50
		unsigned char m_pad54[0x10];    // +0x54
		unsigned int m_uSemantic;       // +0x64
		unsigned int m_u68;             // +0x68
	};

	class CPool
	{
	public:
		unsigned int m_u00;             // +0x00
		unsigned int m_dwFlags;         // +0x04
	};

	struct CArgument
	{
		virtual ~CArgument();
	};

	struct CInstruction
	{
		virtual ~CInstruction();
	};

	class CBaseProgram
	{
	public:
		unsigned char m_pad00[0x04];    // +0x00
		unsigned int m_uNumPools;       // +0x04
		unsigned int m_uNumVars;        // +0x08
		unsigned int m_uNumInstructions;// +0x0c
		CPool** m_ppPools;              // +0x10
		CArgument** m_ppVars;           // +0x14
		CInstruction** m_ppInstructions;// +0x18

		unsigned int CopyPool(CPool* pPool);
		unsigned int AddPool(const char* szName, unsigned long dwFlags, unsigned int uCount, unsigned int uSize);
		unsigned int AddArgument(unsigned int uPool, unsigned int uReg, unsigned int uComp, double dValue);
	};

	class CProgram : public CBaseProgram
	{
	public:
		unsigned char m_pad1c[0x68];    // +0x1c
		unsigned int m_u84;             // +0x84
		unsigned char m_pad88[0x34];    // +0x88
		CTErrors* m_pErrors;            // +0xbc

	private:
	protected:
		long __cdecl Warning(CNode* pNode, unsigned int uCode, const char* szFormat, ...);
	};

	class CCompiler
	{
	public:
		CCompileParent* m_pParent;      // +0x00
		CBaseInfo* m_p04;               // +0x04
		CProgram* m_pProgram;           // +0x08
		unsigned char m_pad0C[0x04];    // +0x0c
		unsigned int m_dwVersion;       // +0x10
		unsigned char m_pad14[0x04];    // +0x14
		unsigned int* m_puMap;          // +0x18
		unsigned char m_pad1C[0x30];    // +0x1c
		int m_bError;                   // +0x4c
		unsigned int m_u50;             // +0x50
		unsigned int m_u54;             // +0x54
		unsigned int m_u58;             // +0x58
		unsigned int m_u5c;             // +0x5c
		unsigned int m_u60;             // +0x60
		unsigned int m_u64;             // +0x64
		unsigned char m_pad68[0x14];    // +0x68
		unsigned int m_u7c;             // +0x7c
		unsigned int* m_puStack;        // +0x80
		unsigned int m_uStackLeft;      // +0x84
		unsigned int* m_puScratch;      // +0x88
		unsigned int m_uScratchCap;     // +0x8c
		unsigned int m_u90;             // +0x90
		unsigned int m_u94;             // +0x94
		double m_d98;                   // +0x98
		double m_da0;                   // +0xa0
		double m_da8;                   // +0xa8

		CCompiler();
		long Compile(CPreProcessor* pPP, CNode* pNode, const char* szProfile, int bDebug, const char* szEntry, unsigned long dwFlags, ID3DXBuffer** ppShader, ID3DXConstantTable** ppConstantTable);

	protected:
		unsigned int* Scratch(unsigned int uSize);
		unsigned int* StackAlloc(unsigned int uSize);
		int IsFullySemantic(unsigned int* puIds, unsigned int uCount);
		static int __stdcall CompareSemantic(unsigned int uA, unsigned int uB, const void* pContext);
		long CompileInternal(CPreProcessor* pPP, CNode* pNode, const char* szProfile, CNode* pNode1, CNode* pNode2, CNode* pNode3, int bDebug, const char* szEntry, unsigned long dwFlags, ID3DXBuffer** ppShader, ID3DXConstantTable** ppConstantTable);
		unsigned int GetTypeFlags(CNode* pNode, unsigned long* pFlags);
		long ApplyType(CNode* pNode, unsigned int* puIds, unsigned int uCount);
		D3DXTOKEN* GetToken(CNode* pNode);
		long __cdecl Error(CNode* pNode, unsigned int uCode, const char* szFormat, ...);
		long __cdecl Warning(CNode* pNode, unsigned int uCode, const char* szFormat, ...);
		int IsNumeric(CNode* pNode);
		long EvalRange(unsigned int uId, _D3DXRANGE* pRange);
		long EvalValue(unsigned int uId, double* pOut);
		long Vectorize(CNode* pNode, unsigned int* puIds, unsigned int uPool, int i1, int i2, CNode* pNode2, CNode* pNode3);
		long VectorizeVar(CNode* pNode, unsigned int* puIds, unsigned int uPool, int i1, int i2, CNode* pNode2, unsigned int* puOut, CNode* pNode3, CNode* pNode4, unsigned int* puOut2);
		void EvalRange_Mul(_D3DXRANGE* pOut, _D3DXRANGE* pA, _D3DXRANGE* pB);
		long PragmaDef();
		long EmitEval(CNode* pNode);
		long EmitTemp(unsigned int* puIds, unsigned int uCount);
		long EmitExpression(CNode* pNode, unsigned int* puIds, int bFlag);
		long EmitInst(CNode* pNode, unsigned long dwOp, unsigned int* puDst, unsigned int* puSrc0, unsigned int* puSrc1, unsigned long dwFlags);
	};

	int CCompiler::IsFullySemantic(unsigned int* puIds, unsigned int uCount)
	{
		for (unsigned int i = 0; i < uCount; ++i)
		{
			unsigned int uId = puIds[i];
			CVar* pVar = (uId < m_pProgram->m_uNumVars) ? (CVar*)m_pProgram->m_ppVars[uId] : 0;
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
		CVar** ppVars = (CVar**)pCompiler->m_pProgram->m_ppVars;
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

	CCompiler::CCompiler()
	{
		m_pParent = 0;
		m_p04 = 0;
		m_pProgram = 0;
		m_puMap = 0;
		m_bError = 0;
		m_u50 = 0;
		m_u54 = 0;
		m_u58 = 0;
		m_u5c = 0;
		m_u60 = 0;
		m_u64 = 0;
		m_u7c = 0;
		m_puStack = 0;
		m_uStackLeft = 0;
		m_puScratch = 0;
		m_uScratchCap = 0;
		m_u90 = 0;
		m_u94 = 0;
		*(unsigned long long*)&m_d98 = 0x7ff0000000000000ULL;
		*(unsigned long long*)&m_da0 = 0xfff0000000000000ULL;
		m_da8 = 1e-06;
	}

	long CCompiler::ApplyType(CNode* pNode, unsigned int* puIds, unsigned int uCount)
	{
		unsigned long* pFlags = new unsigned long[uCount];
		if (!pFlags)
		{
			return (long)0x8007000e;
		}
		GetTypeFlags(pNode, pFlags);
		for (unsigned int i = 0; i < uCount; ++i)
		{
			CVar* pVar = (CVar*)m_pProgram->m_ppVars[puIds[i]];
			pVar->m_u00 |= pFlags[i];
		}
		delete[] pFlags;
		return 0;
	}

	long __cdecl CProgram::Warning(CNode* pNode, unsigned int uCode, const char* szFormat, ...)
	{
		char szBuf[256];
		va_list ap;
		va_start(ap, szFormat);
		_vsnprintf(szBuf, sizeof(szBuf), szFormat, ap);
		va_end(ap);
		szBuf[sizeof(szBuf) - 1] = 0;
		D3DXTOKEN* pTok = 0;
		if (pNode)
		{
			switch (pNode->m_type)
			{
			case 3:
				pTok = (D3DXTOKEN*)((unsigned char*)pNode + 0x10);
				break;
			case 6:
				pTok = (D3DXTOKEN*)((unsigned char*)pNode->m_p14 + 0x10);
				break;
			case 13:
				pTok = &pNode->m_token;
				break;
			}
		}
		m_pErrors->Warning(pTok, uCode, "%s", szBuf);
		return 0;
	}

	long CCompiler::Vectorize(CNode* pNode, unsigned int* puIds, unsigned int uPool, int i1, int i2, CNode* pNode2, CNode* pNode3)
	{
		if (!pNode)
		{
			return 0;
		}
		unsigned int uOut = 0;
		CPool* pPool = (uPool < m_pProgram->m_uNumPools) ? m_pProgram->m_ppPools[uPool] : 0;
		if (!pPool)
		{
			return (long)0x80004005;
		}
		unsigned int uNewPool = m_pProgram->CopyPool(pPool);
		CPool* pNewPool = (uNewPool < m_pProgram->m_uNumPools) ? m_pProgram->m_ppPools[uNewPool] : 0;
		if (!pNewPool)
		{
			return (long)0x8007000e;
		}
		pNewPool->m_dwFlags |= 0x40;
		if (pNewPool->m_dwFlags & 0x200)
		{
			pNewPool->m_dwFlags |= 0x400;
		}
		return VectorizeVar(pNode, puIds, uNewPool, i1, i2, pNode2, &uOut, pNode2, pNode3, 0);
	}

	void CCompiler::EvalRange_Mul(_D3DXRANGE* pOut, _D3DXRANGE* pA, _D3DXRANGE* pB)
	{
		double d[4];
		d[0] = pA->m_dMin * pB->m_dMin;
		d[1] = pA->m_dMin * pB->m_dMax;
		d[2] = pA->m_dMax * pB->m_dMin;
		d[3] = pA->m_dMax * pB->m_dMax;
		pOut->m_dMin = m_d98;
		pOut->m_dMax = m_da0;
		for (unsigned int i = 0; i < 4; ++i)
		{
			if (_isnan(d[i]))
			{
				d[i] = 0.0;
			}
			if (pOut->m_dMin > d[i])
			{
				pOut->m_dMin = d[i];
			}
			if (pOut->m_dMax < d[i])
			{
				pOut->m_dMax = d[i];
			}
		}
	}

	long CCompiler::PragmaDef()
	{
		D3DXPRAGMADEF* pCur = m_pParent->m_pPragmaDefs;
		while (pCur)
		{
			D3DXPRAGMADEF* pExact = 0;
			D3DXPRAGMADEF* pFamily = 0;
			const char* szName = pCur->m_szName;
			while (pCur && !_strcmpi(szName, pCur->m_szName))
			{
				D3DXTARGET_DESC desc;
				if (::D3DXGetTargetDescByName(pCur->m_szTarget, 0, &desc) >= 0)
				{
					if (m_dwVersion == desc.m_dwVersion)
					{
						if (!pExact)
						{
							pExact = pCur;
						}
					}
					else if ((m_dwVersion & 0xffff0000) == desc.m_dwVersion)
					{
						if (!pFamily)
						{
							pFamily = pCur;
						}
					}
				}
				pCur = pCur->m_pNext;
			}
			if (!pExact)
			{
				pExact = pFamily;
			}
			if (pExact)
			{
				unsigned int uPool = m_pProgram->AddPool(pExact->m_szName, 0xb51, 1, 4);
				if (uPool == (unsigned int)-1)
				{
					return (long)0x8007000e;
				}
				for (unsigned int i = 0; i < 4; ++i)
				{
					if (m_pProgram->AddArgument(uPool, 0, i, pExact->m_dValues[i]) == (unsigned int)-1)
					{
						return (long)0x8007000e;
					}
				}
			}
		}
		return 0;
	}

	long CCompiler::EmitEval(CNode* pNode)
	{
		if (pNode->m_type != 13)
		{
			return 0;
		}
		long hr = 0;
		unsigned int uCount = pNode->m_u18 * pNode->m_u14;
		unsigned int* puIds = new unsigned int[uCount];
		if (!puIds)
		{
			hr = (long)0x8007000e;
			goto done;
		}
		hr = EmitTemp(puIds, uCount);
		if (hr >= 0)
		{
			hr = EmitExpression(pNode, puIds, 0);
			if (hr >= 0)
			{
				hr = EmitInst(pNode, 0x10000000 | (uCount & 0xfffff), puIds, puIds, 0, 0);
				if (hr >= 0)
				{
					for (unsigned int i = 0; i < uCount; ++i)
					{
						unsigned int uId = puIds[i];
						CVar* pVar = (uId < m_pProgram->m_uNumVars) ? (CVar*)m_pProgram->m_ppVars[uId] : 0;
						if (pVar)
						{
							pVar->m_u04 = m_pProgram->m_u84;
						}
					}
					hr = Vectorize(pNode->m_p10, puIds, m_pProgram->m_u84, 1, 1, 0, 0);
				}
			}
		}
	done:
		delete[] puIds;
		if (m_bError)
		{
			hr = (long)0x80004005;
		}
		return hr;
	}
}
