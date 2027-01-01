// cl: /O1 /MD
// Reconstructed D3DX9 vendored libpng 1.0.5 functions (Batch 8).
#include <string.h>

#pragma intrinsic(memset, memcpy, memcmp)

namespace D3DX {

typedef unsigned char png_byte;
typedef png_byte* png_bytep;
typedef unsigned int png_size_t;
typedef struct png_struct_def png_struct;
typedef png_struct* png_structp;
typedef void (__cdecl* png_rw_ptr)(png_structp, png_bytep, png_size_t);
typedef void (__cdecl* png_flush_ptr)(png_structp);

struct png_struct_def {
    int jmpbuf[16];                 // +0x00
    unsigned char pad40[0x1c];      // +0x40
    unsigned long flags;            // +0x5c
    unsigned char pad60[0x3c];      // +0x60
    unsigned char* zbuf;            // +0x9c
    unsigned int zbuf_size;         // +0xa0
    unsigned char padA4[0xf8];      // +0xa4
};                                  // size = 0x19c

void* __stdcall png_malloc(png_structp png_ptr, unsigned long size);
void __stdcall png_set_write_fn(png_structp png_ptr, void* io_ptr, png_rw_ptr write_data_fn, png_flush_ptr output_flush_fn);
void __stdcall png_set_filter_heuristics(png_structp png_ptr, int heuristic_method, int num_weights, double* filter_weights, double* filter_costs);

int __stdcall png_sig_cmp(png_bytep sig, png_size_t start, png_size_t num_to_check) {
    static const png_byte png_signature[8] = { 137, 80, 78, 71, 13, 10, 26, 10 };

    if (num_to_check > 8)
        num_to_check = 8;
    else if (num_to_check < 1)
        return 0;

    if (start > 7)
        return 0;

    if (start + num_to_check > 8)
        num_to_check = 8 - start;

    return memcmp(&sig[start], &png_signature[start], num_to_check);
}

void __stdcall png_write_init(png_structp png_ptr) {
    int tmp_jmp[16];
    memcpy(tmp_jmp, png_ptr->jmpbuf, sizeof(tmp_jmp));
    memset(png_ptr, 0, sizeof(png_struct));
    memcpy(png_ptr->jmpbuf, tmp_jmp, sizeof(tmp_jmp));

    png_ptr->zbuf_size = 8192;
    png_ptr->zbuf = (png_bytep)png_malloc(png_ptr, png_ptr->zbuf_size);

    png_set_write_fn(png_ptr, 0, 0, 0);
    png_set_filter_heuristics(png_ptr, 0, 1, 0, 0);
}

} // namespace D3DX
