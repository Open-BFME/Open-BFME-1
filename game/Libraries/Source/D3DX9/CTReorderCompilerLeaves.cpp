// cl: /O1 /MD
// Reconstructed leaf methods of CTReorderInstructions and CCompiler
// from d3dx9.lib (Summer 2003 SDK).

struct ID3DXBuffer;
struct ID3DXConstantTable;

namespace D3DXCore
{
    void __stdcall HeapSort(int (__stdcall *pCompare)(unsigned int, unsigned int, const void*), unsigned int* pData, unsigned int uCount, const void* pContext);
}

namespace D3DXShader
{
    class CPreProcessor;
    class CNode;

    class CPool
    {
    public:
        unsigned char m_pad0[0x04];
        unsigned int m_dwFlags;
    };

    class CArgument
    {
    public:
        unsigned char m_pad0[0x04];
        unsigned int m_uPool;
        unsigned int m_uNext;
        unsigned char m_pad1[0x08];
        unsigned int m_uWriteInst;
        unsigned char m_pad2[0x18];
        unsigned int m_uFlags30;
        unsigned char m_pad2b[0x04];
        unsigned int m_uPrev;
        unsigned char m_pad2c[0x14];
        unsigned int m_uFlag50;
        unsigned char m_pad2d[0x04];
        unsigned int m_uFlag58;
        unsigned char m_pad3[0x14];
        unsigned int m_uLastWriter;
    };

    class CProgram
    {
    public:
        unsigned char m_pad0[0x10];
        CPool** m_ppPools;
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
        void Read(unsigned int uInst, unsigned int uArg);
        void Write(unsigned int uInst, unsigned int uArg);
        void ReverseInsts(unsigned int uStart, unsigned int uEnd);
        void RemoveDuplicates(unsigned int* pArr, unsigned int* pCount);
        void RecalculateLoad(unsigned int* pA, unsigned int* pB);
        long Bubble(unsigned int uInst);
        long Reduce();
        static int __stdcall CompareLoad(unsigned int a, unsigned int b, const void* pContext);

        unsigned int* m_puReadCount;
        unsigned int* m_puReadOffset;
        unsigned int* m_puReads;
        unsigned int m_uPad14;
        unsigned int m_uPad18;
        unsigned int* m_puWriteCount;
        unsigned int* m_puWriteOffset;
        unsigned int* m_puWrites;
        unsigned int* m_puDepCount;
        unsigned int* m_puLoadCost;
        unsigned int* m_puSortOrder;
        unsigned int m_uPad34;
        unsigned int m_uInstCount;
        unsigned int* m_puLoadOrder;
        unsigned int* m_puLoadScratch;
        unsigned int m_uPad44;
        unsigned int m_uPad48;
        unsigned int m_uLoad4C;
        unsigned int m_uLoad50;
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

    void CTReorderInstructions::Read(unsigned int uInst, unsigned int uArg)
    {
        for (;;)
        {
            CArgument* pArg = m_pProgram->m_ppArgs[uArg];
            if (pArg->m_uPrev != (unsigned int)-1)
            {
                uArg = pArg->m_uPrev;
                continue;
            }

            pArg->m_uFlags30 |= (unsigned int)-1;
            pArg->m_uLastWriter = uInst;
            if (!(m_pProgram->m_ppPools[pArg->m_uPool]->m_dwFlags & 0x10))
            {
                if (m_puReads)
                {
                    m_puReads[m_puReadOffset[uInst] + m_puReadCount[uInst]] = uArg;
                }
                m_puReadCount[uInst]++;
            }

            if (pArg->m_uNext == (unsigned int)-1)
                break;
            uArg = pArg->m_uNext;
        }
    }

    void CTReorderInstructions::Write(unsigned int uInst, unsigned int uArg)
    {
        CArgument* pArg = m_pProgram->m_ppArgs[uArg];
        if (!(m_pProgram->m_ppPools[pArg->m_uPool]->m_dwFlags & 0x20) && pArg->m_uFlag58)
        {
            if (m_puWrites)
            {
                m_puWrites[m_puWriteOffset[uInst] + m_puWriteCount[uInst]] = uArg;
            }
            m_puWriteCount[uInst]++;
        }

        if (pArg->m_uWriteInst != (unsigned int)-1)
        {
            Read(uInst, pArg->m_uWriteInst);
        }
    }

    void CTReorderInstructions::ReverseInsts(unsigned int uStart, unsigned int uEnd)
    {
        unsigned int uCount = (uEnd - uStart) >> 1;
        unsigned int uBack = uEnd - 1;
        for (unsigned int i = 0; i < uCount; ++i)
        {
            unsigned int uTmp = m_puLoadOrder[uStart + i];
            m_puLoadOrder[uStart + i] = m_puLoadOrder[uBack - i];
            m_puLoadOrder[uBack - i] = uTmp;
        }
    }

    long CTReorderInstructions::Reduce()
    {
        RecalculateLoad(&m_uLoad50, &m_uLoad4C);
        for (unsigned int i = 0; i < m_uInstCount; ++i)
        {
            m_puSortOrder[i] = i;
            m_puLoadScratch[i] = m_puLoadOrder[i];
        }

        D3DXCore::HeapSort(CompareLoad, m_puSortOrder, m_uInstCount, this);

        for (unsigned int i = 0; i < m_uInstCount; ++i)
        {
            long hr = Bubble(m_puSortOrder[i]);
            if (hr < 0)
                return hr;
            if (hr == 0)
                return 0;
        }

        return 1;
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
