// cl: /O1 /MD
namespace D3DXShader {

class CInstruction;

struct InstData {
    unsigned int token00;
    unsigned int arg04;
    unsigned int* arg08;
    unsigned int arg0c;
    unsigned int* arg10;
};

class CShaderProgram {
protected:
    unsigned char m_pad04[0xdc];
    InstData* m_pInst;
    unsigned char m_padE4[0x08];
    unsigned long* m_pBuffer;
    unsigned int m_dwCount;
    unsigned char m_padF4[0x48];
    unsigned int m_field13c;

    virtual long VFunc00();
    virtual long VFunc04();
    virtual long VFunc08();
    virtual long VFunc0C();
    virtual long VFunc10();
    virtual long VFunc14();
    virtual long VFunc18();
    virtual long VFunc1C();
    virtual long VFunc20();
    virtual long VFunc24();
    virtual long VFunc28();
    virtual long VFunc2C();
    virtual long VFunc30();
    virtual long VFunc34();
    virtual long VFunc38();
    virtual long VFunc3C();
    virtual long VFunc40();
    virtual long VFunc44();
    virtual long VFunc48();
    virtual long VFunc4C();

    long Assure(unsigned int count);
    long EmitInst(unsigned long op);
    long ValidateInst();
    long MatchSourceModifier(
        unsigned int a,
        unsigned int b,
        unsigned int* c,
        unsigned int d,
        CInstruction* e,
        int f);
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

    long Emit(unsigned long token);
    long EmitENDLOOP();
    long EmitENDLOOP_INC();
    long EmitANDELSE();
    long EmitANDENDIF();
    long MatchNEG(int arg);
};

long CShaderProgram::Emit(unsigned long token) {
    long hr = Assure(1);
    if (hr < 0)
        return hr;
    m_pBuffer[m_dwCount++] = token;
    return 0;
}

long CShaderProgram::EmitENDLOOP() {
    long hr = EmitInst(0x27);
    if (hr < 0)
        return hr;
    hr = VFunc4C();
    if (hr < 0)
        return hr;
    hr = ValidateInst();
    if (hr < 0)
        return hr;
    return 0;
}

long CShaderProgram::EmitENDLOOP_INC() {
    long hr = EmitInst(0x1d);
    if (hr < 0)
        return hr;
    hr = VFunc4C();
    if (hr < 0)
        return hr;
    hr = ValidateInst();
    if (hr < 0)
        return hr;
    return 0;
}

long CShaderProgram::EmitANDELSE() {
    long hr = EmitInst(0x2a);
    if (hr < 0)
        return hr;
    hr = VFunc4C();
    if (hr < 0)
        return hr;
    hr = ValidateInst();
    if (hr < 0)
        return hr;
    return 0;
}

long CShaderProgram::EmitANDENDIF() {
    long hr = EmitInst(0x2b);
    if (hr < 0)
        return hr;
    hr = VFunc4C();
    if (hr < 0)
        return hr;
    hr = ValidateInst();
    if (hr < 0)
        return hr;
    return 0;
}

long CShaderProgram::MatchNEG(int arg) {
    m_field13c = 0;
    return MatchSourceModifier(0x80000, 0xe0000, m_pInst->arg08, 0x80000, 0, arg);
}

} // namespace D3DXShader
