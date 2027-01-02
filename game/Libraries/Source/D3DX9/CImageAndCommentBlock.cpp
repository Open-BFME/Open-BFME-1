// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CCommentBlock, CImage.

#include <string.h>
#pragma intrinsic(memcmp)
#pragma intrinsic(memcpy)
#pragma intrinsic(memset)
#pragma intrinsic(strlen)

struct D3DXCOLOR
{
    float r;
    float g;
    float b;
    float a;
};

struct D3DXBOX
{
    unsigned int Left;
    unsigned int Top;
    unsigned int Right;
    unsigned int Bottom;
    unsigned int Front;
    unsigned int Back;
};

struct D3DX_BLT
{
    void *pData;                    // +0x00
    unsigned long Format;           // +0x04
    unsigned int uRowPitch;         // +0x08
    unsigned int uSlicePitch;       // +0x0c
    unsigned char m_pad10[0x18];
    D3DXBOX Box;                    // +0x28
    unsigned char m_pad40[0x10];
    void *pPalette;                 // +0x50
};

namespace D3DXShader
{
    struct CCommentNode
    {
        unsigned char *m_pData;     // +0x00
        unsigned int m_cbSize;      // +0x04
        unsigned int m_dwFlags;     // +0x08
        unsigned int m_uOffset;     // +0x0c
        CCommentNode *m_pNext;      // +0x10
    };

    class CCommentBlock
    {
    public:
        ~CCommentBlock();
        long Add(const void *pData, unsigned int cbSize, unsigned long dwFlags, unsigned long *puOffset);
        long WriteComment(unsigned long *pOut, unsigned int cDwords);

    protected:
        unsigned int m_dwFourCC;    // +0x00
        unsigned int m_cbData;      // +0x04
        CCommentNode *m_pHead;      // +0x08
        CCommentNode **m_ppTail;    // +0x0c
    };

    CCommentBlock::~CCommentBlock()
    {
        while (m_pHead)
        {
            CCommentNode *pNode = m_pHead;
            m_pHead = pNode->m_pNext;

            if ((pNode->m_dwFlags & 8) || !(pNode->m_dwFlags & 1))
                delete pNode->m_pData;
            delete pNode;
        }
    }

    long CCommentBlock::Add(const void *pData, unsigned int cbSize, unsigned long dwFlags, unsigned long *puOffset)
    {
        if (cbSize && !pData)
            return (long)0x80004005;

        if (cbSize == (unsigned int)-1)
            cbSize = strlen((const char *)pData) + 1;

        if (!(dwFlags & 1))
            dwFlags |= 2;

        if (dwFlags & 2)
        {
            for (CCommentNode *pNode = m_pHead; pNode; pNode = pNode->m_pNext)
            {
                if ((pNode->m_dwFlags & 2) &&
                    cbSize == pNode->m_cbSize &&
                    !memcmp(pData, pNode->m_pData, cbSize))
                {
                    if (puOffset)
                        *puOffset = pNode->m_uOffset;
                    if ((dwFlags & 1) && (dwFlags & 8))
                        delete (void *)pData;
                    return 0;
                }
            }
        }

        CCommentNode *pNode = new CCommentNode;
        if (!pNode)
            return (long)0x8007000e;

        if (!(dwFlags & 1))
        {
            pNode->m_pData = new unsigned char[cbSize];
            if (!pNode->m_pData)
            {
                delete pNode;
                return (long)0x8007000e;
            }
            memcpy(pNode->m_pData, pData, cbSize);
        }
        else
        {
            pNode->m_pData = (unsigned char *)pData;
        }

        if (!(dwFlags & 4))
            m_cbData = (m_cbData + 3) & ~3u;

        unsigned int uOffset = m_cbData;
        pNode->m_dwFlags = dwFlags;
        pNode->m_pNext = 0;
        pNode->m_uOffset = uOffset;
        pNode->m_cbSize = cbSize;

        m_cbData += cbSize;
        *m_ppTail = pNode;
        m_ppTail = &pNode->m_pNext;

        if (puOffset)
            *puOffset = pNode->m_uOffset;

        return 0;
    }

