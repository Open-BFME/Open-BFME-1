// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CProgram::CompactPool_End.

#include <string.h>

#pragma intrinsic(memset)

namespace D3DXShader
{
    struct _D3DXCP_DATA
    {
        unsigned char m_pad00[0x08];
        void* m_p08;
        void* m_p0c;
        void* m_p10;
        void* m_p14;
        void* m_p18;
        void* m_p1c;
        void* m_p20;
        unsigned char m_pad24[0x0c];
        void* m_p30;
        void* m_p34;
        void* m_p38;
        void* m_p3c;
        void* m_p40;
        void* m_p44;
        unsigned char m_pad48[0x04];
        void* m_p4c;
        void* m_p50;
        void* m_p54;
        void* m_p58;
        unsigned char m_pad5c[0x08];
    };

    class CProgram
    {
    public:
        virtual ~CProgram();

    protected:
        long CompactPool_End(_D3DXCP_DATA* pData);
    };

    long CProgram::CompactPool_End(_D3DXCP_DATA* pData)
    {
        delete pData->m_p08;
        delete pData->m_p0c;
        delete pData->m_p10;
        delete pData->m_p14;
        delete pData->m_p18;
        delete pData->m_p1c;
        delete pData->m_p20;
        delete pData->m_p30;
        delete pData->m_p34;
        delete pData->m_p38;
        delete pData->m_p3c;
        delete pData->m_p40;
        delete pData->m_p44;
        delete pData->m_p4c;
        delete pData->m_p50;
        delete pData->m_p54;
        delete pData->m_p58;
        memset(pData, 0, sizeof(_D3DXCP_DATA));
        return 0;
    }
}
