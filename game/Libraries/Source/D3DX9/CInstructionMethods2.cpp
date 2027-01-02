// cl: /O1 /MD
// Additional methods for D3DXShader::CInstruction from Summer 2003 d3dx9.lib.

#include <string.h>
#pragma intrinsic(memset)

namespace D3DXCore
{
	class CAlloc
	{
	public:
		unsigned char *Alloc(unsigned int cbSize, unsigned int cbAlign);
	};
}

namespace D3DXShader
{
	extern int D3DXData01351400;
	extern D3DXCore::CAlloc *D3DXData01351404;

	class CInstruction
	{
	public:
		static void *__stdcall operator new(unsigned int cbSize);
		static unsigned int *__stdcall Alloc(unsigned int uCount);
		CInstruction();
		long Initialize(unsigned long dwOp, unsigned int uNumSrcs, unsigned int uNumDsts, int bSkipCheck);
		unsigned int GetInputs(unsigned int uParam, unsigned int **ppInputs);
		int IsSpecial();
		int IsScalar();
		int IsSymetric();
		int IsCopy();
		int IsCombine();
		int IsFlowControl();

	private:
		unsigned int m_uOpcode;        // 0x00
		unsigned int m_uTotalParams;   // 0x04
		unsigned int *m_pInputs;       // 0x08
		unsigned int m_u0C;            // 0x0C
		unsigned int *m_u10;           // 0x10
		unsigned int m_u14;            // 0x14
		unsigned int m_u18;            // 0x18
		unsigned int m_u1C;            // 0x1C
		unsigned int m_u20;            // 0x20
		unsigned int m_u24;            // 0x24
		unsigned int m_u28;            // 0x28 (uninitialized in ctor)
		unsigned int m_u2C;            // 0x2C
		unsigned int m_u30;            // 0x30
		unsigned int m_u34;            // 0x34
		unsigned int m_u38;            // 0x38
		unsigned int m_u3C;            // 0x3C
		unsigned int m_InlineInputs[8];  // 0x40
		unsigned int m_InlineOutputs[4]; // 0x60
	};

	void *__stdcall CInstruction::operator new(unsigned int cbSize)
	{
		if (D3DXData01351400)
		{
			void *p = (void *)D3DXData01351400;
			D3DXData01351400 = *(int *)((char *)p + 0x70);
			return p;
		}
		return D3DXData01351404->Alloc(cbSize, 0x10);
	}

	CInstruction::CInstruction()
	{
		m_u30 = 0xffffffff;
		m_u34 = 0xffffffff;
		m_uOpcode = 0;
		m_uTotalParams = 0;
		m_pInputs = 0;
		m_u0C = 0;
		m_u10 = 0;
		m_u14 = 0;
		m_u18 = 0;
		m_u1C = 0;
		m_u20 = 0;
		m_u24 = 0;
		m_u2C = 0;
		m_u38 = 0;
		m_u3C = 0;
	}

	unsigned int CInstruction::GetInputs(unsigned int uParam, unsigned int **ppInputs)
	{
		unsigned int uSize = m_uOpcode & 0x000fffff;
		unsigned int uOffset = uSize * uParam;
		if (uOffset + uSize > m_uTotalParams)
		{
			if (ppInputs)
				*ppInputs = 0;
			return 0;
		}
		if (ppInputs)
			*ppInputs = &m_pInputs[uOffset];
		return uSize;
	}

	int CInstruction::IsSpecial()
	{
		if ((m_uOpcode & 0xf0000000) == 0x60000000)
			return 1;
		return (m_uOpcode & 0xfff00000) == 0x50100000;
	}

	int CInstruction::IsScalar()
	{
		unsigned int uOp = m_uOpcode & 0xfff00000;
		if (uOp == 0x10300000 || uOp == 0x10400000 || uOp == 0x10500000 ||
		    uOp == 0x10600000 || uOp == 0x10700000)
			return 1;
		return 0;
	}

	int CInstruction::IsSymetric()
	{
		unsigned int uOp = m_uOpcode & 0xfff00000;
		if (uOp == 0x20000000 || uOp == 0x20100000 || uOp == 0x20400000 ||
		    uOp == 0x20500000 || uOp == 0x50000000)
			return 1;
		return 0;
	}

	int CInstruction::IsCopy()
	{
		unsigned int uOp = m_uOpcode & 0xfff00000;
		if (uOp == 0x10000000 || uOp == 0x10100000 || uOp == 0x11200000 ||
		    uOp == 0x20700000 || uOp == 0x20800000 || uOp == 0x20900000)
			return 1;
		return 0;
	}

	int CInstruction::IsCombine()
	{
		unsigned int uOp = m_uOpcode & 0xfff00000;
		if (uOp == 0x20700000 || uOp == 0x20800000 || uOp == 0x11500000)
			return 1;
		return 0;
	}

