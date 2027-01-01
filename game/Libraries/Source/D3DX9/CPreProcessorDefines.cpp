// cl: /O1 /MD
#include <string.h>
#pragma intrinsic(strcmp)

namespace D3DXShader
{
    struct D3DXTOKEN
    {
        unsigned int m_uType;
        unsigned int m_pad[7];
    };

    class CNode
    {
    public:
        unsigned int m_pad00[3];    // 0x00..0x0B
        CNode *m_pNext;             // 0x0C
        unsigned int m_uType;       // 0x10
        unsigned int m_pad14;       // 0x14
        const char *m_pszName;      // 0x18
    };

    class CPPDefine
    {
    public:
        const char *m_pszName;      // 0x00
        CNode *m_pArgs;             // 0x04
        CNode *m_pTokens;           // 0x08
        CPPDefine *m_pNext;         // 0x0C
        int m_bEvaluating;          // 0x10
    };

    class CPreProcessor
    {
    public:
        unsigned int m_pad00[0x1B]; // 0x00..0x6B
        CPPDefine *m_ppDefines[0x7F]; // 0x6C..0x267

    protected:
        unsigned int Hash(const char *psz);
        int IsDefineRecursive(const char *pszName);
        int FindDefine(const char *pszName, CNode **ppArgs, CNode **ppTokens);
    };

    int CPreProcessor::IsDefineRecursive(const char *pszName)
    {
        CPPDefine *pDef = m_ppDefines[Hash(pszName)];
        while (pDef)
        {
            int nCmp = strcmp(pszName, pDef->m_pszName);
            if (nCmp < 0)
                return 0;
            if (nCmp == 0)
                break;
            pDef = pDef->m_pNext;
        }
        if (!pDef)
            return 0;
        if (pDef->m_bEvaluating)
            return 1;
        pDef->m_bEvaluating = 1;
        CNode *pNode = pDef->m_pTokens;
        while (pNode)
        {
            if (pNode->m_uType == 9 && IsDefineRecursive(pNode->m_pszName))
                break;
            pNode = pNode->m_pNext;
        }
        pDef->m_bEvaluating = 0;
        return pNode != 0;
    }

    int CPreProcessor::FindDefine(const char *pszName, CNode **ppArgs, CNode **ppTokens)
    {
        if (IsDefineRecursive(pszName))
            return 0;

        CPPDefine *pDef = m_ppDefines[Hash(pszName)];
        while (pDef)
        {
            int nCmp = strcmp(pszName, pDef->m_pszName);
            if (nCmp < 0)
                break;
            if (!nCmp)
            {
                if (ppArgs)
                    *ppArgs = pDef->m_pArgs;
                if (ppTokens)
                    *ppTokens = pDef->m_pTokens;
                return 1;
            }
            pDef = pDef->m_pNext;
        }
        return 0;
    }
}
