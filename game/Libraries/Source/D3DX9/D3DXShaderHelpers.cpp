// cl: /O1 /MD
// Leaf free functions in namespace D3DXShader from D3DX9 (Summer 2003).

typedef unsigned int UINT;
typedef unsigned long DWORD;

namespace D3DXShader {

class CInstruction {
public:
    DWORD m_dwOpcode;
    UINT m_uArgs;
    DWORD* m_pArgs;
    DWORD m_pad0C;
    DWORD* m_pExtra;
};

void __stdcall ExchangeRow(CInstruction* pInst, UINT uCol)
{
    UINT uCols = pInst->m_dwOpcode & 0xFFFFF;
    UINT uRows = pInst->m_uArgs / uCols;
    for (UINT r = 0; r < uRows; r++) {
        UINT idx = r * uCols + uCol;
        DWORD dwTmp = pInst->m_pArgs[idx];
        pInst->m_pArgs[idx] = pInst->m_pArgs[idx + 1];
        pInst->m_pArgs[idx + 1] = dwTmp;
    }
    DWORD dwTmp = pInst->m_pExtra[uCol];
    pInst->m_pExtra[uCol] = pInst->m_pExtra[uCol + 1];
    pInst->m_pExtra[uCol + 1] = dwTmp;
}

} // namespace D3DXShader