	int CInstruction::IsFlowControl()
	{
		switch (m_uOpcode & 0xfff00000)
		{
		case 0x10f00000:
		case 0x11100000:
		case 0x11200000:
		case 0x11300000:
		case 0x11400000:
		case 0x11500000:
		case 0x20700000:
		case 0x20800000:
		case 0x20900000:
		case 0xf3000000:
		case 0xf3100000:
		case 0xf3200000:
		case 0xf3300000:
		case 0xf3400000:
		case 0xf3500000:
		case 0xf3600000:
		case 0xf3700000:
		case 0xf3800000:
		case 0xf3900000:
		case 0xf3a00000:
		case 0xf3b00000:
		case 0xf3c00000:
		case 0xf3d00000:
		case 0xf3e00000:
		case 0xf3f00000:
		case 0xf4000000:
		case 0xf4100000:
		case 0xf4200000:
		case 0xf4300000:
		case 0xf4400000:
		case 0xf4500000:
		case 0xf4600000:
		case 0xf4700000:
		case 0xf4a00000:
		case 0xf4b00000:
			return 1;
		}
		return 0;
	}

	long CInstruction::Initialize(unsigned long dwOp, unsigned int uNumSrcs, unsigned int uNumDsts, int bSkipCheck)
	{
		unsigned int uSize = dwOp & 0x000fffff;

		m_uOpcode = dwOp;
		m_uTotalParams = uNumSrcs;
		m_u0C = uNumDsts;

		if (!bSkipCheck)
		{
			switch (dwOp & 0xf0000000)
			{
			case 0x00000000:
				uNumSrcs = 0;
				uNumDsts = 0;
				break;
			case 0x10000000:
				uNumSrcs = uSize;
				uNumDsts = uSize;
				break;
			case 0x20000000:
				uNumSrcs = uSize * 2;
				uNumDsts = uSize;
				break;
			case 0x30000000:
				uNumSrcs = uSize * 3;
				uNumDsts = uSize;
				break;
			case 0x40000000:
				uNumSrcs = uSize * 4;
				uNumDsts = uSize;
				break;
			case 0x50000000:
				switch (dwOp & 0xfff00000)
				{
				case 0x50000000:
					uNumSrcs = uSize * 2;
					if (uNumDsts == (unsigned int)-1)
						uNumDsts = 1;
					break;
				case 0x50100000:
					uNumSrcs = uSize;
					uNumDsts = uSize;
					break;
				case 0x50200000:
					uNumSrcs = uSize;
					uNumDsts = 1;
					break;
				}
				break;
			case 0x60000000:
				switch (dwOp & 0xfff00000)
				{
				case 0x60000000:
					uNumSrcs = 4;
					uNumDsts = 4;
					break;
				case 0x60100000:
					uNumSrcs = 8;
					uNumDsts = 4;
					break;
				case 0x60200000:
					uNumSrcs = 8;
					uNumDsts = 4;
					break;
				case 0x60300000:
					uNumSrcs = 8;
					uNumDsts = 4;
					break;
				case 0x60400000:
					uNumSrcs = 4;
					uNumDsts = 4;
					break;
				case 0x60500000:
					uNumSrcs = 8;
					uNumDsts = 4;
					break;
				case 0x60600000:
					uNumSrcs = 8;
					uNumDsts = 4;
					break;
				case 0x60700000:
					uNumSrcs = 8;
					uNumDsts = 4;
					break;
				case 0x60800000:
					uNumSrcs = 6;
					uNumDsts = 4;
					break;
				case 0x60900000:
					uNumSrcs = 12;
					uNumDsts = 4;
					break;
				case 0x60a00000:
					uNumSrcs = 8;
					uNumDsts = 4;
					break;
				case 0x60b00000:
					uNumSrcs = 8;
					uNumDsts = 4;
					break;
				case 0x60c00000:
					uNumSrcs = 6;
					uNumDsts = 4;
					break;
				case 0x60d00000:
					uNumSrcs = 12;
					uNumDsts = 4;
					break;
				case 0x60e00000:
					uNumSrcs = 8;
					uNumDsts = 4;
					break;
				case 0x60f00000:
					uNumSrcs = 8;
					uNumDsts = 4;
					break;
				}
				break;
			}

			if (m_uTotalParams == (unsigned int)-1)
				m_uTotalParams = uNumSrcs;
			if (m_u0C == (unsigned int)-1)
				m_u0C = uNumDsts;
			if (m_uTotalParams != uNumSrcs || m_u0C != uNumDsts ||
			    m_uTotalParams == (unsigned int)-1 || m_u0C == (unsigned int)-1)
				return (long)0x80004005;
		}

		if (m_uTotalParams <= 8)
		{
			m_pInputs = m_InlineInputs;
		}
		else
		{
			m_pInputs = Alloc(m_uTotalParams);
			if (!m_pInputs)
				return (long)0x8007000e;
		}

		if (m_u0C <= 4)
		{
			m_u10 = m_InlineOutputs;
		}
		else
		{
			m_u10 = Alloc(m_u0C);
			if (!m_u10)
				return (long)0x8007000e;
		}

		memset(m_pInputs, 0xff, m_uTotalParams * sizeof(unsigned int));
		memset(m_u10, 0xff, m_u0C * sizeof(unsigned int));
		m_u24 = 0;
		m_u2C = 0;
		m_u38 = 0;
		m_u3C = 0;
		return 0;
	}
}
