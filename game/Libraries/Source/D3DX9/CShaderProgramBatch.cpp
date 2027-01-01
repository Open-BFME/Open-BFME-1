// cl: /O1 /MD
// Reconstructed leaf methods of CShaderProgram (d3dx9.lib, Summer 2003 SDK).

#include <string.h>
#pragma intrinsic(memset)

extern "C" int __cdecl tolower(int);

namespace D3DXShader
{
    class CNode;
    struct CInstValidator;

    struct CArgDesc
    {
        unsigned int m_dw00;
        unsigned int m_dw04;
        unsigned int m_dw08;
        unsigned int m_dw0C;
        unsigned int m_dw10;
        unsigned char m_pad14[0x0C];
        double m_d20;
        unsigned char m_pad28[0x08];
        unsigned int m_dw30;
        unsigned int m_dw34;
        unsigned int m_dw38;
        unsigned int m_dw3C;
        unsigned int m_dw40;
        unsigned int m_dw44;
        unsigned char m_pad48[0x14];
        CNode* m_p5C;
    };

    struct CTypeDesc
    {
        unsigned char m_pad00[5];
        unsigned char m_bFlags;
    };

    class CInstruction
    {
    public:
        unsigned int m_dwOpcode;
        unsigned int m_dw04;
        unsigned int* m_pSrc;
        unsigned int m_cDst;
        unsigned int* m_pDst;
        unsigned char m_pad14[0x28];
        CArgDesc* m_p3C;
    };

    class CProgram
    {
    public:
        CProgram();
        virtual void VSlot0();
        virtual void VSlot1();
        virtual void VSlot2();
        virtual void VSlot3();
        virtual void VSlot4();
        virtual void VSlot5();
        virtual void VSlot6();
        virtual void VSlot7();
        virtual void VSlot8();
        virtual void VSlot9();
        virtual void VSlot10();
        virtual void VSlot11();
        virtual void VSlot12();
        virtual void VSlot13();
        virtual void VSlot14();
        virtual void VSlot15();
        virtual void VSlot16();
        virtual void VSlot17();
        virtual void VSlot18();
        virtual void VSlot19();
        virtual void VSlot20();
        virtual void VSlot21();
        virtual void VSlot22();
        virtual void VSlot23();
        virtual void VSlot24();
        virtual void VSlot25();
        virtual void VSlot26();

    protected:
        long Error(CNode* pNode, unsigned int dwCode, const char* pszFormat, ...);

        unsigned char m_pad04[0x04];
        unsigned int m_cArgs;          // 0x08
        unsigned int m_dw0C;           // 0x0C
        CTypeDesc** m_ppTypes;         // 0x10
        CArgDesc** m_ppArgs;           // 0x14
        CInstruction** m_ppInsts;      // 0x18
        unsigned char m_pad1C[0x6C];   // 0x1C..0x87
        unsigned int m_dw88;           // 0x88
        unsigned char m_pad8C[0x40];   // 0x8C..0xCB
        unsigned int m_dwCC;           // 0xCC
        unsigned char m_padD0[0x0C];   // 0xD0..0xDB
    };

    class CShaderProgram : public CProgram
    {
    public:
        CShaderProgram();

        virtual long AllocTemp(unsigned int dwReg, unsigned int* pOut, unsigned int cCount, unsigned int b0, unsigned int b1); // +0x6C

    protected:
        long EmitDOT();
        long MatchABS();
        long FindPoolName(const char* psz, const char** ppOut, char ch, unsigned int dwArg);

        long EmitInstComplex(unsigned long dwOp, unsigned int* pDst, unsigned int cDst, unsigned int* pSrc, unsigned int* pSrcMod, unsigned int* pSrcSwiz, unsigned int cSrc, unsigned long f0, unsigned long f1, unsigned long f2);
        long EmitInstSimple(unsigned long dwOp);

