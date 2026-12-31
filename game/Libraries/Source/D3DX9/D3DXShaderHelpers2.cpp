// cl: /O1 /MD
// Reconstructed D3DX9 (Summer 2003) D3DXShader namespace helper functions.

typedef int BOOL;
typedef unsigned int UINT;

extern "C" int __cdecl toupper(int c);

namespace D3DXShader {

struct ReadIndexEntry {
    UINT uIndex;
    UINT uPad1;
    UINT uPad2;
};

struct ReadIndexInner {
    char pad[0x58];
    ReadIndexEntry* pEntries;
};

struct ReadIndexOuter {
    char pad[0xb4];
    ReadIndexInner* pInner;
};

struct PoolItem {
    char pad[0x08];
    UINT uVal;
};

struct PoolCtx {
    char pad[0x10];
    PoolItem** ppItems;
};

struct DepItem {
    char pad[0x30];
    int nVal;
};

struct DepCtx {
    char pad[0x18];
    DepItem** ppItems;
};

BOOL __stdcall IsIf(UINT uToken)
{
    if (uToken == 0xf3500000 ||
        uToken == 0xf3600000 ||
        uToken == 0xf3700000 ||
        uToken == 0xf3800000 ||
        uToken == 0x10f00000)
        return 1;
    return 0;
}

BOOL __stdcall IsBreak(UINT uToken)
{
    if (uToken == 0xf4700000 ||
        uToken == 0xf4600000 ||
        uToken == 0xf4400000 ||
        uToken == 0xf4500000 ||
        uToken == 0xf4300000)
        return 1;
    return 0;
}

BOOL __stdcall IsTextureInst(UINT uToken)
{
    if (uToken == 0x60400000 ||
        uToken == 0x60800000 ||
        uToken == 0x60000000 ||
        uToken == 0xf2e00000 ||
        uToken == 0x60600000 ||
        uToken == 0x60c00000)
        return 1;
    return 0;
}

int __stdcall ArgCompare(UINT* pA, UINT cA, UINT* pB, UINT cB)
{
    for (UINT i = 0; i < cA; i++) {
        for (UINT j = 0; j < cB; j++) {
            if (pA[i] == pB[j])
                return 1;
        }
    }
    return 0;
}

int __stdcall CompareReadIndex(UINT a, UINT b, const void* pContext)
{
    const ReadIndexOuter* pOuter = static_cast<const ReadIndexOuter*>(pContext);
    const ReadIndexEntry* pA = &pOuter->pInner->pEntries[a];
    const ReadIndexEntry* pB = &pOuter->pInner->pEntries[b];
    if (pA->uIndex > pB->uIndex)
        return -1;
    if (pA->uIndex < pB->uIndex)
        return 1;
    return 0;
}

int __stdcall ComparePool(UINT a, UINT b, const void* pContext)
{
    const PoolCtx* pCtx = static_cast<const PoolCtx*>(pContext);
    UINT va = pCtx->ppItems[a]->uVal;
    UINT vb = pCtx->ppItems[b]->uVal;
    if (va < vb)
        return 1;
    if (va > vb)
        return -1;
    if (a > b)
        return 1;
    if (a < b)
        return -1;
    return 0;
}

int __stdcall CompareDependency(UINT a, UINT b, const void* pContext)
{
    const DepCtx* pCtx = static_cast<const DepCtx*>(pContext);
    int va = pCtx->ppItems[a]->nVal;
    int vb = pCtx->ppItems[b]->nVal;
    if (va < vb)
        return -1;
    if (va > vb)
        return 1;
    if (b > a)
        return -1;
    if (b < a)
        return 1;
    return 0;
}

UINT __stdcall RegisterHash(const char* szName)
{
    UINT uHash = 0;
    if (szName && *szName) {
        while (*szName) {
            uHash = uHash * 19 + toupper(*szName);
            szName++;
        }
        return uHash % 7;
    }
    return 0;
}

} // namespace D3DXShader
