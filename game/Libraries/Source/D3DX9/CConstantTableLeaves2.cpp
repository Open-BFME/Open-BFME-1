// cl: /O1 /MD
struct _GUID;
struct IDirect3DDevice9;
struct D3DXVECTOR4;
struct D3DXMATRIX;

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

    class CConstantTable
    {
    public:
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        long SetTyped(IDirect3DDevice9 *pDevice, const char *pName, _D3DXCT_TYPE *pType, const void *pData);
        long SetTypedFromPtrs(IDirect3DDevice9 *pDevice, const char *pName, _D3DXCT_TYPE *pType, const void **ppData);

        virtual long __stdcall SetValue(IDirect3DDevice9 *pDevice, const char *pName, const void *pData, unsigned int Bytes);
        virtual long __stdcall SetVector(IDirect3DDevice9 *pDevice, const char *pName, const D3DXVECTOR4 *pVector);
        virtual long __stdcall SetVectorArray(IDirect3DDevice9 *pDevice, const char *pName, const D3DXVECTOR4 *pVector, unsigned int Count);
        virtual long __stdcall SetMatrix(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX *pMatrix);
        virtual long __stdcall SetMatrixArray(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX *pMatrix, unsigned int Count);
        virtual long __stdcall SetMatrixPointerArray(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX **ppMatrix, unsigned int Count);
        virtual long __stdcall SetMatrixTranspose(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX *pMatrix);
        virtual long __stdcall SetMatrixTransposeArray(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX *pMatrix, unsigned int Count);
        virtual long __stdcall SetMatrixTransposePointerArray(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX **ppMatrix, unsigned int Count);
    };

    long __stdcall CConstantTable::SetValue(IDirect3DDevice9 *pDevice, const char *pName, const void *pData, unsigned int Bytes)
    {
        _D3DXCT_TYPE type;
        type.Class = 5;
        type.Type = 0;
        type.Rows = 1;
        type.Columns = Bytes >> 2;
        type.Elements = 1;
        return SetTyped(pDevice, pName, &type, pData);
    }

    long __stdcall CConstantTable::SetVector(IDirect3DDevice9 *pDevice, const char *pName, const D3DXVECTOR4 *pVector)
    {
        _D3DXCT_TYPE type;
        type.Class = 1;
        type.Type = 3;
        type.Rows = 1;
        type.Columns = 4;
        type.Elements = 1;
        return SetTyped(pDevice, pName, &type, pVector);
    }

    long __stdcall CConstantTable::SetVectorArray(IDirect3DDevice9 *pDevice, const char *pName, const D3DXVECTOR4 *pVector, unsigned int Count)
    {
        _D3DXCT_TYPE type;
        type.Class = 1;
        type.Type = 3;
        type.Rows = 1;
        type.Columns = 4;
        type.Elements = Count;
        return SetTyped(pDevice, pName, &type, pVector);
    }

    long __stdcall CConstantTable::SetMatrix(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX *pMatrix)
    {
        _D3DXCT_TYPE type;
        type.Class = 2;
        type.Type = 3;
        type.Rows = 4;
        type.Columns = 4;
        type.Elements = 1;
        return SetTyped(pDevice, pName, &type, pMatrix);
    }

    long __stdcall CConstantTable::SetMatrixArray(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX *pMatrix, unsigned int Count)
    {
        _D3DXCT_TYPE type;
        type.Class = 2;
        type.Type = 3;
        type.Rows = 4;
        type.Columns = 4;
        type.Elements = Count;
        return SetTyped(pDevice, pName, &type, pMatrix);
    }

    long __stdcall CConstantTable::SetMatrixPointerArray(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX **ppMatrix, unsigned int Count)
    {
        _D3DXCT_TYPE type;
        type.Class = 2;
        type.Type = 3;
        type.Rows = 4;
        type.Columns = 4;
        type.Elements = Count;
        return SetTypedFromPtrs(pDevice, pName, &type, reinterpret_cast<const void **>(ppMatrix));
    }

    long __stdcall CConstantTable::SetMatrixTranspose(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX *pMatrix)
    {
        _D3DXCT_TYPE type;
        type.Class = 3;
        type.Type = 3;
        type.Rows = 4;
        type.Columns = 4;
        type.Elements = 1;
        return SetTyped(pDevice, pName, &type, pMatrix);
    }

    long __stdcall CConstantTable::SetMatrixTransposeArray(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX *pMatrix, unsigned int Count)
    {
        _D3DXCT_TYPE type;
        type.Class = 3;
        type.Type = 3;
        type.Rows = 4;
        type.Columns = 4;
        type.Elements = Count;
        return SetTyped(pDevice, pName, &type, pMatrix);
    }

    long __stdcall CConstantTable::SetMatrixTransposePointerArray(IDirect3DDevice9 *pDevice, const char *pName, const D3DXMATRIX **ppMatrix, unsigned int Count)
    {
        _D3DXCT_TYPE type;
        type.Class = 3;
        type.Type = 3;
        type.Rows = 4;
        type.Columns = 4;
        type.Elements = Count;
        return SetTypedFromPtrs(pDevice, pName, &type, reinterpret_cast<const void **>(ppMatrix));
    }
}
