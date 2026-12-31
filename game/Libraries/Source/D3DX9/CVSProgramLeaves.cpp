// cl: /O1 /MD /EHs-c-

struct ID3DXBuffer;
struct _D3DXSHADER_CONSTANTINFO;

namespace D3DXShader {

class CArgument {
public:
    unsigned char m_pad00[0x0c];
    unsigned long m_dw0C;
    unsigned char m_pad10[0x58];
    union {
        unsigned long m_dw68;
        struct {
            unsigned short m_w68;
            unsigned short m_w6A;
        };
    };
};

class CCommentBlock;
class CInstruction;
class CNodeVariable;

class CProgram {
public:
    virtual ~CProgram();
    virtual long IndexSemantic(CArgument* argument, int index);
    virtual long GenerateCode(ID3DXBuffer** buffer, CProgram* program);

protected:
    virtual long InitCaps();
    virtual long Translate();
    virtual long Reschedule();
    virtual long Constrain();

    long RemoveDeadCode();
    long CompactArguments();
    long CompactInstructions();

    unsigned char m_pad04[0xbc];
    unsigned long m_dwVersion;
};

class CShaderProgram : public CProgram {
public:
    CShaderProgram();
    virtual ~CShaderProgram();
    virtual long IndexSemantic(CArgument* argument, int index);
    virtual long GenerateCode(ID3DXBuffer** buffer, CProgram* program);

protected:
    virtual long Reschedule();
    virtual int ViolatesPortConstraints(CInstruction* instruction, unsigned int*);
    virtual long EmitInstructions();
    virtual long PatternMatch();
    virtual long ValidateOutput();
    virtual int ViolatesWriteLim(CInstruction* instruction, unsigned int);
    virtual long EmitVersion();
    virtual long EmitDEF(unsigned int, float*);
    virtual long EmitDEFi(unsigned int, unsigned int*);
    virtual long EmitDCL(CArgument* argument, unsigned long*);
    virtual long EmitObjectDCL(CArgument* argument);
    virtual long FindObjectDims();
    virtual unsigned long CoIssue(unsigned long);
    virtual long EmitSize();
    virtual long EmitDest(unsigned long, unsigned long, unsigned long);
    virtual long EmitSrc(unsigned long, unsigned long, unsigned long);
    virtual long DestRegister(CArgument* argument, unsigned long*, unsigned long*, int*);
    virtual long DestMask(unsigned int*, unsigned int, unsigned long*, int);
    virtual long SrcRegister(CArgument* argument, unsigned long*, unsigned long*);
    virtual long SrcSwizzle(unsigned int*, unsigned int, unsigned long, unsigned long*);
    virtual long PredRegister(CArgument* argument, unsigned long*);
    virtual long TempRegister(unsigned int, unsigned int*, unsigned int, unsigned int*, unsigned int);
    virtual long FindOutput(CArgument* argument, unsigned long&, unsigned long&, int*);
    virtual long FindInput(CArgument* argument, unsigned long&, unsigned long&);
    virtual unsigned int CalcNumExtraSymbolTableEntries();
    virtual long AddExtraSymbolTableEntries(CCommentBlock* block, _D3DXSHADER_CONSTANTINFO* info, unsigned int);
    virtual long AddUserOffsetInfo(CNodeVariable* variable, _D3DXSHADER_CONSTANTINFO* info);

    long ConstrainPorts();
    long Reset();
    long Emit(unsigned long token);
    long ValidateInst();

    unsigned char m_padC4[0x28];
    unsigned long* m_pdwCode;
    unsigned long m_dwCodeSize;
    unsigned long m_padF4;
    unsigned long m_dwSizeOffset;
    unsigned char m_padFC[0x38];
    int m_bFlag134;
};

class CVSProgram : public CShaderProgram {
public:
    CVSProgram(int bFlag);
    virtual ~CVSProgram() {}
    virtual long IndexSemantic(CArgument* argument, int index);
    virtual long GenerateCode(ID3DXBuffer** buffer, CProgram* program);

protected:
    virtual long InitCaps();
    virtual long Translate();
    virtual long Constrain();
    virtual int ViolatesPortConstraints(CInstruction* instruction, unsigned int*);
    virtual long EmitInstructions();
    virtual long PatternMatch();
    virtual long ValidateOutput();
    virtual int ViolatesWriteLim(CInstruction* instruction, unsigned int);
    virtual long EmitVersion();
    virtual long EmitDCL(CArgument* argument, unsigned long*);
    virtual long EmitSize();
    virtual long EmitSrc(unsigned long, unsigned long, unsigned long);
    virtual long FindOutput(CArgument* argument, unsigned long&, unsigned long&, int*);
    virtual long FindInput(CArgument* argument, unsigned long&, unsigned long&);

    int m_bFlag138;
};

CVSProgram::CVSProgram(int bFlag)
    : m_bFlag138(bFlag) {
}

long CVSProgram::GenerateCode(ID3DXBuffer** buffer, CProgram* program) {
    m_bFlag134 = (m_dwVersion & 0xffff) > 0x100;
    return CShaderProgram::GenerateCode(buffer, program);
}

long CVSProgram::EmitSize() {
    if ((m_dwVersion & 0xffff) >= 0x200) {
        m_pdwCode[m_dwSizeOffset] |= ((m_dwCodeSize - m_dwSizeOffset - 1) << 24);
    }
    return 0;
}

long CVSProgram::FindInput(CArgument* argument, unsigned long& reg, unsigned long& type) {
    if ((argument->m_dw68 & 0xffff) == 0xffff) {
        type = 0;
        reg = argument->m_w6A;
    } else {
        type = 1;
        reg = argument->m_dw0C;
    }
    return 0;
}

long CVSProgram::Constrain() {
    long hr;
    if ((hr = ConstrainPorts()) < 0)
        return hr;
    if ((hr = RemoveDeadCode()) < 0)
        return hr;
    if ((hr = CompactArguments()) < 0)
        return hr;
    if ((hr = CompactInstructions()) < 0)
        return hr;
    Reset();
    return 0;
}

long CVSProgram::EmitVersion() {
    long hr;
    if (m_bFlag138) {
        hr = Emit(m_dwVersion & 0x7fffffff);
        if (hr < 0)
            return hr;
    } else {
        hr = Emit(m_dwVersion);
        if (hr < 0)
            return hr;
    }
    if ((hr = ValidateInst()) < 0)
        return hr;
    return 0;
}

} // namespace D3DXShader