    long CCommentBlock::WriteComment(unsigned long *pOut, unsigned int cDwords)
    {
        unsigned int cRequired;
        if (cDwords == (unsigned int)-1)
        {
            cDwords = ((m_cbData + 3) >> 2) + 2;
        }
        else
        {
            cRequired = ((m_cbData + 3) >> 2) + 2;
            if (cDwords < cRequired)
                return (long)0x80004005;
        }

        if (cDwords > 0x8000)
            return (long)0x80004005;

        pOut[0] = (((cDwords - 1) & 0x7fff) << 16) | 0xfffe;
        pOut[1] = m_dwFourCC;

        unsigned char *pDst = (unsigned char *)(pOut + 2);
        unsigned int uOffset = 0;

        for (CCommentNode *pNode = m_pHead; pNode; pNode = pNode->m_pNext)
        {
            if (!(pNode->m_dwFlags & 4))
            {
                unsigned int uPad = ((uOffset + 3) & ~3u) - uOffset;
                memset(pDst, 0xab, uPad);
                pDst += uPad;
                uOffset += uPad;
            }

            memcpy(pDst, pNode->m_pData, pNode->m_cbSize);
            pDst += pNode->m_cbSize;
            uOffset += pNode->m_cbSize;
        }

        memset(pDst, 0xab, (cDwords * 4 - 8) - uOffset);
        return 0;
    }
}

namespace D3DXTex
{
    class CImage
    {
    public:
        ~CImage();
        long Initialize(D3DX_BLT *pBlt);

    protected:
        long m_Format;              // +0x00
        void *m_pData;              // +0x04
        void *m_pPalette;           // +0x08
        unsigned int m_uWidth;      // +0x0c
        unsigned int m_uHeight;     // +0x10
        unsigned int m_uDepth;      // +0x14
        D3DXBOX m_Box;              // +0x18
        unsigned int m_uRowPitch;   // +0x30
        unsigned int m_uSlicePitch; // +0x34
        int m_bOwnData;             // +0x38
        int m_bOwnPalette;          // +0x3c
        unsigned char m_pad40[0x0c];
        CImage *m_pNext;            // +0x4c
        CImage *m_pChild;           // +0x50
    };

    CImage::~CImage()
    {
        if (m_pData && m_bOwnData)
            delete m_pData;
        if (m_pPalette && m_bOwnPalette)
            delete m_pPalette;
        if (m_pNext)
            delete m_pNext;
        if (m_pChild)
            delete m_pChild;
    }

    long CImage::Initialize(D3DX_BLT *pBlt)
    {
        if (m_pData && m_bOwnData)
            delete m_pData;
        if (m_pPalette && m_bOwnPalette)
            delete m_pPalette;

        m_Format = pBlt->Format;
        m_pData = pBlt->pData;
        m_pPalette = pBlt->pPalette;
        m_Box = pBlt->Box;
        m_uRowPitch = pBlt->uRowPitch;
        m_uSlicePitch = pBlt->uSlicePitch;

        switch (m_Format)
        {
        case 0x31545844: // DXT1
        case 0x32545844: // DXT2
        case 0x33545844: // DXT3
        case 0x34545844: // DXT4
        case 0x35545844: // DXT5
            m_Box.Left &= ~3u;
            m_Box.Top &= ~3u;
            break;

        case 0x32595559: // YUY2
        case 0x42475247: // GRGB
        case 0x47424752: // RGBG
        case 0x59565955: // UYVY
            m_Box.Left &= ~1u;
            break;
        }

        m_bOwnData = 0;
        m_bOwnPalette = 0;
        m_uWidth = m_Box.Right - m_Box.Left;
        m_uHeight = m_Box.Bottom - m_Box.Top;
        m_uDepth = m_Box.Back - m_Box.Front;
        return 0;
    }
}
