// cl: /O1 /MD
// Reconstructed D3DX9 (Summer 2003) CProgram and D3DXVECTOR2 leaf methods.

typedef int BOOL;
typedef long HRESULT;
typedef unsigned int UINT;

struct ID3DXBuffer;

struct D3DXVECTOR2 {
    float x;
    float y;

    D3DXVECTOR2() {}
    D3DXVECTOR2(float fx, float fy) : x(fx), y(fy) {}

    D3DXVECTOR2 operator/(float f) const;
};

D3DXVECTOR2 D3DXVECTOR2::operator/(float f) const
{
    float fInv = 1.0f / f;
    return D3DXVECTOR2(x * fInv, y * fInv);
}

namespace D3DXShader {

struct _D3DXCP_DATA;

struct CProgramInst {
    char pad[0x14];
    UINT m_uDst;
};

class CProgram {
    // vptr is at offset 0x00 because GenerateCode is virtual
    char m_pad0[0x10];
    CProgramInst** m_ppInsts; // offset 0x14
    char m_pad1[0xb8];
    UINT m_uFieldD0; // offset 0xd0
    UINT m_uFieldD4; // offset 0xd4
    UINT m_uFieldD8; // offset 0xd8

    void CompactPool_ReadCount(_D3DXCP_DATA* pData, UINT uInst, UINT uCount);
    HRESULT CompactPool_Read(_D3DXCP_DATA* pData, UINT uInst, BOOL bFlag);
    void CompactPool_WriteCount(_D3DXCP_DATA* pData, UINT uInst, UINT uCount);
    HRESULT CompactPool_Write(_D3DXCP_DATA* pData, UINT uInst);
    void PropagatePredicates_Depth(UINT uInst, UINT* puMaxDepth);

protected:
    HRESULT Optimize();
    HRESULT Vectorize();

public:
    virtual HRESULT GenerateCode(ID3DXBuffer** ppBuffer, CProgram* pParent);
};

void CProgram::CompactPool_WriteCount(_D3DXCP_DATA* pData, UINT uInst, UINT uCount)
{
    UINT uDst = m_ppInsts[uInst]->m_uDst;
    if (uDst != (UINT)-1)
        CompactPool_ReadCount(pData, uDst, uCount);
}

HRESULT CProgram::CompactPool_Write(_D3DXCP_DATA* pData, UINT uInst)
{
    UINT uDst = m_ppInsts[uInst]->m_uDst;
    if (uDst != (UINT)-1) {
        HRESULT hr = CompactPool_Read(pData, uDst, 0);
        if (hr < 0)
            return hr;
    }
    return 0;
}

void CProgram::PropagatePredicates_Depth(UINT uInst, UINT* puMaxDepth)
{
    UINT uDepth = 0;
    for (UINT uCur = m_ppInsts[uInst]->m_uDst; uCur != (UINT)-1; uCur = m_ppInsts[uCur]->m_uDst)
        uDepth++;
    if (*puMaxDepth < uDepth)
        *puMaxDepth = uDepth;
}

HRESULT CProgram::GenerateCode(ID3DXBuffer** ppBuffer, CProgram* pParent)
{
    m_uFieldD0 = 0;
    m_uFieldD4 = 0;
    m_uFieldD8 = 0;

    if (ppBuffer)
        *ppBuffer = 0;

    HRESULT hr = Optimize();
    if (hr < 0)
        return hr;

    hr = Vectorize();
    if (hr < 0)
        return hr;

    return 0;
}

} // namespace D3DXShader
