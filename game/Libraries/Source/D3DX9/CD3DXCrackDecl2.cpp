// cl: /O1 /MD

struct _D3DVERTEXELEMENT9 {
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};

extern "C" unsigned int __stdcall D3DXGetDeclLength(const _D3DVERTEXELEMENT9* pDecl);

class CD3DXCrackDecl {
public:
    const _D3DVERTEXELEMENT9* m_pDecl;
    unsigned int m_cElements;
    unsigned char* m_pStreams[16];
    unsigned int m_cbStride[16];

    CD3DXCrackDecl();
    long SetDeclaration(const _D3DVERTEXELEMENT9* pDecl);
    unsigned char* GetVertex(unsigned int Stream, unsigned int Index);
    unsigned char* GetElementPointer(const _D3DVERTEXELEMENT9* pElement, unsigned int Index);
};

CD3DXCrackDecl::CD3DXCrackDecl() {
    for (int i = 0; i < 16; ++i) {
        m_cbStride[i] = 0;
    }
}

long CD3DXCrackDecl::SetDeclaration(const _D3DVERTEXELEMENT9* pDecl) {
    m_pDecl = pDecl;
    m_cElements = D3DXGetDeclLength(pDecl);
    return 0;
}

unsigned char* CD3DXCrackDecl::GetVertex(unsigned int Stream, unsigned int Index) {
    return m_pStreams[Stream] + Index * m_cbStride[Stream];
}

unsigned char* CD3DXCrackDecl::GetElementPointer(const _D3DVERTEXELEMENT9* pElement, unsigned int Index) {
    return m_pStreams[pElement->Stream] + Index * m_cbStride[pElement->Stream] + pElement->Offset;
}
