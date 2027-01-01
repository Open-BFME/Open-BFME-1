// cl: /O1 /MD /GX-
namespace D3DXShader
{
	class CNode
	{
	public:
		unsigned char m_pad00[0x04];
		unsigned int m_uType;       // +0x04
		unsigned char m_pad08[0x38];
		unsigned int m_uLine;       // +0x40
		const char* m_pFile;        // +0x44
	};

	class CPool
	{
	public:
		unsigned char m_pad00[0x04];
		unsigned int m_uFlags;      // +0x04
	};

	class CArgument
	{
	public:
		unsigned char m_pad00[0x04];
		unsigned int m_uPool;       // +0x04
		unsigned char m_pad08[0x04];
		unsigned int m_uIndex;      // +0x0c
		unsigned int m_uComp;       // +0x10
		unsigned int m_uPred;       // +0x14
		unsigned int m_uNegate;     // +0x18
		unsigned char m_pad1c[0x34];
		unsigned int m_uStartInst;  // +0x50
		unsigned int m_uEndInst;    // +0x54
	};

	class CInstruction
	{
	public:
		unsigned int m_uOp;         // +0x00
		unsigned int m_uNumArgs;    // +0x04
		unsigned int* m_pArgs;      // +0x08
		unsigned int m_uDstCount;   // +0x0c
		unsigned int* m_pDst;       // +0x10
		unsigned char m_pad14[0x28];
		CNode* m_pNode;             // +0x3c
	};

	class CValidator
	{
	public:
		virtual long __stdcall QueryInterface();
		virtual unsigned long __stdcall AddRef();
		virtual unsigned long __stdcall Release();
		virtual long __stdcall Begin();
		virtual long __stdcall Validate(unsigned int uLine, const char* pFile, unsigned long* pTokens, unsigned int uCount);
	};

	class CFragmentRegisterAllocator
	{
	public:
		~CFragmentRegisterAllocator();
	};

	class CProgram
	{
	public:
		virtual ~CProgram();
	protected:
		long ReadWriteInfo();
		long Error(CNode* pNode, unsigned int uCode, const char* szFmt, ...);
	};

	class CShaderProgram : public CProgram
	{
	public:
		unsigned char m_pad04[0x0c];            // +0x04
		CPool** m_ppPools;                      // +0x10
		CArgument** m_ppArgs;                   // +0x14
		CInstruction** m_ppInsts;               // +0x18
		unsigned char m_pad1c[0x0c];            // +0x1c
		unsigned int m_uInputCount;             // +0x28
		unsigned char m_pad2c[0x40];            // +0x2c
		unsigned int m_uFlags;                  // +0x6c
		unsigned char m_pad70[0x5c];            // +0x70
		unsigned int m_bError;                  // +0xcc
		unsigned char m_padD0[0x10];            // +0xd0
		CInstruction* m_pInst;                  // +0xe0
		unsigned char m_padE4[0x08];            // +0xe4
		unsigned long* m_pBuffer;               // +0xec
		unsigned int m_uTokenCount;             // +0xf0
		unsigned char m_padF4[0x08];            // +0xf4
		unsigned int m_uValidatedTokens;        // +0xfc
		unsigned char m_pad100[0x04];           // +0x100
		void* m_pData104;                       // +0x104
		unsigned char m_pad108[0x10];           // +0x108
		int m_field118;                         // +0x118
		int m_aTempRegs[4];                     // +0x11c
		unsigned int m_field12c;                // +0x12c
		unsigned int m_field130;                // +0x130
		unsigned char m_pad134[0x34];           // +0x134
		CValidator* m_pValidator;               // +0x168
		CFragmentRegisterAllocator m_alloc16c;  // +0x16c
		unsigned char m_pad170[0x1f];           // +0x170
		CFragmentRegisterAllocator m_alloc18c;  // +0x18c

		virtual ~CShaderProgram();

	protected:
		long Reset();
		long EmitDP2ADD();
		virtual long FindInput(CArgument* pArg, unsigned long& uReg, unsigned long& uCount);
		virtual long EmitSrc(unsigned long dwReg, unsigned long dwMod, unsigned long uPred);
		long ValidModifier(unsigned int uArg);
		virtual long PredRegister(CArgument* pArg, unsigned long* pOut);

