// cl: /O1 /MD /EHs-c-

namespace D3DXShader {

struct CNode {
    unsigned char m_pad00[0x04];
    unsigned long m_dwFlags;    // +0x04 (0x10 in byte 0)
};

class CArgument {
public:
    unsigned char m_pad00[0x04];
    unsigned int m_uNode;       // +0x04
    unsigned int m_u08;         // +0x08
    unsigned int m_uReg;        // +0x0c
    unsigned int m_u10;         // +0x10
    unsigned char m_pad14[0x54];
    union {
        unsigned long m_dw68;   // +0x68
        struct {
            unsigned short m_w68;
            unsigned short m_w6A;
        };
    };
};

struct CInstruction {
    unsigned short m_pad00;
    unsigned short m_wFlags;    // +0x02 (test word ptr [eax+2], 0xfff0)
    unsigned int m_cSrcs;       // +0x04
    unsigned int* m_pSrcs;      // +0x08
};

class CProgram {
public:
    virtual ~CProgram();

protected:
    unsigned char m_pad04[0x0c];
    CNode** m_ppNodes;          // +0x10
    CArgument** m_ppArgs;       // +0x14
    unsigned char m_pad18[0xa8];
    unsigned long m_dwVersion;  // +0xc0
};

class CShaderProgram : public CProgram {
public:
    virtual ~CShaderProgram();

protected:
    long EmitReg(unsigned long dwToken);

    unsigned char m_padC4[0x1c];
    CInstruction* m_pInst;      // +0xe0
};

class CVSProgram : public CShaderProgram {
public:
    virtual ~CVSProgram();

protected:
    virtual long EmitSrc(unsigned long, unsigned long, unsigned long);
    virtual long FindOutput(CArgument* pArg, unsigned long& dwIndex, unsigned long& dwType, int* pbScalar);
};

long CVSProgram::EmitSrc(unsigned long dwToken, unsigned long dwMod, unsigned long uArg) {
    long hr;
    dwToken |= dwMod;
    if ((hr = EmitReg(dwToken)) < 0)
        return hr;

    if ((dwToken & 0x2000) && (m_dwVersion & 0xffff) >= 0x200) {
        CArgument* pArg = m_ppArgs[uArg];
        unsigned long dwRel;
        if (m_ppNodes[pArg->m_uNode]->m_dwFlags & 0x10) {
            dwRel = 0xf0e40800;
        } else {
            dwRel = (pArg->m_uReg & 0x7ff) | 0xb0000000;
            switch (pArg->m_u10) {
            case 0:
                dwRel |= 0x000000;
                break;
            case 1:
                dwRel |= 0x550000;
                break;
            case 2:
                dwRel |= 0xaa0000;
                break;
            case 3:
                dwRel |= 0xff0000;
                break;
            }
        }
        EmitReg(dwRel);
    }
    return 0;
}

long CVSProgram::FindOutput(CArgument* pArg, unsigned long& dwIndex, unsigned long& dwType, int* pbScalar) {
    unsigned long dwUsage = pArg->m_dw68 & 0xffff;
    dwIndex = pArg->m_w6A;
    if (pbScalar)
        *pbScalar = 0;

    if (dwUsage == 1) {
        if (dwIndex == 0) {
            dwType = 4;
            dwIndex = 0;
            return 0;
        }
    } else if (dwUsage == 5) {
        if (dwIndex == 0) {
            dwType = 4;
            dwIndex = 2;
            if (pbScalar)
                *pbScalar = 1;
            return 0;
        }
    } else if (dwUsage == 0xc) {
        if (dwIndex == 0) {
            dwType = 4;
            dwIndex = 1;
            if (pbScalar)
                *pbScalar = 1;
            return 0;
        }
    } else if (dwUsage == 0xb) {
        if (dwIndex < 2) {
            dwType = 5;
            return 0;
        }
    } else if (dwUsage == 6) {
        if (dwIndex < 8) {
            dwType = 6;
            return 0;
        }
    } else if (dwUsage == 0xffff) {
        dwType = 0;
        return 0;
    }
    return 0x80004005;
}

} // namespace D3DXShader