        unsigned int m_dwDC;           // 0xDC
        CInstruction* m_pCurInst;      // 0xE0
        unsigned int m_dwE4;           // 0xE4
        unsigned int m_dwE8;           // 0xE8
        unsigned int* m_pTokens;       // 0xEC
        unsigned int m_cTokens;        // 0xF0
        unsigned int m_dwF4;           // 0xF4
        unsigned int m_dwF8;           // 0xF8
        unsigned int m_cValidated;     // 0xFC
        unsigned int m_dw100;          // 0x100
        unsigned int m_dw104;          // 0x104
        unsigned int m_dw108;          // 0x108
        unsigned int m_dw10C;          // 0x10C
        unsigned int m_dw110;          // 0x110
        unsigned int m_dw114;          // 0x114
        unsigned char m_pad118[0x20];  // 0x118..0x137
        unsigned int m_dw138;          // 0x138
        unsigned int m_dw13C;          // 0x13C
        unsigned int m_dw140;          // 0x140
        unsigned int m_rg144[3];       // 0x144..0x14F
        unsigned char m_pad150[0x18];  // 0x150..0x167
        CInstValidator* m_pValidator;  // 0x168
        unsigned int m_rg16C[7];       // 0x16C..0x187
        unsigned int m_dw188;          // 0x188
        unsigned int m_rg18C[7];       // 0x18C..0x1A7
        unsigned int m_dw1A8;          // 0x1A8
        unsigned int m_dw1AC;          // 0x1AC
    };

    CShaderProgram::CShaderProgram()
        : CProgram()
    {
        memset(m_rg16C, 0, sizeof(m_rg16C));
        memset(m_rg18C, 0, sizeof(m_rg18C));
        m_dw140 = 0xFFFFFFFF;
        m_dwDC = 0;
        m_pCurInst = 0;
        m_dwE4 = 0;
        memset(m_rg144, 0xFF, sizeof(m_rg144));
        m_pTokens = 0;
        m_cTokens = 0;
        m_dwF4 = 0;
        m_dw104 = 0;
        m_dw108 = 0;
        m_dw10C = 0;
        m_dw110 = 0;
        m_dw114 = 0;
        m_dwE8 = 0;
        m_pValidator = 0;
        m_dw138 = 0;
        m_dw1A8 = 0;
        m_dw188 = 0;
        m_dw1AC = 0;
    }

    long CShaderProgram::EmitDOT()
    {
        unsigned int rgTemp[2];
        unsigned int cSize = m_pCurInst->m_dwOpcode & 0xFFFFF;
        switch (cSize)
        {
        case 1:
            return EmitInstSimple(5);
        case 3:
            return EmitInstSimple(8);
        case 4:
            return EmitInstSimple(9);
        default:
            break;
        }

        long hr = AllocTemp(m_dwDC, rgTemp, 2, 0, 0);
        if (hr < 0)
            return hr;

        unsigned int* pSrc = m_pCurInst->m_pSrc;
        hr = EmitInstComplex(5, rgTemp, 2, pSrc, pSrc + 2, 0, 2, 0, 0, 0);
        if (hr < 0)
            return hr;

        hr = EmitInstComplex(2, m_pCurInst->m_pDst, m_pCurInst->m_cDst, rgTemp, rgTemp + 1, 0, 1, 0, 0, 0);
        if (hr < 0)
            return hr;

        return 0;
    }

    long CShaderProgram::MatchABS()
    {
        CInstruction* pInst = m_pCurInst;
        unsigned int cSize = pInst->m_dwOpcode & 0xFFFFF;
        for (unsigned int i = 0; i < cSize; i++)
        {
            unsigned int idx0 = pInst->m_pSrc[i];
            CArgDesc* pArg0 = m_ppArgs[idx0];
            CArgDesc* pArg2 = m_ppArgs[pInst->m_pSrc[cSize * 2 + i]];
            if (idx0 != pInst->m_pSrc[cSize + i])
                return 1;
            if (pArg2->m_dw38 != idx0 && (pArg2->m_dw38 == 0xFFFFFFFF || pArg2->m_dw38 != pArg0->m_dw38))
                return 1;
            if ((pArg2->m_dw3C ^ 0x80000) != pArg0->m_dw3C)
                return 1;
        }

        pInst->m_dwOpcode = (cSize & 0xFFFFF) | 0xF0000000;
        m_pCurInst->m_dw04 = cSize;
        return 0;
    }

    long CShaderProgram::FindPoolName(const char* psz, const char** ppOut, char ch, unsigned int dwArg)
    {
        *ppOut = 0;
        while (*psz)
        {
            if (tolower(*psz) == ch)
            {
                if (*ppOut != 0)
                {
                    CArgDesc* pArg = 0;
                    for (unsigned int i = 0; i < m_cArgs; i++)
                    {
                        if (m_ppArgs[i]->m_dw04 == dwArg)
                            pArg = m_ppArgs[i];
                    }
                    CNode* pNode = pArg ? pArg->m_p5C : 0;
                    Error(pNode, 0x119D, "cannot bind the same variable to multiple constants in the same constant bank");
                    return 0x80004005L;
                }
                *ppOut = psz;
            }
            psz++;
        }
        return 0;
    }
}