		long EmitReg(unsigned long dwReg);
		long EmitInstComplex(
			unsigned long op,
			unsigned int* dst,
			unsigned int dstCount,
			unsigned int* src0,
			unsigned int* src1,
			unsigned int* src2,
			unsigned int stride,
			unsigned long a,
			unsigned long b,
			unsigned long c);
	};

	CShaderProgram::~CShaderProgram()
	{
		delete m_pBuffer;
		delete m_pData104;
		if (m_pValidator)
		{
			m_pValidator->Release();
			m_pValidator = 0;
		}
	}

	long CShaderProgram::Reset()
	{
		m_field118 = -1;
		for (int i = 0; i < 4; ++i)
		{
			m_aTempRegs[i] = -1;
		}
		m_field12c = 0;
		m_field130 = 0;
		long hr = ReadWriteInfo();
		if (hr < 0)
		{
			return hr;
		}
		return 0;
	}

	long CShaderProgram::EmitDP2ADD()
	{
		unsigned int uCount = m_pInst->m_uOp & 0xfffff;
		unsigned int uDstCount = m_pInst->m_uDstCount;
		unsigned int* pDst = m_pInst->m_pDst;
		unsigned int* pArgs = m_pInst->m_pArgs;
		return EmitInstComplex(
			0x5a,
			pDst,
			uDstCount,
			pArgs,
			pArgs + uCount,
			pArgs + uCount * 2,
			uCount,
			0,
			0,
			0);
	}

	long CShaderProgram::FindInput(CArgument* pArg, unsigned long& uReg, unsigned long& uCount)
	{
		uCount = 1;
		uReg = pArg->m_uIndex;
		if (uReg >= m_uInputCount)
		{
			Error(m_pInst->m_pNode, 0x119a, "maximum input register index exceeded");
			return 0x80004005;
		}
		return 0;
	}

	long CShaderProgram::EmitSrc(unsigned long dwReg, unsigned long dwMod, unsigned long uPred)
	{
		unsigned long tok = dwReg | dwMod;
		long hr = EmitReg(tok);
		if (hr < 0)
		{
			return hr;
		}
		if (tok & 0x2000)
		{
			CArgument* pArg = m_ppArgs[uPred];
			unsigned long pred = (pArg->m_uIndex & 0x7ff) | 0xb0000000;
			switch (pArg->m_uComp)
			{
			case 0:
				pred |= 0x000000;
				break;
			case 1:
				pred |= 0x550000;
				break;
			case 2:
				pred |= 0xaa0000;
				break;
			case 3:
				pred |= 0xff0000;
				break;
			default:
				break;
			}
			EmitReg(pred);
		}
		return 0;
	}

	long CShaderProgram::ValidModifier(unsigned int uArg)
	{
		CArgument* pArg = m_ppArgs[uArg];
		if (pArg->m_uStartInst != (unsigned int)-1 && !(m_uFlags & 0x10000000))
		{
			for (unsigned int i = pArg->m_uStartInst; i <= pArg->m_uEndInst; ++i)
			{
				CInstruction* pInst = m_ppInsts[i];
				if ((pInst->m_uOp & 0xf0000000) == 0x60000000)
				{
					for (unsigned int j = 0; j < pInst->m_uNumArgs; ++j)
					{
						if (pInst->m_pArgs[j] == uArg)
						{
							return 1;
						}
					}
				}
			}
		}
		return 0;
	}

	long CShaderProgram::PredRegister(CArgument* pArg, unsigned long* pOut)
	{
		unsigned long val = 0;
		unsigned int uPred = pArg->m_uPred;
		if (uPred != (unsigned int)-1)
		{
			CArgument* pPred = m_ppArgs[uPred];
			if (m_ppPools[pPred->m_uPool]->m_uFlags & 8)
			{
				val = (pPred->m_uIndex & 0x7ff) | 0xb0001000;
				switch (pPred->m_uComp)
				{
				case 0:
					val |= 0x000000;
					break;
				case 1:
					val |= 0x550000;
					break;
				case 2:
					val |= 0xaa0000;
					break;
				case 3:
					val |= 0xff0000;
					break;
				default:
					break;
				}
				if (pArg->m_uNegate == 0)
				{
					val |= 0x0d000000;
				}
			}
		}
		if (pOut)
		{
			*pOut = val;
		}
		return 0;
	}
}
