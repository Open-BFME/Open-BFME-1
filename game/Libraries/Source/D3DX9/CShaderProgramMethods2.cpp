// cl: /O1 /MD
// Leaf and emitter methods for D3DXShader::CShaderProgram from Summer 2003 d3dx9.lib.

namespace D3DXShader
{
	class CNode;

	class CArgument
	{
	public:
		unsigned char m_pad00[0x14];
		unsigned int m_uPredArg;     // +0x14
		unsigned int m_uPredNeg;     // +0x18
	};

	class CInstruction
	{
	public:
		unsigned int GetInputs(unsigned int uSrc, unsigned int **ppInputs);

		unsigned int m_uOp;          // +0x00
		unsigned int m_uNumArgs;     // +0x04
		unsigned int *m_pArgs;       // +0x08
		unsigned int m_uNumDest;     // +0x0c
		unsigned int *m_pDest;       // +0x10
	};

	class CProgram
	{
	public:
		unsigned char m_pad04[0x10];
		CArgument **m_ppArgs;        // +0x14
		unsigned char m_pad18[0xc4];
		unsigned int m_uTmpIdx;      // +0xdc
		CInstruction *m_pCurInst;    // +0xe0
	};

	class CShaderProgram : public CProgram
	{
	protected:
		long EmitTEX();
		long EmitTEXProj();
		long EmitTEXBias();
		long EmitLOOP();
		long EmitPOW();
		long EmitANDIFBOOL(int bNeg);
		long EmitSQRT();
		long EmitInstSimple(unsigned long uOp);
		long EmitInstComplex(unsigned long uOp, unsigned int *pDest, unsigned int uNumDest, unsigned int *pSrc0, unsigned int *pSrc1, unsigned int *pSrc2, unsigned int uNumArgs, unsigned long uMod0, unsigned long uMod1, unsigned long uMod2);
		long EmitInstScalar(unsigned long uOp, unsigned int *pDst, unsigned int *pSrc, unsigned int uNumDst, unsigned int uNumSrc, unsigned long uMod, int bFlag);
		long EmitInst(unsigned long uToken);
		long ValidateInst();
		int IsInstructionPred(CInstruction *pInst, unsigned int *pBase, unsigned int *pPred, unsigned int uCount);

		// Virtual methods (order matches retail offsets for EmitLOOP / EmitANDIFBOOL / EmitSQRT):
		virtual void VPad00();
		virtual void VPad04();
		virtual void VPad08();
		virtual void VPad0C();
		virtual void VPad10();
		virtual void VPad14();
		virtual void VPad18();
		virtual void VPad1C();
		virtual void VPad20();
		virtual void VPad24();
		virtual void VPad28();
		virtual void VPad2C();
		virtual void VPad30();
		virtual void VPad34();
		virtual void VPad38();
		virtual void VPad3C();
		virtual void VPad40();
		virtual void VPad44();
		virtual void VPad48();
		virtual long EmitDst(); // +0x4c
		virtual void VPad50();
		virtual long EmitSrc(unsigned long uReg, unsigned long uMod, unsigned long uArgIdx); // +0x54
		virtual void VPad58();
		virtual void VPad5C();
		virtual long FindInput(CArgument *pArg, unsigned long &uReg, unsigned long &uType); // +0x60
		virtual void VPad64();
		virtual void VPad68();
		virtual long AllocTmp(unsigned int uIdx, unsigned int *pOut, unsigned int uNum, int bFlag0, int bFlag1); // +0x6c
	};

	long CShaderProgram::EmitTEX()
	{
		unsigned int uNumDest = m_pCurInst->m_uNumDest;
		unsigned int *pDest = m_pCurInst->m_pDest;
		unsigned int uCount = m_pCurInst->m_uOp & 0xfffff;
		unsigned int *pSrc0;
		unsigned int *pSrc1;
		m_pCurInst->GetInputs(0, &pSrc1);
		m_pCurInst->GetInputs(1, &pSrc0);
		return EmitInstComplex(0x42, pDest, uNumDest, pSrc0, pSrc1, 0, uCount, 0, 0, 0);
	}

	long CShaderProgram::EmitTEXProj()
	{
		unsigned int uNumDest = m_pCurInst->m_uNumDest;
		unsigned int *pDest = m_pCurInst->m_pDest;
		unsigned int uCount = m_pCurInst->m_uOp & 0xfffff;
		unsigned int *pSrc0;
		unsigned int *pSrc1;
		m_pCurInst->GetInputs(0, &pSrc1);
		m_pCurInst->GetInputs(1, &pSrc0);
		return EmitInstComplex(0x10042, pDest, uNumDest, pSrc0, pSrc1, 0, uCount, 0, 0, 0);
	}

