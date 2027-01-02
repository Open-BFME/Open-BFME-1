// cl: /O1 /MD
#include <string.h>

#pragma intrinsic(memcpy, strlen)

namespace D3DXShader
{
	class CInstruction
	{
	public:
		unsigned int m_dwOp;            // +0x00
		unsigned char m_pad04[0x04];    // +0x04
		unsigned int* m_pSrcs;          // +0x08
		unsigned int m_uNumDsts;        // +0x0c
		unsigned int* m_pDsts;          // +0x10
		unsigned int m_uNumParents;     // +0x14
		unsigned int* m_pParents;       // +0x18
		unsigned char m_pad1C[0x1C];    // +0x1c
		unsigned int m_uMark;           // +0x38
	};

	class CArgument
	{
	public:
		unsigned int m_dwFlags;         // +0x00
		unsigned int m_uSym;            // +0x04
		unsigned int m_uNext;           // +0x08
		unsigned int m_uReg;            // +0x0c
		unsigned int m_uComp;           // +0x10
		unsigned int m_uNext2;          // +0x14
		unsigned char m_pad18[0x08];    // +0x18
		double m_dValue;                // +0x20
		unsigned char m_pad28[0x08];    // +0x28
		unsigned int m_uMerged;         // +0x30
		unsigned char m_pad34[0x04];    // +0x34
		unsigned int m_uParent;         // +0x38
		unsigned char m_pad3C[0x08];    // +0x3c
		unsigned int m_uWritePos;       // +0x44
		unsigned int m_uPrevWrite;      // +0x48
		unsigned int m_uNextWrite;      // +0x4c
		unsigned int m_uFirstRead;      // +0x50
		unsigned int m_uLastRead;       // +0x54
		unsigned int m_uReadCount;      // +0x58
		unsigned int m_u5c;             // +0x5c
		unsigned int m_u60;             // +0x60
	};

	class CSymbol
	{
	public:
		unsigned char m_pad00[0x04];    // +0x00
		unsigned int m_dwFlags;         // +0x04
		unsigned char m_pad08[0x18];    // +0x08
		unsigned int* m_pLastWrite;     // +0x20
		unsigned char m_pad24[0x04];    // +0x24
		unsigned int m_uFirstRead;      // +0x28
		unsigned int m_uLastRead;       // +0x2c
		unsigned int m_uReadCount;      // +0x30
	};

	class CBaseProgram
	{
	public:
		unsigned int AddArgument(unsigned int, unsigned int, unsigned int, double);
	};

	class CProgram : public CBaseProgram
	{
	public:
		unsigned char m_pad00[0x0C];    // +0x00
		unsigned int m_uNumInsts;       // +0x0c
		CSymbol** m_ppSymbols;          // +0x10
		CArgument** m_ppArgs;           // +0x14
		CInstruction** m_ppInsts;       // +0x18
		unsigned char m_pad1C[0x5C];    // +0x1c
		unsigned int m_uArgType;        // +0x78
		unsigned char m_pad7C[0x4C];    // +0x7c
		char* m_szName;                 // +0xc8

		long SetName(const char* szName);

	protected:
	private:
		void ReorderInstructions_MarkParents(CInstruction* pInst, unsigned int* puCount, unsigned int uMark);
		unsigned int CompactLiterals_Allocate(unsigned int* puMap, unsigned int uReg, unsigned int uComp, unsigned int uArg);
		void ReadWriteInfo_ReadInfo(unsigned int uArg, unsigned int uPos);
		void ReadWriteInfo_WriteInfo(unsigned int uArg, unsigned int uPos);
		long MergePredicates(CArgument* pDst, CArgument* pSrc);
		long MergeArguments(unsigned int uDst, unsigned int uSrc);
		long SwizzleParameter(unsigned int* puArgs, unsigned int* puMap, unsigned int uCount, int bSort);
	};

	void CProgram::ReorderInstructions_MarkParents(CInstruction* pInst, unsigned int* puCount, unsigned int uMark)
	{
		if (pInst->m_uMark != uMark)
		{
			pInst->m_uMark = uMark;
			(*puCount)++;
			for (unsigned int i = 0; i < pInst->m_uNumParents; ++i)
			{
				ReorderInstructions_MarkParents(m_ppInsts[pInst->m_pParents[i]], puCount, uMark);
			}
		}
	}

	unsigned int CProgram::CompactLiterals_Allocate(unsigned int* puMap, unsigned int uReg, unsigned int uComp, unsigned int uArg)
	{
		unsigned int* pEntry = &puMap[uReg * 4 + uComp];
		if (*pEntry == (unsigned int)-1)
		{
			CArgument* pArg = m_ppArgs[uArg];
			if (pArg->m_uReg == (unsigned int)-1)
			{
				pArg->m_uReg = uReg;
				m_ppArgs[uArg]->m_uComp = uComp;
				*pEntry = uArg;
			}
			else
			{
				*pEntry = AddArgument(m_uArgType, uReg, uComp, pArg->m_dValue);
			}
		}
		return *pEntry;
	}

