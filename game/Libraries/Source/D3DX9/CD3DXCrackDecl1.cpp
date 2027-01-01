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

struct D3DXCOLOR {
    float r;
    float g;
    float b;
    float a;
};

struct _D3DVERTEXELEMENT9 {
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};
typedef _D3DVERTEXELEMENT9 D3DVERTEXELEMENT9;

extern "C" unsigned int __stdcall D3DXGetDeclVertexSize(const _D3DVERTEXELEMENT9* pDecl, unsigned long Stream);

class CD3DXCrackDecl {
public:
    const _D3DVERTEXELEMENT9* m_pDecl;
    unsigned char m_pad04[0x84];

    long SetDeclaration(const _D3DVERTEXELEMENT9* pDecl);
};

class CD3DXCrackDecl1 : public CD3DXCrackDecl {
public:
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
    void ColorGetDiffuse(unsigned char* pVertex, D3DXCOLOR* pColor);
    long SetDeclaration(const _D3DVERTEXELEMENT9* pDecl);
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

void CD3DXCrackDecl1::ColorGetDiffuse(unsigned char* pVertex, D3DXCOLOR* pColor) {
    D3DXCOLOR color;
    const D3DXCOLOR* pSrc;
    if (m_pDiffuse->Type == 4) {
        unsigned long dwColor = *(unsigned long*)(pVertex + m_pDiffuse->Offset);
        const float fScale = 1.0f / 255.0f;
        color.r = fScale * (float)(unsigned char)(dwColor >> 16);
        color.g = fScale * (float)(unsigned char)(dwColor >> 8);
        color.b = fScale * (float)(unsigned char)dwColor;
        color.a = fScale * (float)(unsigned char)(dwColor >> 24);
        pSrc = &color;
    } else {
        pSrc = (const D3DXCOLOR*)(pVertex + m_pDiffuse->Offset);
    }
    *pColor = *pSrc;
}

long CD3DXCrackDecl1::SetDeclaration(const _D3DVERTEXELEMENT9* pDecl) {
    CD3DXCrackDecl::SetDeclaration(pDecl);
    const _D3DVERTEXELEMENT9* pElem = m_pDecl;
    while (pElem->Stream != 0xff) {
        if (pElem->UsageIndex == 0 || pElem->Usage == 5 || pElem->Usage == 10) {
            switch (pElem->Usage) {
            case 0:
                if (pElem->Type == 2)
                    m_pPosition = pElem;
                break;
            case 1:
                if (pElem->Type <= 3)
                    m_pWeights = pElem;
                break;
            case 2:
                if (pElem->Type == 5 || pElem->Type == 4)
                    m_pIndices = pElem;
                break;
            case 3:
                if (pElem->Type == 2)
                    m_pNormal = pElem;
                break;
            case 5:
                if (pElem->Type <= 3 && pElem->UsageIndex < 8)
                    m_pTexCoord[pElem->UsageIndex] = pElem;
                break;
            case 10:
                if (pElem->UsageIndex == 0) {
                    if (pElem->Type == 3 || pElem->Type == 4)
                        m_pDiffuse = pElem;
                } else if (pElem->UsageIndex == 1) {
                    if (pElem->Type == 3 || pElem->Type == 4)
                        m_pSpecular = pElem;
                }
                break;
            }
        }
        pElem++;
    }
    m_cBytesPerVertex = D3DXGetDeclVertexSize(m_pDecl, 0);
    return 0;
}
