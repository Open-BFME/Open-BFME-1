// cl: /O1 /MD
// Reconstructed leaf methods of CTReorderInstructions and CCompiler
// from d3dx9.lib (Summer 2003 SDK).

struct ID3DXBuffer;
struct ID3DXConstantTable;

namespace D3DXShader
{
    class CPreProcessor;
    class CNode;

    class CArgument
    {
    public:
        unsigned char m_pad0[0x08];
        unsigned int m_uNext;
        unsigned char m_pad1[0x08];
        unsigned int m_uWriteInst;
        unsigned char m_pad2[0x38];
        unsigned int m_uFlag50;
        unsigned char m_pad3[0x1C];
        unsigned int m_uLastWriter;
    };

    class CProgram
    {
    public:
        unsigned char m_pad0[0x14];
        CArgument** m_ppArgs;
    };

    class CTransform
    {
    public:
        virtual ~CTransform();
        CTransform(CProgram* pProgram) : m_pProgram(pProgram) {}

    protected:
        CProgram* m_pProgram;
    };

    class CTReorderInstructions : public CTransform
    {
    public:
        virtual ~CTReorderInstructions();
        CTReorderInstructions(CProgram* pProgram);

    protected:
        void UpdateRead(unsigned int uInst, unsigned int uArg);
        void UpdateWrite(unsigned int uInst, unsigned int uArg);
        static int __stdcall CompareLoad(unsigned int a, unsigned int b, const void* pContext);

        unsigned char m_pad0[0x20];
        unsigned int* m_puDepCount;
        unsigned int* m_puLoadCost;
        unsigned char m_pad1[0x0C];
        unsigned int* m_puLoadOrder;
    };

    class CParserBase
    {
    public:
        virtual ~CParserBase();
    };

    class CCompiler
    {
    public:
        ~CCompiler();
        long CompileFunction(
            CPreProcessor* pPreProcessor,
            CNode* pFunction,
            CNode* pTarget,
            CNode* pNode3,
            int nInt,
            const char* pEntry,
            unsigned long dwFlags,
            ID3DXBuffer** ppShader,
            ID3DXConstantTable** ppConstantTable);

    protected:
        long CompileInternal(
            CPreProcessor* pPreProcessor,
            CNode* pFunction,
            const char* pName0,
            CNode* pTarget,
            CNode* pNode2,
            CNode* pNode3,
            int nInt,
            const char* pEntry,
            unsigned long dwFlags,
            ID3DXBuffer** ppShader,
            ID3DXConstantTable** ppConstantTable);
        long EmitTemp(unsigned int* pTemps, unsigned int uCount);
        void StackFree(unsigned int* pData);

        unsigned char m_pad0[0x08];
        CParserBase* m_pParser;
        unsigned char m_pad1[0x0C];
        void* m_pBuf18;
        unsigned char m_pad2[0x64];
        unsigned int* m_pStack;
        int m_nStackSize;
        void* m_pBuf88;
        unsigned int m_uPad8C;
        void* m_pBuf90;
    };

    CTReorderInstructions::CTReorderInstructions(CProgram* pProgram)
        : CTransform(pProgram)
    {
    }

    void CTReorderInstructions::UpdateRead(unsigned int uInst, unsigned int uArg)
    {
        do
        {
            CArgument* pArg = m_pProgram->m_ppArgs[uArg];
            if (pArg->m_uLastWriter == uInst)
            {
                m_puDepCount[uInst]++;
            }
            if (pArg->m_uFlag50)
            {
                pArg->m_uLastWriter = uInst;
                m_puDepCount[uInst]--;
            }
            uArg = pArg->m_uNext;
        }
        while (uArg != (unsigned int)-1);
    }

    void CTReorderInstructions::UpdateWrite(unsigned int uInst, unsigned int uArg)
    {
        unsigned int uWrite = m_pProgram->m_ppArgs[uArg]->m_uWriteInst;
        if (uWrite != (unsigned int)-1)
        {
            UpdateRead(uInst, uWrite);
        }
    }

    int __stdcall CTReorderInstructions::CompareLoad(unsigned int a, unsigned int b, const void* pContext)
    {
        const CTReorderInstructions* pThis = (const CTReorderInstructions*)pContext;
        unsigned int uA = pThis->m_puLoadOrder[a];
        unsigned int uB = pThis->m_puLoadOrder[b];
        unsigned int uCostA = pThis->m_puLoadCost[uA];
        unsigned int uCostB = pThis->m_puLoadCost[uB];
        if (uCostA > uCostB)
        {
            return -1;
        }
        if (uCostA < uCostB)
        {
            return 1;
        }
        if (uB > uA)
        {
            return -1;
        }
        if (uB < uA)
        {
            return 1;
        }
        return 0;
    }

    CCompiler::~CCompiler()
    {
        delete m_pParser;
        delete m_pBuf18;
        delete m_pStack;
        delete m_pBuf88;
        delete m_pBuf90;
    }

    long CCompiler::EmitTemp(unsigned int* pTemps, unsigned int uCount)
    {
        for (unsigned int i = 0; i < uCount; i++)
        {
            pTemps[i] = (unsigned int)-1;
        }
        return 0;
    }

    void CCompiler::StackFree(unsigned int* pData)
    {
        if (pData)
        {
            unsigned int* pHeader = pData - 2;
            m_pStack = (unsigned int*)pHeader[0];
            int nSize = (int)pHeader[1];
            if (nSize > 0)
            {
                m_nStackSize = nSize;
            }
            else
            {
                m_nStackSize = -nSize;
                delete pHeader;
            }
        }
    }

    long CCompiler::CompileFunction(
        CPreProcessor* pPreProcessor,
        CNode* pFunction,
        CNode* pTarget,
        CNode* pNode3,
        int nInt,
        const char* pEntry,
        unsigned long dwFlags,
        ID3DXBuffer** ppShader,
        ID3DXConstantTable** ppConstantTable)
    {
        if (ppShader)
        {
            *ppShader = 0;
        }
        if (ppConstantTable)
        {
            *ppConstantTable = 0;
        }
        return CompileInternal(
            pPreProcessor,
            pFunction,
            0,
            pTarget,
            0,
            pNode3,
            nInt,
            pEntry,
            dwFlags,
            ppShader,
            ppConstantTable);
    }
}
