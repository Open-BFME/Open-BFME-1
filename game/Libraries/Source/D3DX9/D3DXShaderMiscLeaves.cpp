// cl: /O1 /MD
// Miscellaneous leaf methods for D3DXShader classes from Summer 2003 d3dx9.lib.

namespace D3DXCore
{
	class CAlloc
	{
	public:
		unsigned char *Alloc(unsigned int uSize, unsigned int uAlign);
	};
}

class Rva00A43687SizeOptDeleting
{
public:
	virtual ~Rva00A43687SizeOptDeleting();
};

namespace D3DXShader
{
	extern int D3DXData01351400;
	extern D3DXCore::CAlloc *D3DXData01351404;

	class CCommentBlock
	{
	public:
		CCommentBlock(unsigned long dwFourCC);
		unsigned int SizeInDwords();

	private:
		unsigned long m_dwFourCC;
		unsigned int m_uSize;
		void *m_pHead;
		void **m_ppTail;
	};

	CCommentBlock::CCommentBlock(unsigned long dwFourCC)
	{
		m_dwFourCC = dwFourCC;
		m_uSize = 0;
		m_pHead = 0;
		m_ppTail = &m_pHead;
	}

	unsigned int CCommentBlock::SizeInDwords()
	{
		return ((m_uSize + 3) >> 2) + 2;
	}

	class CFragmentRegisterAllocator
	{
	public:
		CFragmentRegisterAllocator();

	private:
		Rva00A43687SizeOptDeleting *m_pPool[7];
	};

	CFragmentRegisterAllocator::CFragmentRegisterAllocator()
	{
		for (int i = 0; i < 7; ++i)
			m_pPool[i] = 0;
	}

	class CInstruction
	{
	public:
		static unsigned int *__stdcall Alloc(unsigned int uCount);
		static void __stdcall operator delete(void *pMem);

	private:
		unsigned char m_pad[0x70];
		CInstruction *m_pNext;
	};

	unsigned int *__stdcall CInstruction::Alloc(unsigned int uCount)
	{
		return (unsigned int *)D3DXData01351404->Alloc(uCount * sizeof(unsigned int), 0x10);
	}

	void __stdcall CInstruction::operator delete(void *pMem)
	{
		if (pMem)
		{
			CInstruction *pInst = (CInstruction *)pMem;
			pInst->m_pNext = (CInstruction *)D3DXData01351400;
			D3DXData01351400 = (int)pInst;
		}
	}

	class CTErrors
	{
	public:
		CTErrors();
		long SetWarningLevel(unsigned int uLevel);

	private:
		unsigned int m_pad0[4];
		unsigned int m_uWarningLevel;
		unsigned int m_pad1[3];
	};

	CTErrors::CTErrors()
	{
		m_pad0[0] = 0;
		m_pad0[1] = 0;
		m_pad0[2] = 0;
		m_pad0[3] = 0;
		m_uWarningLevel = 1;
		m_pad1[0] = 0;
		m_pad1[1] = 0;
		m_pad1[2] = 0;
	}

	long CTErrors::SetWarningLevel(unsigned int uLevel)
	{
		if (uLevel > 4)
			return (long)0x80004005;
		m_uWarningLevel = uLevel;
		return 0;
	}
}
