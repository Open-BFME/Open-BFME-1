// cl: /O1 /MD /GX-
// Leaf member functions from Summer 2003 d3dx9.lib:
// D3DXTex::CDataCollector, D3DXTex::CCodec_A32B32G32R32F,
// D3DXShader::CNodeExpression.
#include <string.h>
#pragma intrinsic(memset, memcpy)

extern "C" {
__declspec(dllimport) int __stdcall WriteFile(
    void* hFile,
    const void* lpBuffer,
    unsigned long nNumberOfBytesToWrite,
    unsigned long* lpNumberOfBytesWritten,
    void* lpOverlapped);
}

struct D3DXCOLOR {
    float r, g, b, a;
};

struct D3DX_BLT;

namespace D3DXCore {

class CFile {
public:
    void* m_hFile;        // +0x00
    void* m_hMapping;     // +0x04
    void* m_pvData;       // +0x08
    unsigned int m_cb;    // +0x0C

    ~CFile();
    long Create(const void* pvData, int bUnicode);
};

class CBuffer {
public:
    virtual void __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    static long __stdcall Create(unsigned long cb, CBuffer** ppBuffer);
};

} // namespace D3DXCore

// ---------------------------------------------------------------------------
// D3DXTex::CDataCollector & CCodec_A32B32G32R32F
// ---------------------------------------------------------------------------
namespace D3DXTex {

class CDataCollector : public D3DXCore::CFile {
public:
    unsigned long m_uMode;         // +0x10
    D3DXCore::CBuffer* m_pBuffer;  // +0x14
    unsigned char* m_pbCache;      // +0x18
    unsigned long m_cbCache;       // +0x1C
    unsigned long m_cbWritten;     // +0x20

    ~CDataCollector();
    long Setup(const void* pvData, unsigned long uMode);
    long Flush();
};

CDataCollector::~CDataCollector() {
    Flush();
    D3DXCore::CBuffer* pBuffer = m_pBuffer;
    if (pBuffer) {
        pBuffer->Release();
    }
    if (m_pbCache) {
        operator delete(m_pbCache);
    }
}

long CDataCollector::Setup(const void* pvData, unsigned long uMode) {
    long hr;
    if (uMode == 0 || uMode == 1) {
        m_pbCache = static_cast<unsigned char*>(operator new(0x10000));
        if (!m_pbCache) {
            return 0x8007000EL;
        }
        hr = Create(pvData, uMode == 1);
        if (hr < 0) {
            return hr;
        }
        m_uMode = 1;
        return 0;
    }
    if (uMode == 2) {
        hr = D3DXCore::CBuffer::Create(0x400, reinterpret_cast<D3DXCore::CBuffer**>(const_cast<void*>(pvData)));
        if (hr < 0) {
            return hr;
        }
        m_pBuffer = *reinterpret_cast<D3DXCore::CBuffer**>(const_cast<void*>(pvData));
        m_uMode = 2;
        return 0;
    }
    return 0x80004005L;
}

long CDataCollector::Flush() {
    unsigned long cbWritten;
    switch (m_uMode) {
    case 0:
    case 2:
        return 0;
    case 1:
        if (m_cbCache == 0) {
            return 0;
        }
        if (WriteFile(m_hFile, m_pbCache, m_cbCache, &cbWritten, 0)) {
            m_cbWritten += m_cbCache;
            m_cbCache = 0;
            return cbWritten;
        }
        break;
    }
    return 0x80004005L;
}

class CCodec {
protected:
    CCodec(D3DX_BLT* pBlt, unsigned int uBPP, unsigned long dwFlags);

    void ColorKey(D3DXCOLOR* pColors);
    D3DXCOLOR* EncodeGamma22(D3DXCOLOR* pColors);
    void DecodeGamma22(D3DXCOLOR* pColors);

public:
    virtual ~CCodec();
    virtual void Decode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR* pColor) = 0;
    virtual void Encode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR* pColor) = 0;

