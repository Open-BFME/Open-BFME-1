// cl: /O1 /MD
namespace D3DXShader {

struct ScalarInst {
    unsigned int pad00;
    unsigned int arg04;
    unsigned int* arg08;
    unsigned int arg0c;
    unsigned int* arg10;
};

class CShaderProgram {
protected:
    unsigned char m_pad04[0xdc];
    ScalarInst* m_pInst;
    unsigned char m_padE4[0x54];
    void* m_p138;
    unsigned char m_pad13C[0x4c];
    unsigned int m_count188;
    unsigned char m_pad18C[0x1c];
    unsigned int m_count1a8;
    unsigned int m_count1ac;

    long Emit(unsigned long token);
    long EmitInstScalar(
        unsigned long op,
        unsigned int* dst,
        unsigned int* src,
        unsigned int arg4,
        unsigned int arg5,
        unsigned long arg6,
        int arg7);

    long EmitReg(unsigned long reg);
    long EmitRCP();
    long EmitEXP();
    long EmitLOG();
    long EmitRSQ();
    virtual unsigned int CalcNumExtraSymbolTableEntries();
};

long CShaderProgram::EmitReg(unsigned long reg) {
    long hr = Emit(reg);
    if (hr < 0)
        return hr;
    return 0;
}

long CShaderProgram::EmitRCP() {
    ScalarInst* inst = m_pInst;
    return EmitInstScalar(6, inst->arg10, inst->arg08, inst->arg0c, inst->arg04, 0, 0);
}

long CShaderProgram::EmitEXP() {
    ScalarInst* inst = m_pInst;
    return EmitInstScalar(14, inst->arg10, inst->arg08, inst->arg0c, inst->arg04, 0, 0);
}

long CShaderProgram::EmitLOG() {
    ScalarInst* inst = m_pInst;
    return EmitInstScalar(15, inst->arg10, inst->arg08, inst->arg0c, inst->arg04, 0, 0);
}

long CShaderProgram::EmitRSQ() {
    ScalarInst* inst = m_pInst;
    return EmitInstScalar(7, inst->arg10, inst->arg08, inst->arg0c, inst->arg04, 0, 0);
}

unsigned int CShaderProgram::CalcNumExtraSymbolTableEntries() {
    if (m_p138 == 0)
        return 0;
    return m_count1ac + m_count1a8 + m_count188;
}

} // namespace D3DXShader
