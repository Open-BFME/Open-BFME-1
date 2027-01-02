// cl: /O1 /MD /GX-

namespace D3DXShader
{
    class CBaseProgram
    {
    public:
        CBaseProgram();
        virtual ~CBaseProgram();

    protected:
        unsigned char m_pad04[0x70];
    };

    class CProgram : public CBaseProgram
    {
    public:
        CProgram();
        virtual ~CProgram();

    protected:
        unsigned int m_u74;         // +0x74
        unsigned int m_u78;         // +0x78
        unsigned int m_u7c;         // +0x7c
        unsigned int m_u80;         // +0x80
        unsigned int m_u84;         // +0x84
        unsigned int m_u88;         // +0x88
        unsigned int m_u8c;         // +0x8c
        unsigned int m_u90;         // +0x90
        unsigned int m_u94;         // +0x94
        unsigned int m_u98;         // +0x98
        unsigned int m_u9c;         // +0x9c
        unsigned int m_ua0;         // +0xa0
        unsigned int m_ua4;         // +0xa4
        unsigned int m_ua8;         // +0xa8
        unsigned int m_uac;         // +0xac
        unsigned int m_ub0;         // +0xb0
        unsigned int m_ub4;         // +0xb4
        unsigned int m_ub8;         // +0xb8
        unsigned int m_ubc;         // +0xbc
        unsigned int m_uc0;         // +0xc0
        unsigned int m_uc4;         // +0xc4
        unsigned int m_uc8;         // +0xc8
        unsigned int m_ucc;         // +0xcc
        unsigned int m_ud0;         // +0xd0
        unsigned int m_ud4;         // +0xd4
    };

    CProgram::CProgram()
        : CBaseProgram()
    {
        m_ub8 = 0;
        m_ubc = 0;
        m_uc0 = 0;
        m_uc4 = 0;
        m_uc8 = 0;
        m_ud0 = 0;
        m_ud4 = 0;
        m_u74 = 0xffffffff;
        m_u78 = 0xffffffff;
        m_u7c = 0xffffffff;
        m_u80 = 0xffffffff;
        m_u84 = 0xffffffff;
        m_u88 = 0xffffffff;
        m_u8c = 0xffffffff;
        m_u90 = 0xffffffff;
        m_u94 = 0xffffffff;
        m_u98 = 0xffffffff;
        m_u9c = 0xffffffff;
        m_ua0 = 0xffffffff;
        m_ua8 = 0xffffffff;
        m_uac = 0xffffffff;
        m_ub0 = 0xffffffff;
    }
}