protected:
    unsigned char m_pad04[0x0C];
    unsigned int m_bGamma;      // +0x10
    unsigned char m_pad14[0x04];
    unsigned int m_bColorKey;   // +0x18
    unsigned char m_pad1C[0x04];
    unsigned char* m_pData;     // +0x20
    unsigned char m_pad24[0x3C];
    unsigned int m_RowPitch;    // +0x60
    unsigned int m_SlicePitch;  // +0x64
    unsigned int m_Width;       // +0x68
};

class CCodec_A32B32G32R32F : public CCodec {
public:
    CCodec_A32B32G32R32F(D3DX_BLT* pBlt);
    virtual void Decode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR* pColor);
    virtual void Encode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR* pColor);
};

CCodec_A32B32G32R32F::CCodec_A32B32G32R32F(D3DX_BLT* pBlt)
    : CCodec(pBlt, 0x80, 4) {
}

void CCodec_A32B32G32R32F::Encode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR* pColor) {
    if (m_bGamma) {
        pColor = EncodeGamma22(pColor);
    }
    memcpy(m_pData + uRow * m_RowPitch + uSlice * m_SlicePitch, pColor, m_Width * sizeof(D3DXCOLOR));
}

void CCodec_A32B32G32R32F::Decode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR* pColor) {
    memcpy(pColor, m_pData + uRow * m_RowPitch + uSlice * m_SlicePitch, m_Width * sizeof(D3DXCOLOR));
    if (m_bColorKey) {
        ColorKey(pColor);
    }
    if (m_bGamma) {
        DecodeGamma22(pColor);
    }
}

} // namespace D3DXTex

// ---------------------------------------------------------------------------
// D3DXShader::CNodeExpression
// ---------------------------------------------------------------------------
namespace D3DXShader {

enum _D3DXEXPR_OP {
    D3DXEO_NONE = 0,
};

struct D3DXTOKEN {
    unsigned long dw[8];
};

class CNode {
public:
    CNode() {}
    CNode(int type) : m_Type(type) {}
    virtual int IsEqual(CNode* pNode);
    virtual CNode* Copy();

protected:
    int m_Type;              // +0x04
    unsigned int m_field08;  // +0x08
    unsigned int m_field0C;  // +0x0C
};

class CNodeExpression : public CNode {
public:
    CNodeExpression();
    CNodeExpression(CNode* pType, _D3DXEXPR_OP op, CNode* pLeft, CNode* pRight, int bSideEffect, const D3DXTOKEN* pToken);

protected:
    CNode* m_pType;          // +0x10
    unsigned int m_field14;  // +0x14
    unsigned int m_field18;  // +0x18
    _D3DXEXPR_OP m_op;       // +0x1C
    CNode* m_pLeft;          // +0x20
    CNode* m_pRight;         // +0x24
    int m_bSideEffect;       // +0x28
    unsigned int m_pad2C;    // +0x2C
    D3DXTOKEN m_Token;       // +0x30..+0x4F
};

CNodeExpression::CNodeExpression() : CNode(0x0D) {
    m_field08 = 0;
    m_field0C = 0;
    m_pType = 0;
    m_field14 = 0;
    m_field18 = 0;
    m_op = D3DXEO_NONE;
    m_pLeft = 0;
    m_pRight = 0;
    m_bSideEffect = 1;
    memset(&m_Token, 0, sizeof(m_Token));
}

CNodeExpression::CNodeExpression(CNode* pType, _D3DXEXPR_OP op, CNode* pLeft, CNode* pRight, int bSideEffect, const D3DXTOKEN* pToken)
    : CNode(0x0D) {
    m_field08 = 0;
    m_field0C = 0;
    m_pType = pType;
    m_field14 = 0;
    m_field18 = 0;
    m_op = op;
    m_pLeft = pLeft;
    m_pRight = pRight;
    m_bSideEffect = bSideEffect;
    m_Token = *pToken;
}

} // namespace D3DXShader
