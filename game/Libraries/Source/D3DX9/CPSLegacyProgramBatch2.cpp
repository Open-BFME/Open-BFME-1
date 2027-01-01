// cl: /O1 /MD
#include <string.h>

#pragma intrinsic(memset)

namespace D3DXShader
{
	class CNode;

	int __stdcall IsTextureInst(unsigned int uOp);

	class CArgument
	{
	public:
		unsigned char m_pad00[0x04];
		unsigned int m_uPool;           // +0x04
		unsigned char m_pad08[0x04];
		unsigned int m_uIndex;          // +0x0c
		unsigned int m_uComp;           // +0x10
		unsigned char m_pad14[0x24];
		unsigned int m_uOrigin;         // +0x38
	};

	class CInstruction
	{
	public:
		unsigned int m_uOp;             // +0x00
		unsigned int m_uNumArgs;        // +0x04
		unsigned int* m_pArgs;          // +0x08
		unsigned int m_uNumDest;        // +0x0c
		unsigned int* m_pDest;          // +0x10
		unsigned int m_uNumParents;     // +0x14
		unsigned int* m_pParents;       // +0x18
		unsigned int m_uNumChildren;    // +0x1c
		unsigned int* m_pChildren;      // +0x20
		unsigned char m_pad24[0x04];
		unsigned int m_uPhase;          // +0x28
		unsigned char m_pad2c[0x10];
		CNode* m_pNode;                 // +0x3c
	};

	class CProgram
	{
	public:
		virtual ~CProgram();
	protected:
		long Error(CNode* pNode, unsigned int uCode, const char* szFmt, ...);
	};

	class CShaderProgram : public CProgram
	{
	public:
		unsigned char m_pad04[0x04];            // +0x04
		unsigned int m_uArgCount;               // +0x08
		unsigned int m_uInstCount;              // +0x0c
		unsigned char m_pad10[0x04];            // +0x10
		CArgument** m_ppArgs;                   // +0x14
		CInstruction** m_ppInsts;               // +0x18
		unsigned char m_pad1c[0x30];            // +0x1c
		unsigned int m_uNumOutputs;             // +0x4c
		unsigned char m_pad50[0x38];            // +0x50
		unsigned int m_uOutputPool;             // +0x88
		unsigned char m_pad8c[0x34];            // +0x8c
		unsigned int m_uVersion;                // +0xc0
		unsigned char m_padC4[0x114];           // +0xc4

	protected:
		long EmitInst(unsigned long uToken);
		long ValidateInst();
	};

	class CPSLegacyProgram : public CShaderProgram
	{
	public:
		unsigned int m_uPhase1Count;            // +0x1d8
		unsigned int m_uPhase2Count;            // +0x1dc
		unsigned int m_pad1e0;                  // +0x1e0
		CInstruction** m_ppPhase1;              // +0x1e4
		CInstruction** m_ppPhase2;              // +0x1e8
		unsigned char m_pad1ec[0x21c];          // +0x1ec
		unsigned int m_aComboInsts[12];         // +0x408
		unsigned int m_uComboCount;             // +0x438

	protected:
		virtual long EmitInstructions();
		int CheckDependents(CInstruction* pInst, unsigned int uDepth);
		int HasWriteMask(CInstruction* pInst);
		unsigned int RegReassign(CInstruction** ppInsts, unsigned int uStart, unsigned int uEnd, unsigned int uOldArg, CArgument* pNewArg, int& bChanged);

		long EmitPhase(CInstruction** ppInsts, unsigned int uCount);
	};

	long CPSLegacyProgram::EmitInstructions()
	{
		long hr;
		if (m_ppPhase1 && m_uPhase1Count)
		{
			if ((m_uVersion & 0xffff) != 0x104)
			{
				return 0x80004005;
			}
			hr = EmitPhase(m_ppPhase1, m_uPhase1Count);
			hr = EmitInst(0xfffd);
			if (hr < 0)
			{
				return hr;
			}
			hr = ValidateInst();
			if (hr < 0)
			{
				return hr;
			}
		}
		return EmitPhase(m_ppPhase2, m_uPhase2Count);
	}

	int CPSLegacyProgram::CheckDependents(CInstruction* pInst, unsigned int uDepth)
	{
		if (IsTextureInst(pInst->m_uOp & 0xfff00000))
		{
			if (pInst->m_uNumParents == 0)
			{
				return 1;
			}
			if (uDepth >= 1)
			{
				Error(pInst->m_pNode, 0x1194, "dependent texture read chain cannot exceed 1 in ps_1_4");
				return 0;
			}
			++uDepth;
		}
		for (unsigned int i = 0; i < pInst->m_uNumParents; ++i)
		{
			if (!CheckDependents(m_ppInsts[pInst->m_pParents[i]], uDepth))
			{
				return 0;
			}
		}
		return 1;
	}

	int CPSLegacyProgram::HasWriteMask(CInstruction* pInst)
	{
		int bResult = 0;
		int bMask[4];
		memset(bMask, 0, sizeof(bMask));
		for (unsigned int i = 0; i < pInst->m_uNumDest; ++i)
		{
			unsigned int uComp = m_ppArgs[pInst->m_pDest[i]]->m_uComp;
			if (uComp > 3)
			{
				return 0;
			}
			bMask[uComp] = 1;
		}
		int bHasZero = 0;
		int bAllOne = 1;
		for (unsigned int j = 0; j < 3; ++j)
		{
			if (bMask[j] != 0)
			{
				bAllOne = 0;
			}
			else
			{
				bHasZero = 1;
			}
		}
		if (bHasZero && !bAllOne)
		{
			bResult = 1;
		}
		return bResult;
	}

	unsigned int CPSLegacyProgram::RegReassign(CInstruction** ppInsts, unsigned int uStart, unsigned int uEnd, unsigned int uOldArg, CArgument* pNewArg, int& bChanged)
	{
		unsigned int uLast = 0;
		bChanged = 0;
		for (unsigned int i = uStart; i < uEnd; ++i)
		{
			CInstruction* pInst = ppInsts[i];
			if (pInst)
			{
				for (unsigned int j = 0; j < pInst->m_uNumArgs; ++j)
				{
					CArgument* pArg = m_ppArgs[pInst->m_pArgs[j]];
					if (pInst->m_pArgs[j] == uOldArg || pArg->m_uOrigin == uOldArg)
					{
						pArg->m_uIndex = pNewArg->m_uIndex;
						pArg->m_uComp = pNewArg->m_uComp;
						uLast = i;
						bChanged = 1;
					}
				}
			}
		}
		return uLast;
	}
}
