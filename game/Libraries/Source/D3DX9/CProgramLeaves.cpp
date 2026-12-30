// cl: /O1 /MD /EHs-c-
// vendored=d3dx9-summer2003; reconstructed in C++

namespace D3DXShader {

class CArgument {
public:
    unsigned char m_pad00[0x14];
    unsigned int m_u14;
    int m_i18;
};

class CNode {
public:
    unsigned char m_pad00[0x30];
    unsigned int m_remap;
    unsigned int m_pad34;
    unsigned int m_origin;
};

class CBaseProgram {
public:
    virtual ~CBaseProgram();
};

class CProgram : public CBaseProgram {
public:
    unsigned int m_pad04;
    unsigned int m_numNodes;       // +0x08
    unsigned int m_pad0c;
    unsigned int m_pad10;
    CNode** m_nodes;               // +0x14
    unsigned char m_pad18[0x10];
    unsigned int m_cap28;          // +0x28
    unsigned int m_cap2c;          // +0x2c
    unsigned int m_cap30;          // +0x30
    unsigned int m_pad34;
    unsigned int m_cap38;          // +0x38
    unsigned char m_pad3c[0x30];
    unsigned int m_cap6c;          // +0x6c
    unsigned int m_cap70;          // +0x70
    unsigned char m_pad74[0x54];
    void* m_pData;                 // +0xc8

    virtual ~CProgram();

protected:
    virtual long InitCaps();
    long IdentityRemap();
    unsigned int Remap(unsigned int idx);
    unsigned int Origin(unsigned int idx);

private:
    long MergePredicates(CArgument* pDst, CArgument* pSrc);
    long MergePredicates(unsigned int* pDstMask, int* pDstNeg, unsigned int srcMask, int srcNeg);
};

long CProgram::IdentityRemap() {
    for (unsigned int i = 0; i < m_numNodes; ++i) {
        m_nodes[i]->m_remap = i;
    }
    return 0;
}

unsigned int CProgram::Remap(unsigned int idx) {
    if (idx != (unsigned int)-1)
        return m_nodes[idx]->m_remap;
    return (unsigned int)-1;
}

unsigned int CProgram::Origin(unsigned int idx) {
    if (idx != (unsigned int)-1) {
        unsigned int origin = m_nodes[idx]->m_origin;
        if (origin != (unsigned int)-1)
            return origin;
    }
    return idx;
}

CProgram::~CProgram() {
    delete m_pData;
}

long CProgram::MergePredicates(CArgument* pDst, CArgument* pSrc) {
    return MergePredicates(&pDst->m_u14, &pDst->m_i18, pSrc->m_u14, pSrc->m_i18);
}

long CProgram::InitCaps() {
    m_cap30 = 0;
    m_cap6c &= ~3u;
    m_cap70 |= 8u;
    m_cap28 = 0x40;
    m_cap2c = 0x40;
    m_cap38 = 0x2000;
    return 0;
}

} // namespace D3DXShader
