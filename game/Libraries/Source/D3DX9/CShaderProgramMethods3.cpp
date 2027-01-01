// cl: /O1 /MD /GX-
// Additional methods for D3DXShader::CShaderProgram from Summer 2003 d3dx9.lib.

#include <string.h>

#pragma intrinsic(memcpy)

namespace D3DXShader
{
	class CInstruction
	{
	public:
		unsigned int m_pad00[2];    // 0x00..0x07
		unsigned int *m_puSrc;      // 0x08
	};

	class CVar;

	class CShaderProgram
	{
	public:
		virtual void Vt0() = 0;  // 0x00
		virtual void Vt1() = 0;  // 0x04
		virtual void Vt2() = 0;  // 0x08
		virtual void Vt3() = 0;  // 0x0C
		virtual void Vt4() = 0;  // 0x10
		virtual void Vt5() = 0;  // 0x14
		virtual void Vt6() = 0;  // 0x18
		virtual void Vt7() = 0;  // 0x1C
		virtual void Vt8() = 0;  // 0x20
		virtual void Vt9() = 0;  // 0x24
		virtual void Vt10() = 0; // 0x28
		virtual void Vt11() = 0; // 0x2C
		virtual void Vt12() = 0; // 0x30
		virtual void Vt13() = 0; // 0x34
		virtual void Vt14() = 0; // 0x38
		virtual void Vt15() = 0; // 0x3C
		virtual void Vt16() = 0; // 0x40
		virtual void Vt17() = 0; // 0x44
		virtual void Vt18() = 0; // 0x48
		virtual long EndInst();  // 0x4C
		virtual void Vt20() = 0; // 0x50
		virtual long EmitSrc(unsigned int uReg, unsigned int uSwiz, unsigned int uMod); // 0x54
		virtual void Vt22() = 0; // 0x58
		virtual void Vt23() = 0; // 0x5C
		virtual long GetVarSrc(CVar *pVar, unsigned int *puReg, unsigned int *puMod); // 0x60

	protected:
		long EmitInst(unsigned long uOp);
		long ValidateInst();
		long EmitLOOP_INC();
		long Assure(unsigned int uAdd);

	private:
		unsigned int m_pad04[4];          // 0x04..0x13
		CVar **m_ppVars;                  // 0x14
		unsigned int m_pad18[0x32];       // 0x18..0xDF
		CInstruction *m_pCurInst;         // 0xE0
		unsigned int m_padE4[2];          // 0xE4..0xEB
		unsigned int *m_puCode;           // 0xEC
		unsigned int m_uCodeLen;          // 0xF0
		unsigned int m_uCodeCap;          // 0xF4
	};

	long CShaderProgram::EmitLOOP_INC()
	{
		long hr = EmitInst(0x1b);
		if (hr < 0)
			return hr;
		unsigned int uReg = 0;
		hr = EmitSrc(0xf0000800, 0xe40000, 0);
		if (hr < 0)
			return hr;
		unsigned int uSwiz;
		hr = GetVarSrc(m_ppVars[m_pCurInst->m_puSrc[0]], &uReg, &uSwiz);
		if (hr < 0)
			return hr;
		hr = EmitSrc(uReg, 0xe40000, uSwiz);
		if (hr < 0)
			return hr;
		hr = EndInst();
		if (hr < 0)
			return hr;
		hr = ValidateInst();
		if (hr < 0)
			return hr;
		return 0;
	}

	long CShaderProgram::Assure(unsigned int uAdd)
	{
		unsigned int uCap = m_uCodeCap ? m_uCodeCap : 0x400;
		while (m_uCodeLen + uAdd > uCap)
			uCap *= 2;
		if (uCap != m_uCodeCap)
		{
			unsigned int *puNew = new unsigned int[uCap];
			if (!puNew)
				return 0x8007000E;
			memcpy(puNew, m_puCode, m_uCodeLen * sizeof(unsigned int));
			delete[] m_puCode;
			m_puCode = puNew;
			m_uCodeCap = uCap;
		}
		return 0;
	}
}
