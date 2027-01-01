// cl: /O1 /MD /GX-
#include <string.h>
#pragma intrinsic(memset, memcmp)

struct _GUID;
struct IDirect3DDevice9;

struct _D3DXCONSTANTTABLE_DESC
{
    const char *Creator;
    unsigned long Version;
    unsigned int Constants;
};

struct _D3DXSHADER_CONSTANTTABLE
{
    unsigned long Size;
    unsigned long Creator;
    unsigned long Version;
    unsigned long Constants;
};

struct _D3DXSHADER_CONSTANTINFO
{
    unsigned long Name;
    unsigned short RegisterSet;
    unsigned short RegisterIndex;
    unsigned short RegisterCount;
    unsigned short Reserved;
    unsigned long TypeInfo;
    unsigned long DefaultValue;
};

struct _D3DXSHADER_TYPEINFO
{
    unsigned short Class;
    unsigned short Type;
    unsigned short Rows;
    unsigned short Columns;
    unsigned short Elements;
    unsigned short StructMembers;
    unsigned long StructMemberInfo;
};

struct _D3DXSHADER_STRUCTMEMBERINFO
{
    unsigned long Name;
    unsigned long TypeInfo;
};

namespace D3DXShader
{
    struct _D3DXCT_NODE
    {
        _D3DXSHADER_CONSTANTINFO ConstantInfo;
        _D3DXSHADER_TYPEINFO TypeInfo;
        _D3DXCT_NODE *pNext;
    };

    class CConstantTable
    {
    public:
        unsigned long m_uRefCount;
        unsigned long m_cbData;
        _D3DXSHADER_CONSTANTTABLE *m_pData;
        _D3DXCT_NODE *m_HashTable[11];

        CConstantTable();
        virtual ~CConstantTable();

        long __stdcall GetDesc(_D3DXCONSTANTTABLE_DESC *pDesc);
        virtual const char *__stdcall GetConstantElement(const char *hConstant, unsigned int Index);
        long GetConstantInfo(const char *hConstant, _D3DXSHADER_CONSTANTINFO **ppConstantInfo, _D3DXSHADER_TYPEINFO **ppTypeInfo, unsigned int *pIndex);
        unsigned int GetTypeSize(_D3DXSHADER_CONSTANTINFO *pConstantInfo, _D3DXSHADER_TYPEINFO *pTypeInfo);
        const char *DynamicHandle(_D3DXSHADER_CONSTANTINFO *pConstantInfo, _D3DXSHADER_TYPEINFO *pTypeInfo);
    };

    const char *__stdcall CConstantTable::GetConstantElement(const char *hConstant, unsigned int Index)
    {
        _D3DXSHADER_CONSTANTINFO *pConstantInfo;
        _D3DXSHADER_TYPEINFO *pTypeInfo;

        if (GetConstantInfo(hConstant, &pConstantInfo, &pTypeInfo, 0) < 0)
            return 0;

        if (Index >= pTypeInfo->Elements)
            return 0;

        unsigned int uSize = GetTypeSize(pConstantInfo, pTypeInfo);
        _D3DXSHADER_CONSTANTINFO ConstantInfo = *pConstantInfo;
        ConstantInfo.RegisterIndex += (unsigned short)(Index * uSize);
        ConstantInfo.RegisterCount = (unsigned short)uSize;
        ConstantInfo.DefaultValue = 0;

        _D3DXSHADER_TYPEINFO TypeInfo = *pTypeInfo;
        TypeInfo.Elements = 1;

        return DynamicHandle(&ConstantInfo, &TypeInfo);
    }

    const char *CConstantTable::DynamicHandle(_D3DXSHADER_CONSTANTINFO *pConstantInfo, _D3DXSHADER_TYPEINFO *pTypeInfo)
    {
        int nHash = ((((pConstantInfo->RegisterSet << 12) + pConstantInfo->RegisterIndex) << 12) + pConstantInfo->RegisterCount) % 11;
        _D3DXCT_NODE **ppNode = &m_HashTable[nHash];
        while (*ppNode)
        {
            if (memcmp(&(*ppNode)->ConstantInfo, pConstantInfo, sizeof(*pConstantInfo)) == 0 &&
                memcmp(&(*ppNode)->TypeInfo, pTypeInfo, sizeof(*pTypeInfo)) == 0)
            {
                return (const char *)(-(int)(*ppNode));
            }
            ppNode = &(*ppNode)->pNext;
        }

        *ppNode = new _D3DXCT_NODE;
        if (!*ppNode)
            return 0;

        (*ppNode)->ConstantInfo = *pConstantInfo;
        (*ppNode)->TypeInfo = *pTypeInfo;
        (*ppNode)->pNext = 0;
        return (const char *)(-(int)(*ppNode));
    }

    unsigned int CConstantTable::GetTypeSize(_D3DXSHADER_CONSTANTINFO *pConstantInfo, _D3DXSHADER_TYPEINFO *pTypeInfo)
    {
        if (pTypeInfo->StructMembers)
        {
            unsigned char *pData = (unsigned char *)m_pData;
            _D3DXSHADER_STRUCTMEMBERINFO *pMembers = (_D3DXSHADER_STRUCTMEMBERINFO *)(pData + pTypeInfo->StructMemberInfo);
            unsigned int uSize = 0;
            unsigned int cMembers = pTypeInfo->StructMembers;
            for (unsigned int i = 0; i < cMembers; ++i)
            {
                if (pMembers[i].TypeInfo)
                {
                    _D3DXSHADER_TYPEINFO *pMemberType = (_D3DXSHADER_TYPEINFO *)(pData + pMembers[i].TypeInfo);
                    uSize += GetTypeSize(pConstantInfo, pMemberType) * pMemberType->Elements;
                }
            }
            return uSize;
        }

        int a, b;
        if (pConstantInfo->RegisterSet == 0)
        {
            a = pTypeInfo->Columns;
            b = pTypeInfo->Rows;
            return a * b;
        }
        if (pTypeInfo->Class != 3)
        {
            a = pTypeInfo->Columns;
            b = pTypeInfo->Rows;
        }
        else
        {
            a = pTypeInfo->Rows;
            b = pTypeInfo->Columns;
        }
        return ((a + 3) >> 2) * b;
    }
}
