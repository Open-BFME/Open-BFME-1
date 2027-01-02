// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CPool::Initialize methods.

namespace D3DXShader
{
    class CPool
    {
    public:
        const char* m_szName;     // +0x00
        unsigned long m_dwType;   // +0x04
        unsigned int m_u08;       // +0x08
        unsigned int m_u0c;       // +0x0c
        unsigned int m_u10;       // +0x10
        unsigned int m_u14;       // +0x14
        unsigned int m_u18;       // +0x18
        unsigned int m_u1c;       // +0x1c
        unsigned int m_u20;       // +0x20
        unsigned int m_u24;       // +0x24
        unsigned int m_u28;       // +0x28
        unsigned int m_u2c;       // +0x2c
        unsigned int m_u30;       // +0x30

        long Initialize(const char* szName, unsigned long dwType, unsigned int u08, unsigned int u0c);
        long Initialize(CPool* pOther);
    };

    long CPool::Initialize(const char* szName, unsigned long dwType, unsigned int u08, unsigned int u0c)
    {
        if (u0c > 4)
        {
            u0c = 4;
        }
        m_u18 = (unsigned int)-1;
        m_u24 = (unsigned int)-1;
        m_u28 = (unsigned int)-1;
        m_szName = szName;
        m_dwType = dwType;
        m_u08 = u08;
        m_u0c = u0c;
        m_u10 = 0;
        m_u14 = 0;
        m_u1c = 0;
        m_u20 = 0;
        m_u2c = 0;
        m_u30 = 0;
        return 0;
    }

    long CPool::Initialize(CPool* pOther)
    {
        if (!pOther)
        {
            return (long)0x80004005L;
        }
        m_szName = pOther->m_szName;
        m_dwType = pOther->m_dwType;
        m_u08 = pOther->m_u08;
        m_u0c = pOther->m_u0c;
        m_u10 = pOther->m_u10;
        m_u14 = pOther->m_u14;
        m_u18 = pOther->m_u18;
        m_u1c = pOther->m_u1c;
        m_u20 = pOther->m_u20;
        m_u24 = pOther->m_u24;
        m_u28 = pOther->m_u28;
        m_u2c = pOther->m_u2c;
        m_u30 = pOther->m_u30;
        return 0;
    }
} // namespace D3DXShader