	long CShaderProgram::EmitTEXBias()
	{
		unsigned int uNumDest = m_pCurInst->m_uNumDest;
		unsigned int *pDest = m_pCurInst->m_pDest;
		unsigned int uCount = m_pCurInst->m_uOp & 0xfffff;
		unsigned int *pSrc0;
		unsigned int *pSrc1;
		m_pCurInst->GetInputs(0, &pSrc1);
		m_pCurInst->GetInputs(1, &pSrc0);
		return EmitInstComplex(0x20042, pDest, uNumDest, pSrc0, pSrc1, 0, uCount, 0, 0, 0);
	}

	int CShaderProgram::IsInstructionPred(CInstruction *pInst, unsigned int *pBase, unsigned int *pPred, unsigned int uCount)
	{
		if (pInst->m_uNumDest == 0)
			return 0;
		CArgument *pArg = m_ppArgs[pInst->m_pDest[0]];
		unsigned int uPred = pArg->m_uPredArg;
		while (uPred != (unsigned int)-1)
		{
			for (unsigned int i = 0; i < 4; i++)
			{
				if (uPred == pBase[i] && pArg->m_uPredNeg == pPred[i])
					return 1;
			}
			pArg = m_ppArgs[uPred];
			uPred = pArg->m_uPredArg;
		}
		return 0;
	}

	long CShaderProgram::EmitLOOP()
	{
		unsigned long uReg, uType;
		long hr = EmitInst(0x26);
		if (hr < 0)
			return hr;
		hr = FindInput(m_ppArgs[m_pCurInst->m_pArgs[0]], uReg, uType);
		if (hr < 0)
			return hr;
		hr = EmitSrc(uReg, 0xe40000, uType);
		if (hr < 0)
			return hr;
		hr = EmitDst();
		if (hr < 0)
			return hr;
		hr = ValidateInst();
		if (hr < 0)
			return hr;
		return 0;
	}

	long CShaderProgram::EmitPOW()
	{
		unsigned int uCount = m_pCurInst->m_uOp & 0xfffff;
		for (unsigned int i = 0; i < uCount; i++)
		{
			CInstruction *pInst = m_pCurInst;
			unsigned int *pArgs = pInst->m_pArgs;
			long hr = EmitInstComplex(0x20, &pInst->m_pDest[i], 1, &pArgs[i], &pArgs[i + uCount], 0, uCount, 0, 0, 0);
			if (hr < 0)
				return hr;
		}
		return 0;
	}

	long CShaderProgram::EmitInstSimple(unsigned long uOp)
	{
		unsigned int uNumDest = m_pCurInst->m_uNumDest;
		unsigned int *pDest = m_pCurInst->m_pDest;
		unsigned int uCount = m_pCurInst->m_uOp & 0xfffff;
		unsigned int *pSrc0;
		unsigned int *pSrc1;
		unsigned int *pSrc2;
		m_pCurInst->GetInputs(0, &pSrc0);
		m_pCurInst->GetInputs(1, &pSrc1);
		m_pCurInst->GetInputs(2, &pSrc2);
		return EmitInstComplex(uOp, pDest, uNumDest, pSrc0, pSrc1, pSrc2, uCount, 0, 0, 0);
	}

	long CShaderProgram::EmitANDIFBOOL(int bNeg)
	{
		unsigned long uReg, uType;
		long hr = EmitInst(0x28);
		if (hr < 0)
			return hr;
		hr = FindInput(m_ppArgs[m_pCurInst->m_pArgs[0]], uReg, uType);
		if (hr < 0)
			return hr;
		hr = EmitSrc(uReg | (bNeg ? 0xd000000 : 0), 0xe40000, uType);
		if (hr < 0)
			return hr;
		hr = EmitDst();
		if (hr < 0)
			return hr;
		hr = ValidateInst();
		if (hr < 0)
			return hr;
		return 0;
	}

	long CShaderProgram::EmitSQRT()
	{
		unsigned int uTmp[4];
		long hr = AllocTmp(m_uTmpIdx, uTmp, m_pCurInst->m_uNumDest, 0, 0);
		if (hr < 0)
			return hr;
		hr = EmitInstScalar(7, uTmp, m_pCurInst->m_pArgs, m_pCurInst->m_uNumDest, m_pCurInst->m_uNumArgs, 0, 0);
		if (hr < 0)
			return hr;
		hr = EmitInstComplex(5, m_pCurInst->m_pDest, m_pCurInst->m_uNumDest, uTmp, m_pCurInst->m_pArgs, 0, m_pCurInst->m_uNumDest, 0, 0, 0);
		if (hr < 0)
			return hr;
		return 0;
	}
}
