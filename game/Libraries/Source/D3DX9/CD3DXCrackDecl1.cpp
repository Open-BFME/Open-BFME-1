// cl: /O1 /MD

struct D3DXVECTOR2 {
    float x;
    float y;
};

struct D3DXVECTOR3 {
    float x;
    float y;
    float z;
};

struct D3DVERTEXELEMENT9 {
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};

class CD3DXCrackDecl1 {
public:
    unsigned char m_pad0[0x88];
    const D3DVERTEXELEMENT9* m_pPosition;
    const D3DVERTEXELEMENT9* m_pWeights;
    const D3DVERTEXELEMENT9* m_pIndices;
    const D3DVERTEXELEMENT9* m_pNormal;
    const D3DVERTEXELEMENT9* m_pDiffuse;
    const D3DVERTEXELEMENT9* m_pSpecular;
    const D3DVERTEXELEMENT9* m_pTexCoord[8];
    unsigned int m_cBytesPerVertex;

    int BPosition();
    int BWeights();
    int BIndexedWeights();
    int BNormal();
    int BDiffuse();
    int CWeights();
    D3DXVECTOR3* PvGetPosition(unsigned char* pVertex);
    D3DXVECTOR3* PvGetNormal(unsigned char* pVertex);
    float* PfGetWeights(unsigned char* pVertex);
    unsigned long* PdwGetIndices(unsigned char* pVertex);
    D3DXVECTOR2* PuvGetTex1(unsigned char* pVertex);
    unsigned char* GetArrayElem(unsigned char* pVertices, unsigned int iIndex);
    int BTexCoord(unsigned int iTex);
    void SetNormal(unsigned char* pVertex, D3DXVECTOR3* pvNormal);
};

int CD3DXCrackDecl1::BPosition() {
    return m_pPosition != 0;
}

int CD3DXCrackDecl1::BWeights() {
    return m_pWeights != 0;
}

int CD3DXCrackDecl1::BIndexedWeights() {
    return m_pIndices != 0;
}

int CD3DXCrackDecl1::BNormal() {
    return m_pNormal != 0;
}

int CD3DXCrackDecl1::BDiffuse() {
    return m_pDiffuse != 0;
}

int CD3DXCrackDecl1::CWeights() {
    if (m_pWeights == 0) {
        return 0;
    }
    return m_pWeights->Type + 1;
}

D3DXVECTOR3* CD3DXCrackDecl1::PvGetPosition(unsigned char* pVertex) {
    return (D3DXVECTOR3*)(pVertex + m_pPosition->Offset);
}

D3DXVECTOR3* CD3DXCrackDecl1::PvGetNormal(unsigned char* pVertex) {
    return (D3DXVECTOR3*)(pVertex + m_pNormal->Offset);
}

float* CD3DXCrackDecl1::PfGetWeights(unsigned char* pVertex) {
    return (float*)(pVertex + m_pWeights->Offset);
}

unsigned long* CD3DXCrackDecl1::PdwGetIndices(unsigned char* pVertex) {
    return (unsigned long*)(pVertex + m_pIndices->Offset);
}

D3DXVECTOR2* CD3DXCrackDecl1::PuvGetTex1(unsigned char* pVertex) {
    return (D3DXVECTOR2*)(pVertex + m_pTexCoord[0]->Offset);
}

unsigned char* CD3DXCrackDecl1::GetArrayElem(unsigned char* pVertices, unsigned int iIndex) {
    return pVertices + iIndex * m_cBytesPerVertex;
}

int CD3DXCrackDecl1::BTexCoord(unsigned int iTex) {
    return m_pTexCoord[iTex] != 0;
}

void CD3DXCrackDecl1::SetNormal(unsigned char* pVertex, D3DXVECTOR3* pvNormal) {
    if (m_pNormal != 0) {
        *(D3DXVECTOR3*)(pVertex + m_pNormal->Offset) = *pvNormal;
    }
}
