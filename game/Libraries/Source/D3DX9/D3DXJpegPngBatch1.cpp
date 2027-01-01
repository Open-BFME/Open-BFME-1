// cl: /O1 /MD
// Reconstructed D3DX9 vendored libpng leaf functions (Batch 1).

#include <string.h>

#pragma intrinsic(memcpy, memset)

typedef unsigned char png_byte;
typedef unsigned short png_uint_16;
typedef unsigned long png_uint_32;
typedef unsigned int png_size_t;
typedef void* png_voidp;
typedef png_byte* png_bytep;
typedef png_byte** png_bytepp;
typedef const char* png_const_charp;

extern "C" unsigned long __stdcall d3dx_crc32(unsigned long crc, const unsigned char* buf, unsigned int len);

namespace D3DX {

struct png_color_struct;

struct png_info_struct {
    unsigned char pad00[0x08];
    unsigned long valid;            // +0x08
    unsigned char pad0C[0x04];
    png_color_struct* palette;      // +0x10
    unsigned short num_palette;     // +0x14
    unsigned char pad16[0x40 - 0x16];
};

struct png_struct_def {
    unsigned char pad00[0x5C];
    unsigned long flags;            // +0x5C
    unsigned char pad60[0x100 - 0x60];
    unsigned long crc;              // +0x100
    unsigned char pad104[0x10C - 0x104];
    unsigned long chunk_name_flags; // +0x10C
};

typedef png_struct_def* png_structp;
typedef png_struct_def** png_structpp;
typedef png_info_struct* png_infop;
typedef png_info_struct** png_infopp;
typedef png_color_struct* png_colorp;

void __stdcall png_write_row(png_structp png_ptr, png_bytep row);
void __stdcall png_destroy_struct(png_voidp struct_ptr);
png_voidp __stdcall png_create_struct(int type);
void __stdcall png_write_destroy(png_structp png_ptr);
void __stdcall png_reset_crc(png_structp png_ptr);
void __stdcall png_write_data(png_structp png_ptr, png_bytep data, png_size_t length);

void __stdcall png_write_rows(png_structp png_ptr, png_bytepp row, unsigned long num_rows) {
    unsigned long i;
    png_bytepp rp;
    for (i = 0, rp = row; i < num_rows; i++, rp++) {
        png_write_row(png_ptr, *rp);
    }
}

void* __stdcall png_memcpy_check(png_structp png_ptr, void* s1, void* s2, unsigned long size) {
    (void)png_ptr;
    return memcpy(s1, s2, (size_t)size);
}

void* __stdcall png_memset_check(png_structp png_ptr, void* s1, int value, unsigned long size) {
    (void)png_ptr;
    return memset(s1, value, (size_t)size);
}

void __stdcall png_save_uint_32(png_bytep buf, unsigned long i) {
    buf[0] = (png_byte)((i >> 24) & 0xff);
    buf[1] = (png_byte)((i >> 16) & 0xff);
    buf[2] = (png_byte)((i >> 8) & 0xff);
    buf[3] = (png_byte)(i & 0xff);
}

unsigned long __stdcall png_get_uint_32(png_bytep buf) {
    return ((unsigned long)buf[0] << 24) +
           ((unsigned long)buf[1] << 16) +
           ((unsigned long)buf[2] << 8) +
           (unsigned long)buf[3];
}

void __stdcall png_set_PLTE(png_structp png_ptr, png_infop info_ptr, png_colorp palette, int num_palette) {
    if (png_ptr == 0 || info_ptr == 0) {
        return;
    }
    info_ptr->palette = palette;
    info_ptr->num_palette = (unsigned short)num_palette;
    info_ptr->valid |= 0x08;
}

png_infop __stdcall png_create_info_struct(png_structp png_ptr) {
    png_infop info_ptr;
    if (png_ptr == 0) {
        return 0;
    }
    if ((info_ptr = (png_infop)png_create_struct(2)) != 0) {
        memset(info_ptr, 0, sizeof(png_info_struct));
    }
    return info_ptr;
}

void __stdcall png_destroy_info_struct(png_structp png_ptr, png_infopp info_ptr_ptr) {
    png_infop info_ptr = 0;
    (void)png_ptr;
    if (info_ptr_ptr != 0) {
        info_ptr = *info_ptr_ptr;
    }
    if (info_ptr != 0) {
        memset(info_ptr, 0, sizeof(png_info_struct));
        png_destroy_struct((png_voidp)info_ptr);
        *info_ptr_ptr = 0;
    }
}

void __stdcall png_destroy_write_struct(png_structpp png_ptr_ptr, png_infopp info_ptr_ptr) {
    png_structp png_ptr = 0;
    if (png_ptr_ptr != 0) {
        png_ptr = *png_ptr_ptr;
    }
    if (info_ptr_ptr != 0) {
        png_infop info_ptr = *info_ptr_ptr;
        if (info_ptr != 0) {
            png_destroy_struct((png_voidp)info_ptr);
            *info_ptr_ptr = 0;
        }
    }
    if (png_ptr != 0) {
        png_write_destroy(png_ptr);
        png_destroy_struct((png_voidp)png_ptr);
        *png_ptr_ptr = 0;
    }
}

void __stdcall png_calculate_crc(png_structp png_ptr, png_bytep ptr, png_size_t length) {
    int need_crc = 1;
    if (png_ptr->chunk_name_flags & 0x20) {
        if ((png_ptr->flags & 0x300) == 0x300) {
            need_crc = 0;
        }
    } else {
        if (png_ptr->flags & 0x800) {
            need_crc = 0;
        }
    }
    if (need_crc) {
        png_ptr->crc = d3dx_crc32(png_ptr->crc, ptr, length);
    }
}

void __stdcall png_write_chunk_start(png_structp png_ptr, png_bytep chunk_name, unsigned long length) {
    png_byte buf[4];
    png_save_uint_32(buf, length);
    png_write_data(png_ptr, buf, 4);
    png_write_data(png_ptr, chunk_name, 4);
    png_reset_crc(png_ptr);
    png_calculate_crc(png_ptr, chunk_name, 4);
}

void __stdcall png_write_chunk_data(png_structp png_ptr, png_bytep data, png_size_t length) {
    if (data != 0 && length > 0) {
        png_calculate_crc(png_ptr, data, length);
        png_write_data(png_ptr, data, length);
    }
}

void __stdcall png_write_chunk_end(png_structp png_ptr) {
    png_byte buf[4];
    png_save_uint_32(buf, png_ptr->crc);
    png_write_data(png_ptr, buf, 4);
}

void __stdcall png_write_chunk(png_structp png_ptr, png_bytep chunk_name, png_bytep data, png_size_t length) {
    png_write_chunk_start(png_ptr, chunk_name, (unsigned long)length);
    png_write_chunk_data(png_ptr, data, length);
    png_write_chunk_end(png_ptr);
}

} // namespace D3DX
