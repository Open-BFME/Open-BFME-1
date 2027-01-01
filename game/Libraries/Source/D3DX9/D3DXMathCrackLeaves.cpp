// cl: /O1 /MD
// Leaf member functions from Summer 2003 d3dx9.lib:
// D3DXCore::CFile, CD3DXCrackDecl, CD3DXCrackDecl1, DXCrackFVF.

struct _D3DVERTEXELEMENT9 {
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};

extern "C" {
__declspec(dllimport) int __stdcall CloseHandle(void* hObject);
__declspec(dllimport) int __stdcall UnmapViewOfFile(const void* lpBaseAddress);
unsigned int __stdcall D3DXGetDeclVertexSize(const _D3DVERTEXELEMENT9* pDecl, unsigned int Stream);
}

// ---------------------------------------------------------------------------
// D3DXCore::CFile
// ---------------------------------------------------------------------------
namespace D3DXCore {

class CFile {
public:
    void* m_hFile;        // +0x00
    void* m_hMapping;     // +0x04
    void* m_pvData;       // +0x08
    unsigned int m_cb;    // +0x0C

    CFile();
    long Close();
};

CFile::CFile() {
    m_hFile = (void*)-1;
    m_hMapping = (void*)-1;
    m_pvData = 0;
    m_cb = 0;
}

long CFile::Close() {
    if (m_pvData != 0) {
        UnmapViewOfFile(m_pvData);
        m_pvData = 0;
        m_cb = 0;
    }
    if (m_hMapping != (void*)-1) {
        CloseHandle(m_hMapping);
        m_hMapping = (void*)-1;
    }
    if (m_hFile != (void*)-1) {
        CloseHandle(m_hFile);
        m_hFile = (void*)-1;
    }
    return 0;
}

} // namespace D3DXCore

// ---------------------------------------------------------------------------
// CD3DXCrackDecl / CD3DXCrackDecl1
// ---------------------------------------------------------------------------
class CD3DXCrackDecl {
public:
    const _D3DVERTEXELEMENT9* m_pDecl;  // +0x00
    unsigned int m_cElements;           // +0x04
    unsigned char* m_pStreams[16];      // +0x08..+0x47
    unsigned int m_cbStride[16];        // +0x48..+0x87

    CD3DXCrackDecl();
    const _D3DVERTEXELEMENT9* GetSemanticElement(unsigned int Usage, unsigned int UsageIndex);
    long SetStreamSource(unsigned int Stream, void* pData, unsigned int Stride);
};

const _D3DVERTEXELEMENT9* CD3DXCrackDecl::GetSemanticElement(unsigned int Usage, unsigned int UsageIndex) {
    const _D3DVERTEXELEMENT9* pCur = m_pDecl;
    while (pCur->Stream != 0xFF) {
        if (pCur->Usage == Usage && pCur->UsageIndex == UsageIndex) {
            return pCur;
        }
        ++pCur;
    }
    return 0;
}

long CD3DXCrackDecl::SetStreamSource(unsigned int Stream, void* pData, unsigned int Stride) {
    m_pStreams[Stream] = (unsigned char*)pData;
    if (Stride == 0) {
        Stride = D3DXGetDeclVertexSize(m_pDecl, Stream);
    }
    m_cbStride[Stream] = Stride;
    return 0;
}

class CD3DXCrackDecl1 : public CD3DXCrackDecl {
public:
    const _D3DVERTEXELEMENT9* m_pPosition;    // +0x88
    const _D3DVERTEXELEMENT9* m_pWeights;     // +0x8C
    const _D3DVERTEXELEMENT9* m_pIndices;     // +0x90
    const _D3DVERTEXELEMENT9* m_pNormal;      // +0x94
    const _D3DVERTEXELEMENT9* m_pDiffuse;     // +0x98
    const _D3DVERTEXELEMENT9* m_pSpecular;    // +0x9C
    const _D3DVERTEXELEMENT9* m_pTexCoord[8]; // +0xA0..+0xBF

    CD3DXCrackDecl1(const _D3DVERTEXELEMENT9* pDecl);
    long SetDeclaration(const _D3DVERTEXELEMENT9* pDecl);
};

CD3DXCrackDecl1::CD3DXCrackDecl1(const _D3DVERTEXELEMENT9* pDecl) {
    m_pPosition = 0;
    m_pWeights = 0;
    m_pIndices = 0;
    m_pNormal = 0;
    m_pDiffuse = 0;
    m_pSpecular = 0;
    for (int i = 0; i < 8; ++i) {
        m_pTexCoord[i] = 0;
    }
    SetDeclaration(pDecl);
}

// ---------------------------------------------------------------------------
// DXCrackFVF
// ---------------------------------------------------------------------------
class DXCrackFVF {
public:
    unsigned long m_dwFVF;       // +0x00
    unsigned long m_pad[14];     // +0x04..+0x3B
    unsigned long m_cTexCoords;  // +0x3C

    unsigned long CbTexCoordSize(unsigned long iTex);
    void GetTexCoordSizes(unsigned long* rgcbSizes);
};

static const unsigned long s_rgcbTexCoordSizes[4] = { 8, 12, 16, 4 };

unsigned long DXCrackFVF::CbTexCoordSize(unsigned long iTex) {
    if (iTex < m_cTexCoords) {
        return s_rgcbTexCoordSizes[(m_dwFVF >> (iTex * 2 + 16)) & 3];
    }
    return 0;
}

void DXCrackFVF::GetTexCoordSizes(unsigned long* rgcbSizes) {
    unsigned long i;
    for (i = 0; i < m_cTexCoords; ++i) {
        rgcbSizes[i] = s_rgcbTexCoordSizes[(m_dwFVF >> (i * 2 + 16)) & 3];
    }
    for (; i < 8; ++i) {
        rgcbSizes[i] = 0;
    }
}
