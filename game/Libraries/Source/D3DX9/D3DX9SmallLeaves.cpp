// cl: /O1 /MD /GX-

struct IDirect3DDevice9Vtbl
{
    void* m_pad00[0x62];
    long (__stdcall *SetVertexShaderConstantB)(struct IDirect3DDevice9* This, unsigned int StartRegister, const int* pConstantData, unsigned int BoolCount);
};

struct IDirect3DDevice9
{
    IDirect3DDevice9Vtbl* lpVtbl;
};

namespace D3DXShader
{
    extern unsigned int g_Swizzle[8 * 4];

    long __stdcall SetVertexShaderConstantB(IDirect3DDevice9* pDevice, unsigned int uStartReg, const int* pData, unsigned int uCount)
    {
        for (unsigned int i = 0; i < uCount; ++pData, ++i)
        {
            int bVal = 0;
            if (*pData)
            {
                bVal = -1;
            }
            long hr = pDevice->lpVtbl->SetVertexShaderConstantB(pDevice, uStartReg + i, &bVal, 1);
            if (hr < 0)
            {
                return hr;
            }
        }
        return 0;
    }

    int __stdcall IsValidSwizzle(unsigned int* pSwiz0, unsigned int* pSwiz1)
    {
        for (unsigned int i = 0; i < 8; ++i)
        {
            int bMatch = 1;
            for (unsigned int j = 0; j < 4; ++j)
            {
                if (pSwiz0[j] != g_Swizzle[i * 4 + j] && pSwiz1[j] != (unsigned int)-1)
                {
                    bMatch = 0;
                }
            }
            if (bMatch)
            {
                return 1;
            }
        }
        return 0;
    }

    int __stdcall IsValidWriteMask(unsigned int* pMask, unsigned long dwVersion)
    {
        if (pMask[0] == 0 && pMask[1] == 1 && pMask[2] == 2 && (pMask[3] == (unsigned int)-1 || pMask[3] == 3))
        {
            return 1;
        }

        if ((dwVersion & 0xffff) == 0x104)
        {
            unsigned int i;
            for (i = 0; i < 4; ++i)
            {
                if (pMask[i] != (unsigned int)-1)
                {
                    break;
                }
            }
            for (unsigned int j = i; j < 4; ++j)
            {
                if (pMask[j] != (unsigned int)-1 && pMask[i] > pMask[j])
                {
                    return 0;
                }
            }
            return 1;
        }

        return 0;
    }

    int __stdcall IsValidDotWriteMask(unsigned int* pMask, unsigned long dwVersion)
    {
        if (pMask[0] == 0 && pMask[1] == 0 && pMask[2] == 0 && (pMask[3] == (unsigned int)-1 || pMask[3] == 0))
        {
            return 1;
        }

        if ((dwVersion & 0xffff) == 0x104)
        {
            unsigned int i;
            for (i = 0; i < 4; ++i)
            {
                if (pMask[i] != (unsigned int)-1)
                {
                    break;
                }
            }
            for (unsigned int j = i; j < 4; ++j)
            {
                if (pMask[j] != (unsigned int)-1 && pMask[i] > pMask[j])
                {
                    return 0;
                }
            }
            return 1;
        }

        return 0;
    }
}
