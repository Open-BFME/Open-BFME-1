// cl: /O1 /MD
// vendored=d3dx9-summer2003; reconstructed in C++

enum _D3DFORMAT {
    D3DFMT_UNKNOWN = 0
};

namespace D3DX {

struct jpeg_error_mgr;

struct jpeg_common_struct {
    jpeg_error_mgr* err;
};

struct jpeg_error_mgr {
    void* pad00;
    void* pad04;
    void (__stdcall* output_message)(jpeg_common_struct* cinfo);
    void (__stdcall* format_message)(jpeg_common_struct* cinfo, char* buffer);
    unsigned char pad10[0x74];
    int setjmp_buffer[16];
};

struct jpeg_source_mgr {
    const unsigned char* next_input_byte; // +0x00
    unsigned int bytes_in_buffer;         // +0x04
    unsigned char pad08[0x14];
    const unsigned char* buffer;          // +0x1c
    unsigned int buffer_size;             // +0x20
};

struct jpeg_decompress_struct {
    unsigned char pad00[0x18];
    jpeg_source_mgr* src;                 // +0x18
};

} // namespace D3DX

extern "C" __declspec(noreturn) void __cdecl longjmp(int* env, int val);

namespace D3DXTex {

void __stdcall d3dx_jpeg_skip_input_data(D3DX::jpeg_decompress_struct* cinfo, long num_bytes) {
    D3DX::jpeg_source_mgr* src = cinfo->src;
    src->next_input_byte += num_bytes;
    src->bytes_in_buffer -= num_bytes;
}

int __stdcall d3dx_jpeg_fill_input_buffer(D3DX::jpeg_decompress_struct* cinfo) {
    D3DX::jpeg_source_mgr* src = cinfo->src;
    src->next_input_byte = src->buffer;
    src->bytes_in_buffer = src->buffer_size;
    return 1;
}

void __stdcall d3dx_jpeg_error_exit(D3DX::jpeg_common_struct* cinfo) {
    cinfo->err->output_message(cinfo);
    longjmp(cinfo->err->setjmp_buffer, 1);
}

_D3DFORMAT __stdcall FindClosestExternalFormat(_D3DFORMAT fmt) {
    switch ((unsigned int)fmt) {
    case 0x36314c41:
        return (_D3DFORMAT)0x33;
    case 0x36315220:
        return (_D3DFORMAT)0x14;
    default:
        return fmt;
    }
}

void __stdcall d3dx_jpeg_output_message(D3DX::jpeg_common_struct* cinfo) {
    char buffer[200];
    cinfo->err->format_message(cinfo, buffer);
}

int __stdcall findendl(char* buf, unsigned long len) {
    for (unsigned long i = 0; i < len; ++i) {
        if (buf[i] == '\n')
            return i;
    }
    return 0;
}

} // namespace D3DXTex
