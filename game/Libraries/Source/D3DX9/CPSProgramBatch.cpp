// cl: /O1 /MD
// Reconstructed leaf methods of CPSProgram (d3dx9.lib, Summer 2003 SDK).

namespace D3DXShader
{
    class CNode;

    class CProgram
    {
    public:
        virtual void VSlot0();

    protected:
        long Error(CNode* pNode, unsigned int uCode, const char* szFormat, ...);

        unsigned char m_pad04[0x24];   // 0x04..0x27
        unsigned int m_dw28;           // 0x28
        unsigned int m_dw2C;           // 0x2C
        unsigned char m_pad30[0x08];   // 0x30..0x37
        unsigned int m_dw38;           // 0x38
        unsigned char m_pad3C[0x08];   // 0x3C..0x43
        unsigned int m_dw44;           // 0x44
        unsigned int m_dw48;           // 0x48
        unsigned int m_dw4C;           // 0x4C
        unsigned char m_pad50[0x10];   // 0x50..0x5F
        unsigned int m_dw60;           // 0x60
        unsigned int m_dw64;           // 0x64
        unsigned char m_pad68[0x04];   // 0x68..0x6B
        unsigned int m_dw6C;           // 0x6C
        unsigned int m_dw70;           // 0x70
        unsigned char m_pad74[0x4C];   // 0x74..0xBF
        unsigned int m_dwVersion;      // 0xC0
        unsigned char m_padC4[0x18];   // 0xC4..0xDB
    };

    class CShaderProgram : public CProgram
    {
    protected:
        unsigned char m_padDC[0x0C];   // 0xDC..0xE7
        unsigned int m_dwOrigVersion;  // 0xE8
        unsigned char m_padEC[0x9C];   // 0xEC..0x187
        unsigned int m_dw188;          // 0x188
    };

    class CPSProgram : public CShaderProgram
    {
    protected:
        virtual long InitCaps();
    };

    long CPSProgram::InitCaps()
    {
        unsigned int dwVersion = m_dwVersion;
        m_dwOrigVersion = dwVersion;

        switch (dwVersion)
        {
        case 0xFFFF0200:
            m_dw6C |= 0x02000002;
            m_dw70 |= 5;
            m_dw2C = 0x0C;
            break;
        case 0xFFFF0202:
            m_dw6C |= 0xA4000000;
            m_dw70 |= 0x10;
            m_dw2C = 0x1C;
            m_dwVersion = 0xFFFF0201;
            break;
        case 0xFFFF02FF:
            m_dw6C |= 0x20000000;
            m_dw70 |= 0x10;
            m_dw2C = 0x20;
            m_dw60 = 0x800;
            break;
        default:
            Error(0, 0, "internal error: no profile exists for this pixel shader version");
            return 0x80004005;
        }

        m_dw6C |= 0x001000A1;
        m_dw188 = m_dw2C;
        m_dw28 = 2;
        m_dw44 = 0x0A;
        m_dw38 = 0x2000;
        m_dw48 = 4;
        m_dw4C = 0x10;
        m_dw64 = 1;
        return 0;
    }
}
