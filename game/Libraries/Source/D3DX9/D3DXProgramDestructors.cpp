// cl: /O1 /MD /EHs-c-
// Destructors of cprogram.obj, cpsprogram.obj, cvsprogram.obj and
// cfxlprogram.obj in the Summer 2003 D3DX. Archive symbols, sections and
// boundaries: identity_evidence/d3dx9-unclaimed-comdats.md.
//
// Each body re-seats its own class's table (the transforms have an empty base
// destructor; the programs continue in CShaderProgram's at 0x00AB8350). The
// archive classes keep their names and their complete virtual order, read from
// the archive's named tables. The destructor definitions belong to
// address-named descendants that add nothing, so they do not collide with
// d3dx9.lib's own definitions. With exception handling off, as
// here, the tables, deleting destructors and inline destructors this unit emits
// for the archive classes are byte-identical to the archive's.
struct ID3DXBuffer;
struct _D3DXSHADER_CONSTANTINFO;

namespace D3DXShader
{
	class CArgument;
	class CCommentBlock;
	class CInstruction;
	class CNodeVariable;

	class CTransform
	{
	public:
		virtual ~CTransform() {}
		virtual long Apply();
	};

	class Rva00A6C484Transform : public CTransform
	{
	public:
		virtual ~Rva00A6C484Transform();
	};

	Rva00A6C484Transform::~Rva00A6C484Transform()
	{
	}

	// CTReorderInstructions::~CTReorderInstructions
	class Rva00A6C4C0ReorderInstructions : public CTransform
	{
	public:
		virtual ~Rva00A6C4C0ReorderInstructions();
	};

	Rva00A6C4C0ReorderInstructions::~Rva00A6C4C0ReorderInstructions()
	{
	}

	class CProgram
	{
	public:
		virtual ~CProgram();
		virtual long IndexSemantic(CArgument *argument, int index);
		virtual long GenerateCode(ID3DXBuffer **buffer, CProgram *program);

	protected:
		virtual long InitCaps();
		virtual long Translate();
		virtual long Reschedule();
		virtual long Constrain();
	};

	class CShaderProgram : public CProgram
	{
	public:
		virtual ~CShaderProgram();
		virtual long IndexSemantic(CArgument *argument, int index);
		virtual long GenerateCode(ID3DXBuffer **buffer, CProgram *program);

	protected:
		virtual long Reschedule();
		virtual int ViolatesPortConstraints(CInstruction *instruction, unsigned int *);
		virtual long EmitInstructions();
		virtual long PatternMatch();
		virtual long ValidateOutput();
		virtual int ViolatesWriteLim(CInstruction *instruction, unsigned int);
		virtual long EmitVersion();
		virtual long EmitDEF(unsigned int, float *);
		virtual long EmitDEFi(unsigned int, unsigned int *);
		virtual long EmitDCL(CArgument *argument, unsigned long *);
		virtual long EmitObjectDCL(CArgument *argument);
		virtual long FindObjectDims();
		virtual unsigned long CoIssue(unsigned long);
		virtual long EmitSize();
		virtual long EmitDest(unsigned long, unsigned long, unsigned long);
		virtual long EmitSrc(unsigned long, unsigned long, unsigned long);
		virtual long DestRegister(CArgument *argument, unsigned long *, unsigned long *, int *);
		virtual long DestMask(unsigned int *, unsigned int, unsigned long *, int);
		virtual long SrcRegister(CArgument *argument, unsigned long *, unsigned long *);
		virtual long SrcSwizzle(unsigned int *, unsigned int, unsigned long, unsigned long *);
		virtual long PredRegister(CArgument *argument, unsigned long *);
		virtual long TempRegister(unsigned int, unsigned int *, unsigned int, unsigned int *, unsigned int);
		virtual long FindOutput(CArgument *argument, unsigned long &, unsigned long &, int *);
		virtual long FindInput(CArgument *argument, unsigned long &, unsigned long &);
		virtual unsigned int CalcNumExtraSymbolTableEntries();
		virtual long AddExtraSymbolTableEntries(CCommentBlock *block, _D3DXSHADER_CONSTANTINFO *info, unsigned int);
		virtual long AddUserOffsetInfo(CNodeVariable *variable, _D3DXSHADER_CONSTANTINFO *info);
	};

	class CPSProgram : public CShaderProgram
	{
	public:
		virtual ~CPSProgram() {}
		virtual long IndexSemantic(CArgument *argument, int index);
		virtual long GenerateCode(ID3DXBuffer **buffer, CProgram *program);

	protected:
		virtual long InitCaps();
		virtual long Translate();
		virtual long Constrain();
		virtual int ViolatesPortConstraints(CInstruction *instruction, unsigned int *);
		virtual long EmitInstructions();
		virtual long PatternMatch();
		virtual long ValidateOutput();
		virtual int ViolatesWriteLim(CInstruction *instruction, unsigned int);
		virtual long EmitVersion();
		virtual long EmitDCL(CArgument *argument, unsigned long *);
		virtual long EmitObjectDCL(CArgument *argument);
		virtual long FindObjectDims();
		virtual long EmitSize();
		virtual long DestMask(unsigned int *, unsigned int, unsigned long *, int);
		virtual long SrcSwizzle(unsigned int *, unsigned int, unsigned long, unsigned long *);
		virtual long FindOutput(CArgument *argument, unsigned long &, unsigned long &, int *);
		virtual long FindInput(CArgument *argument, unsigned long &, unsigned long &);
	};

	class Rva00A92B55PSProgram : public CPSProgram
	{
	public:
		virtual ~Rva00A92B55PSProgram();
	};

	Rva00A92B55PSProgram::~Rva00A92B55PSProgram()
	{
	}

	class CVSProgram : public CShaderProgram
	{
	public:
		virtual ~CVSProgram() {}
		virtual long IndexSemantic(CArgument *argument, int index);
		virtual long GenerateCode(ID3DXBuffer **buffer, CProgram *program);

	protected:
		virtual long InitCaps();
		virtual long Translate();
		virtual long Constrain();
		virtual int ViolatesPortConstraints(CInstruction *instruction, unsigned int *);
		virtual long EmitInstructions();
		virtual long PatternMatch();
		virtual long ValidateOutput();
		virtual int ViolatesWriteLim(CInstruction *instruction, unsigned int);
		virtual long EmitVersion();
		virtual long EmitDCL(CArgument *argument, unsigned long *);
		virtual long EmitSize();
		virtual long EmitSrc(unsigned long, unsigned long, unsigned long);
		virtual long FindOutput(CArgument *argument, unsigned long &, unsigned long &, int *);
		virtual long FindInput(CArgument *argument, unsigned long &, unsigned long &);
	};

	class Rva00A95F8EVSProgram : public CVSProgram
	{
	public:
		virtual ~Rva00A95F8EVSProgram();
	};

	Rva00A95F8EVSProgram::~Rva00A95F8EVSProgram()
	{
	}

	class CFXLProgram : public CShaderProgram
	{
	public:
		virtual ~CFXLProgram() {}
		virtual long IndexSemantic(CArgument *argument, int index);
		virtual long GenerateCode(ID3DXBuffer **buffer, CProgram *program);

	protected:
		virtual long InitCaps();
		virtual long Reschedule();
	};

	class Rva00A98C9FFXLProgram : public CFXLProgram
	{
	public:
		virtual ~Rva00A98C9FFXLProgram();
	};

	Rva00A98C9FFXLProgram::~Rva00A98C9FFXLProgram()
	{
	}
}
