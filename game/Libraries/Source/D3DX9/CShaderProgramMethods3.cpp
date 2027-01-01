// cl: /O1 /MD /GX-
// Additional methods for D3DXShader::CShaderProgram from Summer 2003 d3dx9.lib.

#include <string.h>

#pragma intrinsic(memcpy)

namespace D3DXShader
{
	struct CNode
	{
		unsigned int m_pad00;
		unsigned int m_Type;       // +0x04
		unsigned int m_pad08[0x0E];
		const char *m_szFile;      // +0x40
		unsigned int m_uLine;      // +0x44
	};

	class CInstruction
	{
	public:
		unsigned int m_uFlags;      // 0x00
		unsigned int m_pad04;       // 0x04
		unsigned int *m_puSrc;      // 0x08
		unsigned int m_pad0C;       // 0x0C
		unsigned int *m_puDst;      // 0x10
		unsigned int m_pad14[0x0A]; // 0x14..0x3B
		CNode *m_pNode;             // 0x3C
	};

	class CVar
	{
	public:
		unsigned int m_pad00;
		unsigned int m_uType;       // 0x04
	};

	class IValidator
	{
	public:
		virtual void Vt0() = 0;
		virtual void Vt1() = 0;
		virtual void Vt2() = 0;
		virtual void Vt3() = 0;
		virtual long __stdcall Validate(const char *szFile, unsigned int uLine, unsigned int *puCode, unsigned int uCount) = 0; // 0x10
	};

	struct SDebugEntry
	{
		unsigned int m_u00;
		unsigned int m_u04;
		unsigned int m_u08[4];
	};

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
		virtual void Vt25() = 0; // 0x64
		virtual void Vt26() = 0; // 0x68
		virtual long AllocTemp(unsigned int uPool, unsigned int *puOut, unsigned int uCount, unsigned int uA, unsigned int uB); // 0x6C

	protected:
		long Emit(unsigned long uTok);
		long EmitInst(unsigned long uOp);
		long EmitInstComplex(unsigned long uOp, unsigned int *puDst, unsigned int uDstCount, unsigned int *puSrc0, unsigned int *puSrc1, unsigned int *puSrc2, unsigned int uSrcCount, unsigned long uA, unsigned long uB, unsigned long uC);
		long ValidateInst();
		long EmitNRM();
		long EmitLOOP_INC();
		long Assure(unsigned int uAdd);

	private:
		unsigned int m_pad04[4];          // 0x04..0x13
		CVar **m_ppVars;                  // 0x14
		unsigned int m_pad18[0x1C];       // 0x18..0x87
		unsigned int m_uRegType;          // 0x88
		unsigned int m_pad8C[0x0E];       // 0x8C..0xC3
		unsigned int m_uFlags;            // 0xC4
		unsigned int m_padC8;             // 0xC8
		int m_bError;                     // 0xCC
		unsigned int m_padD0[3];          // 0xD0..0xDB
		unsigned int m_uPool;             // 0xDC
		CInstruction *m_pCurInst;         // 0xE0
		unsigned int m_uLine;             // 0xE4
		unsigned int m_padE8;             // 0xE8
		unsigned int *m_puCode;           // 0xEC
		unsigned int m_uCodeLen;          // 0xF0
		unsigned int m_uCodeCap;          // 0xF4
		unsigned int m_uInstStart;        // 0xF8
		unsigned int m_uValidated;        // 0xFC
		unsigned int m_pad100;            // 0x100
		SDebugEntry *m_pDebug;            // 0x104
		unsigned int m_uDebugCount;       // 0x108
		unsigned int m_uDebugCap;         // 0x10C
		unsigned int m_pad110[0x16];      // 0x110..0x167
		IValidator *m_pValidator;         // 0x168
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

	long CShaderProgram::EmitInst(unsigned long uOp)
	{
		if ((m_uFlags & 1) && m_pDebug)
		{
			if (m_uDebugCount >= m_uDebugCap)
			{
				SDebugEntry *pNew = new SDebugEntry[m_uDebugCap * 2];
				if (!pNew)
					return 0x8007000E;
				memcpy(pNew, m_pDebug, m_uDebugCount * sizeof(SDebugEntry));
				delete[] m_pDebug;
				m_pDebug = pNew;
				m_uDebugCap *= 2;
			}
			m_pDebug[m_uDebugCount].m_u00 = m_uLine;
			m_pDebug[m_uDebugCount].m_u04 = m_uCodeLen * 4;
			for (unsigned int i = 0; i < 4; i++)
				m_pDebug[m_uDebugCount].m_u08[i] = (unsigned int)-1;
			m_uDebugCount++;
		}
		m_uInstStart = m_uCodeLen;
		Emit(uOp);
		return 0;
	}
}
