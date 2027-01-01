// cl: /O1 /MD
namespace D3DXShader
{
	class CInstruction
	{
	public:
		unsigned char m_pad00[0x14];    // +0x00
		unsigned int m_uNumParents;     // +0x14
		unsigned int* m_pParents;       // +0x18
		unsigned int m_uNumChildren;    // +0x1c
		unsigned int* m_pChildren;      // +0x20
		unsigned int m_uColor;          // +0x24
		unsigned int m_uColor2;         // +0x28
	};

	class CProgram
	{
	};

	class CShaderProgram : public CProgram
	{
	public:
		// vptr at +0x00 (4 bytes)
		unsigned char m_pad04[0xe8];    // +0x04
		unsigned int* m_pTokens;        // +0xec
		unsigned char m_padF0[0x08];    // +0xf0
		unsigned int m_uTokenCount;     // +0xf8

	protected:
		long ColorParents(CInstruction** ppInsts, CInstruction* pInst, unsigned int uColor);
		long ColorParents2(CInstruction** ppInsts, CInstruction* pInst, unsigned int uColor);
		long ColorChildren(CInstruction** ppInsts, CInstruction* pInst, unsigned int uColor);
		long ColorChildren2(CInstruction** ppInsts, CInstruction* pInst, unsigned int uColor);
		virtual long EmitDest(unsigned long dwReg, unsigned long dwMask, unsigned long dwRel);
		long EmitReg(unsigned long dwReg);
	};

	long CShaderProgram::ColorParents(CInstruction** ppInsts, CInstruction* pInst, unsigned int uColor)
	{
		if (pInst->m_uColor != uColor)
		{
			pInst->m_uColor = uColor;
			for (unsigned int i = 0; i < pInst->m_uNumParents; ++i)
			{
				ColorParents(ppInsts, ppInsts[pInst->m_pParents[i]], uColor);
			}
		}
		return 0;
	}

	long CShaderProgram::ColorParents2(CInstruction** ppInsts, CInstruction* pInst, unsigned int uColor)
	{
		if (pInst->m_uColor2 != uColor)
		{
			pInst->m_uColor2 = uColor;
			for (unsigned int i = 0; i < pInst->m_uNumParents; ++i)
			{
				ColorParents2(ppInsts, ppInsts[pInst->m_pParents[i]], uColor);
			}
		}
		return 0;
	}

	long CShaderProgram::ColorChildren(CInstruction** ppInsts, CInstruction* pInst, unsigned int uColor)
	{
		if (pInst->m_uColor != uColor)
		{
			pInst->m_uColor = uColor;
			for (unsigned int i = 0; i < pInst->m_uNumChildren; ++i)
			{
				ColorChildren(ppInsts, ppInsts[pInst->m_pChildren[i]], uColor);
			}
		}
		return 0;
	}

	long CShaderProgram::ColorChildren2(CInstruction** ppInsts, CInstruction* pInst, unsigned int uColor)
	{
		if (pInst->m_uColor2 != uColor)
		{
			pInst->m_uColor2 = uColor;
			for (unsigned int i = 0; i < pInst->m_uNumChildren; ++i)
			{
				ColorChildren2(ppInsts, ppInsts[pInst->m_pChildren[i]], uColor);
			}
		}
		return 0;
	}

	long CShaderProgram::EmitDest(unsigned long dwReg, unsigned long dwMask, unsigned long dwRel)
	{
		long hr = EmitReg(dwReg | dwMask);
		if (hr < 0)
		{
			return hr;
		}
		if (dwRel != 0)
		{
			hr = EmitReg(dwRel);
			if (hr < 0)
			{
				return hr;
			}
			m_pTokens[m_uTokenCount] |= 0x10000000;
		}
		return 0;
	}
}
