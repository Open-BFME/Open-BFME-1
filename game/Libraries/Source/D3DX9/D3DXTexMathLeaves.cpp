// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003): D3DXCOLOR ctor, CImage,
// CDataCollector ctor, CStringStack, and CStringBuffer leaf methods.

typedef long HRESULT;

struct D3DXCOLOR
{
    float r, g, b, a;

    D3DXCOLOR(float r, float g, float b, float a);
};

D3DXCOLOR::D3DXCOLOR(float r, float g, float b, float a)
    : r(r), g(g), b(b), a(a)
{
}

namespace D3DXCore
{
    class CBuffer
    {
    public:
        CBuffer();
        virtual ~CBuffer();
        virtual HRESULT __stdcall QueryInterface(const void *iid, void **ppObject) = 0;
        virtual unsigned long __stdcall AddRef() = 0;
        virtual unsigned long __stdcall Release() = 0;
        virtual void *__stdcall GetBufferPointer() = 0;
        virtual unsigned long __stdcall GetBufferSize() = 0;
        virtual HRESULT Init(unsigned long size);

    protected:
        unsigned long m_refCount;
        unsigned long m_size;
        unsigned char *m_pData;
    };

    class CStringBuffer : public CBuffer
    {
    public:
        virtual HRESULT Init(unsigned long size);

    protected:
        unsigned char *m_pCur;
        unsigned char *m_pEnd;
    };

    HRESULT CStringBuffer::Init(unsigned long size)
    {
        HRESULT hr = CBuffer::Init(size);
        if (hr < 0)
            return hr;
        m_pCur = m_pData;
        m_pEnd = m_pData + m_size;
        return 0;
    }

    class CFile
    {
    public:
        CFile();
        ~CFile();
    protected:
        unsigned int m_filePad[4]; // 0x10 bytes
    };

    class CStringStack
    {
    public:
        ~CStringStack();
        HRESULT Pop(char **ppsz);

    protected:
        char **m_ppStrings;
        unsigned int m_uCount;
    };

    CStringStack::~CStringStack()
    {
        if (m_ppStrings)
        {
            for (unsigned int i = 0; i < m_uCount; i++)
            {
                if (m_ppStrings[i])
                    delete m_ppStrings[i];
            }
            delete m_ppStrings;
        }
    }

    HRESULT CStringStack::Pop(char **ppsz)
    {
        if (!m_uCount)
        {
            if (ppsz)
                *ppsz = 0;
            return (HRESULT)0x80004005;
        }
        m_uCount--;
        if (ppsz)
            *ppsz = m_ppStrings[m_uCount];
        return 0;
    }
}

namespace D3DXTex
{
    class CDataCollector : public D3DXCore::CFile
    {
    public:
        CDataCollector();

    protected:
        unsigned int m_field10;     // +0x10
        void *m_pUnk14;             // +0x14
        void *m_pBuf18;             // +0x18
        unsigned int m_field1C;     // +0x1C
        unsigned int m_field20;     // +0x20
    };

    CDataCollector::CDataCollector()
    {
        m_field10 = 0;
        m_pUnk14 = 0;
        m_field20 = 0;
        m_pBuf18 = 0;
        m_field1C = 0;
    }

    class CImage
    {
    public:
        CImage();

    private:
        HRESULT LoadBMP(const void *pData, unsigned long cbData);
        HRESULT LoadDIB(const void *pData, unsigned long cbData);

    protected:
        unsigned int m_field00;     // +0x00
        unsigned int m_field04;     // +0x04
        unsigned int m_field08;     // +0x08
        unsigned int m_pad0C[11];   // +0x0C..+0x37
        unsigned int m_field38;     // +0x38
        unsigned int m_field3C;     // +0x3C
        unsigned int m_pad40[3];    // +0x40..+0x4B
        unsigned int m_field4C;     // +0x4C
        unsigned int m_field50;     // +0x50
    };

    CImage::CImage()
    {
        m_field00 = 0;
        m_field04 = 0;
        m_field08 = 0;
        m_field38 = 0;
        m_field3C = 0;
        m_field4C = 0;
        m_field50 = 0;
    }

    HRESULT CImage::LoadBMP(const void *pData, unsigned long cbData)
    {
        const unsigned char *pBytes = (const unsigned char *)pData;
        if (cbData >= 14 && *(const unsigned short *)pBytes == 0x4D42 &&
            *(const unsigned long *)(pBytes + 2) <= cbData)
        {
            return LoadDIB(pBytes + 14, cbData - 14);
        }
        return (HRESULT)0x80004005;
    }
}
