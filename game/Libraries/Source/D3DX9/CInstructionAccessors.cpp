// cl: /O1 /MD
// Leaf accessors and opcode predicates for D3DXShader::CInstruction from
// Summer 2003 d3dx9.lib.

namespace D3DXShader
{
	class CInstruction
	{
	public:
		unsigned int GetSize();
		unsigned int GetParameters();
		int IsNOP();
		int IsCLIP();
		int IsUnary();
		int IsBinary();
		int IsTexture();
		int IsMOV();
		int IsNEG();
		int IsDOT();
		int IsREPEAT();
		int IsTernary();
		int IsPerComponent();
		long Instance(CInstruction *pInst);

	private:
		unsigned int m_uOpcode;
		unsigned int m_uTotalParams;
		unsigned int m_pad[13];
		unsigned int m_uInstance;
	};

	unsigned int CInstruction::GetSize()
	{
		return m_uOpcode & 0x000fffff;
	}

	unsigned int CInstruction::GetParameters()
	{
		return m_uTotalParams / (m_uOpcode & 0x000fffff);
	}

	int CInstruction::IsNOP()
	{
		return (m_uOpcode & 0xfff00000) == 0;
	}

	int CInstruction::IsCLIP()
	{
		return (m_uOpcode & 0xfff00000) == 0x11000000;
	}

	int CInstruction::IsUnary()
	{
		return (m_uOpcode & 0xf0000000) == 0x10000000;
	}

	int CInstruction::IsBinary()
	{
		return (m_uOpcode & 0xf0000000) == 0x20000000;
	}

	int CInstruction::IsTexture()
	{
		return (m_uOpcode & 0xf0000000) == 0x60000000;
	}

	int CInstruction::IsMOV()
	{
		return (m_uOpcode & 0xfff00000) == 0x10000000;
	}

	int CInstruction::IsNEG()
	{
		return (m_uOpcode & 0xfff00000) == 0x10100000;
	}

	int CInstruction::IsDOT()
	{
		return (m_uOpcode & 0xfff00000) == 0x50000000;
	}

	int CInstruction::IsREPEAT()
	{
		return (m_uOpcode & 0xfff00000) == 0x20900000;
	}

	int CInstruction::IsTernary()
	{
		return (m_uOpcode & 0xf0000000) == 0x30000000;
	}

	int CInstruction::IsPerComponent()
	{
		unsigned int uCat = m_uOpcode & 0xf0000000;
		return (uCat >= 0x10000000 && uCat <= 0x40000000);
	}

	long CInstruction::Instance(CInstruction *pInst)
	{
		if (!pInst)
			return (long)0x80004005;
		m_uInstance = pInst->m_uInstance;
		return 0;
	}
}
