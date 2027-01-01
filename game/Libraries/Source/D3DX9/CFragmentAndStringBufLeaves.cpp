// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CStringBuffer, CFragmentInfo,
// and CFragmentRegisterAllocator leaf methods.

#include <string.h>

#pragma intrinsic(memset)

extern "C" __declspec(dllimport) int __stdcall lstrcmpiA(const char* lpString1, const char* lpString2);

namespace D3DXShader
{
    unsigned int __stdcall RegisterHash(const char* szName);

    class CRegisterEntryNode
    {
    public:
        const char* m_szName;           // +0x00
        unsigned char m_pad04[0x1c];    // +0x04
        CRegisterEntryNode* m_pNext;    // +0x20
    };

    class CFragmentRegisterAllocator
    {
    public:
        CRegisterEntryNode* m_apBuckets[7]; // +0x00

        CFragmentRegisterAllocator()
        {
            memset(m_apBuckets, 0, sizeof(m_apBuckets));
        }
        ~CFragmentRegisterAllocator();
        CRegisterEntryNode* GetElement(const char* szName);
    };

    CRegisterEntryNode* CFragmentRegisterAllocator::GetElement(const char* szName)
    {
        unsigned int uHash = RegisterHash(szName);
        for (CRegisterEntryNode* pNode = m_apBuckets[uHash]; pNode != 0; pNode = pNode->m_pNext)
        {
            if (lstrcmpiA(pNode->m_szName, szName) == 0)
                return pNode;
        }
        return 0;
    }

    class CFragmentInfo
    {
    public:
        CFragmentRegisterAllocator m_alloc0; // +0x00
        CFragmentRegisterAllocator m_alloc1; // +0x1c
        CFragmentRegisterAllocator m_alloc2; // +0x38
        CFragmentRegisterAllocator m_alloc3; // +0x54
        unsigned int m_u70;
        unsigned int m_u74;
        unsigned int m_u78;
        unsigned int m_u7c;
        unsigned int m_u80;
        unsigned int m_u84;
        unsigned int m_u88;
        unsigned int m_u8c;
        int m_i90;

        CFragmentInfo(int iVal);
        ~CFragmentInfo();
    };

    CFragmentInfo::CFragmentInfo(int iVal)
        : m_u70(0), m_u74(0), m_u78(0), m_u7c(0)
    {
        m_u8c = 0;
        m_u80 = 0;
        m_u84 = 0;
        m_u88 = 0;
        m_i90 = iVal;
    }

    CFragmentInfo::~CFragmentInfo()
    {
    }
}
