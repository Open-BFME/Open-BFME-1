// cl: /O1 /MD
// Reconstructed D3DXTex codec / filter leaf functions (d3dx9-summer2003).

int __stdcall isMMXprocessor();

namespace D3DX {
    struct png_struct_def;
    struct jpeg_compress_struct;
}

extern "C" void* __stdcall png_get_io_ptr(D3DX::png_struct_def* png_ptr);

namespace D3DXTex
{
    class CDataCollector
    {
    public:
        long WriteData(const void* pvData, unsigned long cbData, unsigned long* pcbWritten);
    };

    struct JpegDestMgr
    {
        unsigned char* next_output_byte;
        unsigned int free_in_buffer;
        unsigned int pad[3];
        CDataCollector* pCollector;
        unsigned char* pBuffer;
    };

    struct JpegCompressStruct
    {
        unsigned int pad[6];
        JpegDestMgr* dest;
    };

    void __stdcall init_destination(D3DX::jpeg_compress_struct* cinfo)
    {
        JpegDestMgr* dest = reinterpret_cast<JpegCompressStruct*>(cinfo)->dest;
        dest->pBuffer = new unsigned char[0x1000];
        dest->next_output_byte = dest->pBuffer;
        dest->free_in_buffer = 0x1000;
    }

    int __stdcall empty_output_buffer(D3DX::jpeg_compress_struct* cinfo)
    {
        JpegDestMgr* dest = reinterpret_cast<JpegCompressStruct*>(cinfo)->dest;
        unsigned long written;
        dest->pCollector->WriteData(dest->pBuffer, 0x1000, &written);
        dest->next_output_byte = dest->pBuffer;
        dest->free_in_buffer = 0x1000;
        return 1;
    }

    void __stdcall term_destination(D3DX::jpeg_compress_struct* cinfo)
    {
        JpegDestMgr* dest = reinterpret_cast<JpegCompressStruct*>(cinfo)->dest;
        unsigned int datacount = 0x1000 - dest->free_in_buffer;
        if (datacount != 0)
        {
            unsigned long written;
            dest->pCollector->WriteData(dest->pBuffer, datacount, &written);
        }
    }

    void __cdecl write_png_data(D3DX::png_struct_def* png_ptr, unsigned char* data, unsigned int length)
    {
        CDataCollector* pCollector = reinterpret_cast<CDataCollector*>(png_get_io_ptr(png_ptr));
        unsigned long written = 0;
        pCollector->WriteData(data, length, &written);
    }

    float __stdcall MSBConvert(float f)
    {
        unsigned int u = *reinterpret_cast<unsigned int*>(&f);
        unsigned int r = ((u & 0x0000FF00u) << 8)
                       + (u << 24)
                       + ((u & 0x00FF0000u) >> 8)
                       + (u >> 24);
        return *reinterpret_cast<float*>(&r);
    }

    typedef long (__stdcall *BoxFilter2DFn)(unsigned int*, unsigned int*, unsigned int, unsigned int, unsigned int, unsigned int);

    long __stdcall c_BoxFilter2D_A8R8G8B8(unsigned int*, unsigned int*, unsigned int, unsigned int, unsigned int, unsigned int);
    long __stdcall c_BoxFilter2D_X8R8G8B8(unsigned int*, unsigned int*, unsigned int, unsigned int, unsigned int, unsigned int);
    long __stdcall mmx_BoxFilter2D_A8R8G8B8(unsigned int*, unsigned int*, unsigned int, unsigned int, unsigned int, unsigned int);

    extern BoxFilter2DFn g_pBoxFilter2D_A8R8G8B8;
    extern BoxFilter2DFn g_pBoxFilter2D_X8R8G8B8;

    long __stdcall init_BoxFilter2D_A8R8G8B8(unsigned int* pDest, unsigned int* pSrc, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
    {
        if (isMMXprocessor())
        {
            g_pBoxFilter2D_A8R8G8B8 = mmx_BoxFilter2D_A8R8G8B8;
            g_pBoxFilter2D_X8R8G8B8 = mmx_BoxFilter2D_A8R8G8B8;
        }
        else
        {
            g_pBoxFilter2D_A8R8G8B8 = c_BoxFilter2D_A8R8G8B8;
            g_pBoxFilter2D_X8R8G8B8 = c_BoxFilter2D_X8R8G8B8;
        }
        return g_pBoxFilter2D_A8R8G8B8(pDest, pSrc, a, b, c, d);
    }

    long __stdcall init_BoxFilter2D_X8R8G8B8(unsigned int* pDest, unsigned int* pSrc, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
    {
        if (isMMXprocessor())
        {
            g_pBoxFilter2D_A8R8G8B8 = mmx_BoxFilter2D_A8R8G8B8;
            g_pBoxFilter2D_X8R8G8B8 = mmx_BoxFilter2D_A8R8G8B8;
        }
        else
        {
            g_pBoxFilter2D_A8R8G8B8 = c_BoxFilter2D_A8R8G8B8;
            g_pBoxFilter2D_X8R8G8B8 = c_BoxFilter2D_X8R8G8B8;
        }
        return g_pBoxFilter2D_X8R8G8B8(pDest, pSrc, a, b, c, d);
    }
}