	void CProgram::ReadWriteInfo_ReadInfo(unsigned int uArg, unsigned int uPos)
	{
		for (;;)
		{
			CArgument* pArg = m_ppArgs[uArg];
			if (pArg->m_uParent != (unsigned int)-1)
			{
				pArg = m_ppArgs[pArg->m_uParent];
			}
			CSymbol* pSym = m_ppSymbols[pArg->m_uSym];
			if (pArg->m_uFirstRead > uPos)
			{
				pArg->m_uFirstRead = uPos;
			}
			if (pArg->m_uLastRead < uPos)
			{
				pArg->m_uLastRead = uPos;
			}
			pArg->m_uReadCount++;
			if (pArg->m_uNext == (unsigned int)-1)
			{
				break;
			}
			if (pSym->m_uFirstRead > uPos)
			{
				pSym->m_uFirstRead = uPos;
			}
			if (pSym->m_uLastRead < uPos)
			{
				pSym->m_uLastRead = uPos;
			}
			pSym->m_uReadCount++;
			uArg = pArg->m_uNext;
		}
	}

	long CProgram::MergeArguments(unsigned int uDst, unsigned int uSrc)
	{
		CArgument* pDst = m_ppArgs[uDst];
		CArgument* pSrc = m_ppArgs[uSrc];
		pSrc->m_uMerged = uDst;
		long hr = MergePredicates(pDst, pSrc);
		if (hr < 0)
		{
			return hr;
		}
		unsigned int uDstBits = pDst->m_dwFlags & 0x0e000000;
		unsigned int uSrcBits = pSrc->m_dwFlags & 0x0e000000;
		pDst->m_dwFlags &= 0xf1ffffff;
		pDst->m_dwFlags |= (uDstBits > uSrcBits) ? uDstBits : uSrcBits;
		if (!pDst->m_u5c)
		{
			pDst->m_u5c = pSrc->m_u5c;
			pDst->m_u60 = pSrc->m_u60;
		}
		return 0;
	}

	void CProgram::ReadWriteInfo_WriteInfo(unsigned int uArg, unsigned int uPos)
	{
		CArgument* pArg = m_ppArgs[uArg];
		CSymbol* pSym = m_ppSymbols[pArg->m_uSym];
		pArg->m_uWritePos = uPos;
		if (pSym->m_pLastWrite)
		{
			unsigned int* pLast = &pSym->m_pLastWrite[pArg->m_uReg * 4 + pArg->m_uComp];
			if (*pLast != (unsigned int)-1)
			{
				pArg->m_uPrevWrite = *pLast;
				m_ppArgs[*pLast]->m_uNextWrite = uArg;
			}
			*pLast = uArg;
		}
		if (pArg->m_uNext2 != (unsigned int)-1)
		{
			ReadWriteInfo_ReadInfo(pArg->m_uNext2, uPos);
		}
	}

	long CProgram::SetName(const char* szName)
	{
		char* pName = 0;
		if (szName)
		{
			unsigned int uLen = (unsigned int)strlen(szName) + 1;
			pName = new char[uLen];
			if (!pName)
			{
				return (long)0x8007000e;
			}
			memcpy(pName, szName, uLen);
		}
		delete[] m_szName;
		m_szName = pName;
		return 0;
	}

	long CProgram::SwizzleParameter(unsigned int* puArgs, unsigned int* puMap, unsigned int uCount, int bSort)
	{
		unsigned int uTmp[4];
		if (bSort)
		{
			for (unsigned int i = 0; i < uCount; ++i)
			{
				puMap[i] = i;
			}
			for (unsigned int i = 0; i < uCount; ++i)
			{
				unsigned int uBest = i;
				unsigned int uBestVal = m_ppArgs[puArgs[puMap[i]]]->m_uComp;
				for (unsigned int j = i + 1; j < uCount; ++j)
				{
					unsigned int uVal = m_ppArgs[puArgs[puMap[j]]]->m_uComp;
					if (uVal < uBestVal || (uVal == uBestVal && j < uBest))
					{
						uBest = j;
						uBestVal = uVal;
					}
				}
				unsigned int t = puMap[i];
				puMap[i] = puMap[uBest];
				puMap[uBest] = t;
			}
		}
		for (unsigned int i = 0; i < uCount; ++i)
		{
			uTmp[i] = puArgs[puMap[i]];
		}
		for (unsigned int i = 0; i < uCount; ++i)
		{
			puArgs[i] = uTmp[i];
		}
		return 0;
	}
}
