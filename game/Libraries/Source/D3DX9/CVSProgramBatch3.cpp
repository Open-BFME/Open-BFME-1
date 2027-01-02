// cl: /O1 /MD /EHs-c-

namespace D3DXShader {

class CNode {
public:
    unsigned char m_pad00[0x04];
    unsigned long m_dwFlags;    // +0x04
};

class CArgument {
public:
    unsigned char m_pad00[0x04];
    unsigned int m_uNode;       // +0x04
    unsigned int m_u08;         // +0x08
    unsigned int m_uReg;        // +0x0c
    unsigned int m_u10;         // +0x10
};

struct CInstruction {
    unsigned char m_pad00[0x3c];
    CNode* m_pNode;             // +0x3c
};

class CProgram {
public:
    virtual ~CProgram();

protected:
    long __cdecl Error(CNode* pNode, unsigned int uCode, const char* szFmt, ...);

    unsigned char m_pad04[0x10];
    CArgument** m_ppArgs;       // +0x14
    unsigned char m_pad18[0xa8];
    unsigned long m_dwVersion;  // +0xc0
};

class CShaderProgram : public CProgram {
public:
    virtual ~CShaderProgram();
    virtual void Vt1();         // +0x04
    virtual void Vt2();         // +0x08
    virtual void Vt3();         // +0x0c
    virtual void Vt4();         // +0x10
    virtual void Vt5();         // +0x14
    virtual void Vt6();         // +0x18
    virtual void Vt7();         // +0x1c
    virtual void Vt8();         // +0x20
    virtual void Vt9();         // +0x24
    virtual void Vt10();        // +0x28
    virtual void Vt11();        // +0x2c
    virtual void Vt12();        // +0x30
    virtual void Vt13();        // +0x34
    virtual void Vt14();        // +0x38
    virtual void Vt15();        // +0x3c
    virtual void Vt16();        // +0x40
    virtual void Vt17();        // +0x44
    virtual void Vt18();        // +0x48
    virtual long EndInst();     // +0x4c
    virtual long EmitDst(unsigned long, unsigned long, unsigned long); // +0x50
    virtual long EmitSrc(unsigned long, unsigned long, unsigned long); // +0x54
    virtual void Vt22();        // +0x58
    virtual void Vt23();        // +0x5c
    virtual long GetVarSrc(CArgument* pArg, unsigned long* puReg, unsigned long* puMod); // +0x60
    virtual long SrcSwizzle(unsigned int* puArgs, unsigned int cArgs, unsigned long dwMask, unsigned long* pdwSwiz); // +0x64

protected:
    long EmitInst(unsigned long uOp);
    long ValidateInst();

    unsigned char m_padC4[0x1c];
    CInstruction* m_pInst;      // +0xe0
};

class CVSProgram : public CShaderProgram {
public:
    virtual ~CVSProgram();

protected:
    long EmitAddress(unsigned int uArg);

    unsigned char m_padE4[0x34];
    unsigned int m_uLastAddress; // +0x118
};

long CVSProgram::EmitAddress(unsigned int uArg) {
    CArgument* pArg = m_ppArgs[uArg];
    if ((m_dwVersion & 0xffff) <= 0x100) {
        Error(m_pInst->m_pNode, 0x119f, "relative addressing not supported in vs_1_0 instruction set");
        return 0x80004001;
    }

    if (pArg->m_u08 != (unsigned int)-1) {
        long hr = EmitAddress(pArg->m_u08);
        if (hr < 0)
            return hr;
    }

    if (m_uLastAddress == uArg)
        return 0;

    long hr = EmitInst(1);
    if (hr < 0)
        return hr;

    hr = EmitDst(0xb0000000, 0x10000, 0);
    if (hr < 0)
        return hr;

    unsigned long dwReg, dwMod, dwSwiz;
    hr = GetVarSrc(pArg, &dwReg, &dwMod);
    if (hr < 0)
        return hr;

    hr = SrcSwizzle(&uArg, 1, 0x10000, &dwSwiz);
    if (hr < 0)
        return hr;

    hr = EmitSrc(dwReg, dwSwiz, dwMod);
    if (hr < 0)
        return hr;

    hr = EndInst();
    if (hr < 0)
        return hr;

    hr = ValidateInst();
    if (hr < 0)
        return hr;

    m_uLastAddress = uArg;
    return 0;
}

} // namespace D3DXShader
