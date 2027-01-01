// cl: /O1 /MD
#include <string.h>

#pragma intrinsic(memcpy)

namespace D3DXShader
{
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

		static unsigned int* __stdcall Alloc(unsigned int uCount);
	};

	class CArgument
	{
	public:
		unsigned char m_pad00[0x04];    // +0x00
		unsigned int m_u04;             // +0x04
		unsigned int m_u08;             // +0x08
		unsigned int m_u0c;             // +0x0c
		unsigned int m_u10;             // +0x10
		unsigned int m_u14;             // +0x14
		int m_i18;                      // +0x18
		unsigned char m_pad1c[0x04];    // +0x1c
		double m_d20;                   // +0x20
		unsigned char m_pad28[0x10];    // +0x28
		unsigned int m_u38;             // +0x38
	};

	class CProgram
	{
	public:
		unsigned char m_pad00[0x14];    // +0x00
		CArgument** m_ppArgs;           // +0x14
	};

	int __stdcall CompareValue(unsigned int uA, unsigned int uB, const void* pContext)
	{
		CArgument** ppArgs = ((const CProgram*)pContext)->m_ppArgs;
		CArgument* pA = ppArgs[uA];
		CArgument* pB = ppArgs[uB];
		if (pA->m_u04 < pB->m_u04)
		{
			return -1;
		}
		if (pA->m_u04 > pB->m_u04)
		{
			return 1;
		}
		if (pA->m_d20 < pB->m_d20)
		{
			return -1;
		}
		if (pA->m_d20 > pB->m_d20)
		{
			return 1;
		}
		return 0;
	}

	long __stdcall AddChild(CInstruction* pInst, unsigned int uChild)
	{
		if ((pInst->m_uNumChildren & 7) == 0)
		{
			unsigned int* pNew = CInstruction::Alloc(pInst->m_uNumChildren + 8);
			if (!pNew)
			{
				return (long)0x8007000e;
			}
			memcpy(pNew, pInst->m_pChildren, pInst->m_uNumChildren * 4);
			pInst->m_pChildren = pNew;
		}
		pInst->m_pChildren[pInst->m_uNumChildren++] = uChild;
		return 0;
	}

	int __stdcall CompareRegister(unsigned int uA, unsigned int uB, const void* pContext)
	{
		CArgument** ppArgs = ((const CProgram*)pContext)->m_ppArgs;
		CArgument* pA = ppArgs[uA];
		CArgument* pB = ppArgs[uB];
		if (pA->m_u38 < pB->m_u38)
		{
			return -1;
		}
		if (pA->m_u38 > pB->m_u38)
		{
			return 1;
		}
		if (pA->m_u04 < pB->m_u04)
		{
			return -1;
		}
		if (pA->m_u04 > pB->m_u04)
		{
			return 1;
		}
		if (pA->m_u0c < pB->m_u0c)
		{
			return -1;
		}
		if (pA->m_u0c > pB->m_u0c)
		{
			return 1;
		}
		if (pA->m_u08 < pB->m_u08)
		{
			return -1;
		}
		if (pA->m_u08 > pB->m_u08)
		{
			return 1;
		}
		if (pA->m_u10 < pB->m_u10)
		{
			return -1;
		}
		if (pA->m_u10 > pB->m_u10)
		{
			return 1;
		}
		if (pA->m_u14 < pB->m_u14)
		{
			return -1;
		}
		if (pA->m_u14 > pB->m_u14)
		{
			return 1;
		}
		if (pA->m_i18 < pB->m_i18)
		{
			return -1;
		}
		if (pA->m_i18 > pB->m_i18)
		{
			return 1;
		}
		return 0;
	}
}
