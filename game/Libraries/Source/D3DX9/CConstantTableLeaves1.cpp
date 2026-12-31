// cl: /O1 /MD
#include <string.h>
#pragma intrinsic(memset)

struct _GUID;
struct IDirect3DDevice9;

struct _D3DXSHADER_CONSTANTTABLE
{
    unsigned long Size;
};

namespace D3DXShader
{
    struct _D3DXCT_TYPE
    {
        unsigned int Class;
        unsigned int Type;
        unsigned int Rows;
        unsigned int Columns;
        unsigned int Elements;
    };

    struct _D3DXCT_NODE
    {
        unsigned char pad[0x24];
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
        ~CConstantTable();

        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        long GetConstantTable(_D3DXSHADER_CONSTANTTABLE **ppTable);
        long SetTyped(IDirect3DDevice9 *pDevice, const char *pName, _D3DXCT_TYPE *pType, const void *pData);

        virtual long __stdcall SetBool(IDirect3DDevice9 *pDevice, const char *pName, int b);
        virtual long __stdcall SetBoolArray(IDirect3DDevice9 *pDevice, const char *pName, const int *pB, unsigned int Count);
        virtual long __stdcall SetInt(IDirect3DDevice9 *pDevice, const char *pName, int n);
        virtual long __stdcall SetIntArray(IDirect3DDevice9 *pDevice, const char *pName, const int *pN, unsigned int Count);
        virtual long __stdcall SetFloat(IDirect3DDevice9 *pDevice, const char *pName, float f);
        virtual long __stdcall SetFloatArray(IDirect3DDevice9 *pDevice, const char *pName, const float *pF, unsigned int Count);
    };

    CConstantTable::CConstantTable()
    {
        m_pData = 0;
        m_cbData = 0;
        m_uRefCount = 1;
        memset(m_HashTable, 0, sizeof(m_HashTable));
    }

    CConstantTable::~CConstantTable()
    {
        delete m_pData;
        for (int i = 0; i < 11; ++i)
        {
            while (m_HashTable[i])
            {
                _D3DXCT_NODE *pNode = m_HashTable[i];
                m_HashTable[i] = pNode->pNext;
                delete pNode;
            }
        }
    }

    unsigned long __stdcall CConstantTable::AddRef()
    {
        return ++m_uRefCount;
    }

    long CConstantTable::GetConstantTable(_D3DXSHADER_CONSTANTTABLE **ppTable)
    {
        if (m_cbData < 0x1c || m_pData->Size < 0x1c)
            return 0x88760b59L;

        *ppTable = m_pData;
        return 0;
    }

    long __stdcall CConstantTable::SetBool(IDirect3DDevice9 *pDevice, const char *pName, int b)
    {
        _D3DXCT_TYPE type;
        type.Class = 0;
        type.Type = 1;
        type.Rows = 1;
        type.Columns = 1;
        type.Elements = 1;
        return SetTyped(pDevice, pName, &type, &b);
    }

    long __stdcall CConstantTable::SetBoolArray(IDirect3DDevice9 *pDevice, const char *pName, const int *pB, unsigned int Count)
    {
        _D3DXCT_TYPE type;
        type.Class = 0;
        type.Type = 1;
        type.Rows = 1;
        type.Columns = 1;
        type.Elements = Count;
        return SetTyped(pDevice, pName, &type, pB);
    }

    long __stdcall CConstantTable::SetInt(IDirect3DDevice9 *pDevice, const char *pName, int n)
    {
        _D3DXCT_TYPE type;
        type.Class = 0;
        type.Type = 2;
        type.Rows = 1;
        type.Columns = 1;
        type.Elements = 1;
        return SetTyped(pDevice, pName, &type, &n);
    }

    long __stdcall CConstantTable::SetIntArray(IDirect3DDevice9 *pDevice, const char *pName, const int *pN, unsigned int Count)
    {
        _D3DXCT_TYPE type;
        type.Class = 0;
        type.Type = 2;
        type.Rows = 1;
        type.Columns = 1;
        type.Elements = Count;
        return SetTyped(pDevice, pName, &type, pN);
    }

    long __stdcall CConstantTable::SetFloat(IDirect3DDevice9 *pDevice, const char *pName, float f)
    {
        _D3DXCT_TYPE type;
        type.Class = 0;
        type.Type = 3;
        type.Rows = 1;
        type.Columns = 1;
        type.Elements = 1;
        return SetTyped(pDevice, pName, &type, &f);
    }

    long __stdcall CConstantTable::SetFloatArray(IDirect3DDevice9 *pDevice, const char *pName, const float *pF, unsigned int Count)
    {
        _D3DXCT_TYPE type;
        type.Class = 0;
        type.Type = 3;
        type.Rows = 1;
        type.Columns = 1;
        type.Elements = Count;
        return SetTyped(pDevice, pName, &type, pF);
    }
}
