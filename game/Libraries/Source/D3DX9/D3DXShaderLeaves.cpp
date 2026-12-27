// cl: /O1 /MD
// Leaf COMDATs of the D3DX shader compiler and mesh loader objects in the
// Summer 2003 D3DX. Archive symbols, sections and boundaries:
// identity_evidence/d3dx9-unclaimed-comdats.md. Address-qualified names keep
// these definitions apart from d3dx9.lib's own.

namespace D3DXCore
{
	class CAlloc
	{
	public:
		unsigned char *Alloc(unsigned int size, unsigned int alignment);
	};
}

namespace D3DXShader
{
	struct D3DXTOKEN;
	class CInstruction;

	class CNode
	{
	public:
		static unsigned char *__stdcall rva00A452E6Alloc(unsigned int size,
			unsigned int alignment);
		static void __stdcall rva00A3DFD2Delete(void *memory);
		static void __stdcall rva00A6861CPrint(CNode *node);

	protected:
		static D3DXCore::CAlloc *s_pAlloc;
	};

	unsigned char *__stdcall CNode::rva00A452E6Alloc(unsigned int size,
		unsigned int alignment)
	{
		return s_pAlloc->Alloc(size, alignment);
	}

	// CNode's operator delete: nodes live in the pool allocator.
	void __stdcall CNode::rva00A3DFD2Delete(void *)
	{
	}

	void __stdcall CNode::rva00A6861CPrint(CNode *)
	{
	}

	class CNodeUsage
	{
	public:
		static void __stdcall rva00A68B5APrintUsage(unsigned long usage);
	};

	void __stdcall CNodeUsage::rva00A68B5APrintUsage(unsigned long)
	{
	}

	// CPPPragmaDef::CPPPragmaDef
	class Rva00A3CD92PragmaDef
	{
	public:
		Rva00A3CD92PragmaDef();

	private:
		unsigned int m_at00[10];
		unsigned int m_at28;
	};

	Rva00A3CD92PragmaDef::Rva00A3CD92PragmaDef()
	{
		m_at28 = 0;
	}

	class CTErrors
	{
	public:
		unsigned int rva00A40654WarningCount();

	private:
		unsigned int m_at00[3];
		unsigned int m_warnings;		// +0x0C
	};

	unsigned int CTErrors::rva00A40654WarningCount()
	{
		return m_warnings;
	}

	class CBaseProgram
	{
	public:
		unsigned int rva00A4520DArgumentCount();

	private:
		unsigned int m_at00[2];
		unsigned int m_arguments;		// +0x08
	};

	unsigned int CBaseProgram::rva00A4520DArgumentCount()
	{
		return m_arguments;
	}

	class CProgram
	{
	public:
		long rva00A6F7FFChangeAttrib(unsigned short attribute);
		long rva00A6F804Print(CInstruction **instructions, unsigned int count);
	};

	long CProgram::rva00A6F7FFChangeAttrib(unsigned short)
	{
		return 0;
	}

	long CProgram::rva00A6F804Print(CInstruction **, unsigned int)
	{
		return 0;
	}

	class CParse
	{
	public:
		void rva00A7CA43WarnCastInt(double value, D3DXTOKEN *token);
		void rva00A7CA46WarnCastUint(double value, D3DXTOKEN *token);
	};

	void CParse::rva00A7CA43WarnCastInt(double, D3DXTOKEN *)
	{
	}

	void CParse::rva00A7CA46WarnCastUint(double, D3DXTOKEN *)
	{
	}

	class CPSLegacyProgram
	{
	public:
		long rva00A89791MatchCMP();
	};

	// S_FALSE
	long CPSLegacyProgram::rva00A89791MatchCMP()
	{
		return 1;
	}

	class CShaderProgram
	{
	public:
		long rva00AB713BEmitSrcSwizzle(unsigned long swizzle);
	};

	long CShaderProgram::rva00AB713BEmitSrcSwizzle(unsigned long)
	{
		return 0;
	}
}

// Constructors that store nothing: ID3DXBuffer, ID3DXConstantTable,
// SLoadVertex and SCorner.
#define D3DX_EMPTY_CONSTRUCTOR( NAME ) \
	struct NAME \
	{ \
		NAME(); \
	}; \
	NAME::NAME() \
	{ \
	}

D3DX_EMPTY_CONSTRUCTOR( Rva00A56DF8Buffer )
D3DX_EMPTY_CONSTRUCTOR( Rva00A56DFBConstantTable )
D3DX_EMPTY_CONSTRUCTOR( Rva00A99E77LoadVertex )
D3DX_EMPTY_CONSTRUCTOR( Rva00A99F7BCorner )
