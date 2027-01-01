// cl: /O1 /MD
// Reconstructed D3DX9 vendored libpng leaf functions (Batch 7).
#include <string.h>
#include <math.h>

#pragma intrinsic(memset, fabs)

extern "C" {
    int __stdcall d3dx_deflate(void* strm, int flush);
}

namespace D3DX {

struct png_color_struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
};

struct z_stream_s {
    unsigned char* next_in;                                         // +0x00 (png_struct +0x64)
    unsigned int avail_in;                                          // +0x04 (+0x68)
    unsigned long total_in;                                         // +0x08 (+0x6c)
    unsigned char* next_out;                                        // +0x0c (+0x70)
    unsigned int avail_out;                                         // +0x10 (+0x74)
    unsigned long total_out;                                        // +0x14 (+0x78)
    const char* msg;                                                // +0x18 (+0x7c)
    void* state;                                                    // +0x1c (+0x80)
    void* (__stdcall* zalloc)(void*, unsigned int, unsigned int);   // +0x20 (+0x84)
    void (__stdcall* zfree)(void*, void*);                          // +0x24 (+0x88)
    void* opaque;                                                   // +0x28 (+0x8c)
    int data_type;                                                  // +0x2c (+0x90)
    unsigned long adler;                                            // +0x30 (+0x94)
    unsigned long reserved;                                         // +0x34 (+0x98)
};

struct png_struct_def {
    int jmpbuf[16];                                                 // +0x00
    unsigned char pad40[0x18];                                      // +0x40
    unsigned long mode;                                             // +0x58
    unsigned long flags;                                            // +0x5c
    unsigned long transformations;                                  // +0x60
    z_stream_s zstream;                                             // +0x64
    unsigned char* zbuf;                                            // +0x9c
    unsigned int zbuf_size;                                         // +0xa0
    unsigned char padA4[0x1c];                                      // +0xa4
    unsigned long num_rows;                                         // +0xc0
    unsigned char padC4[0x10];                                      // +0xc4
    unsigned long row_number;                                       // +0xd4
    unsigned char* prev_row;                                        // +0xd8
    unsigned char* row_buf;                                         // +0xdc
    unsigned char padE0[0x14];                                      // +0xe0
    unsigned long rowbytes;                                         // +0xf4
    unsigned char padF8[0x10];                                      // +0xf8
    unsigned short num_palette;                                     // +0x108
    unsigned char pad10A[0x0c];                                     // +0x10a
    unsigned char color_type;                                       // +0x116
    unsigned char pad117[0x0d];                                     // +0x117
    unsigned long flush_dist;                                       // +0x124
    unsigned long flush_rows;                                       // +0x128
    unsigned char pad12C[0x04];                                     // +0x12c
    float gamma;                                                    // +0x130
    float screen_gamma;                                             // +0x134
    unsigned char pad138[0x60];                                     // +0x138
    unsigned char bit_depth;                                        // +0x198
};

void __stdcall png_error(png_struct_def* png_ptr, const char* msg);
void __stdcall png_warning(png_struct_def* png_ptr, const char* msg);
void* __stdcall png_malloc(png_struct_def* png_ptr, unsigned long size);
void __stdcall png_write_chunk_start(png_struct_def* png_ptr, unsigned char* chunk_name, unsigned long length);
void __stdcall png_write_chunk_data(png_struct_def* png_ptr, unsigned char* data, unsigned int length);
void __stdcall png_write_chunk_end(png_struct_def* png_ptr);
void __stdcall png_write_IDAT(png_struct_def* png_ptr, unsigned char* data, unsigned int length);
void __stdcall png_write_finish_row(png_struct_def* png_ptr);
void __stdcall png_flush(png_struct_def* png_ptr);

void __stdcall png_set_gamma(png_struct_def* png_ptr, double scrn_gamma, double file_gamma) {
    if (fabs(scrn_gamma * file_gamma - 1.0) > 0.05) {
        png_ptr->transformations |= 0x2000;
    }
    png_ptr->gamma = (float)file_gamma;
    png_ptr->screen_gamma = (float)scrn_gamma;
}

void* __stdcall png_zalloc(void* png_ptr, unsigned int items, unsigned int size) {
    unsigned long num_bytes = (unsigned long)items * (unsigned long)size;
    void* ptr = png_malloc((png_struct_def*)png_ptr, num_bytes);
    if (ptr == 0) {
        return 0;
    }
    if (num_bytes > 0x8000) {
        memset(ptr, 0, 0x8000);
        memset((unsigned char*)ptr + 0x8000, 0, num_bytes - 0x8000);
    } else {
        memset(ptr, 0, num_bytes);
    }
    return ptr;
}

void __stdcall png_write_PLTE(png_struct_def* png_ptr, png_color_struct* palette, unsigned long num_pal) {
    unsigned long i;
    unsigned char buf[3];

    if ((png_ptr->bit_depth == 0 && num_pal == 0) || num_pal > 256) {
        if (png_ptr->color_type == 3) {
            png_error(png_ptr, "Invalid number of colors in palette");
        } else {
            png_warning(png_ptr, "Invalid number of colors in palette");
            return;
        }
    }

    png_ptr->num_palette = (unsigned short)num_pal;
    png_write_chunk_start(png_ptr, (unsigned char*)"PLTE", num_pal * 3);
    for (i = 0; i < num_pal; i++) {
        buf[0] = palette[i].red;
        buf[1] = palette[i].green;
        buf[2] = palette[i].blue;
        png_write_chunk_data(png_ptr, buf, 3);
    }
    png_write_chunk_end(png_ptr);
    png_ptr->mode |= 0x02;
}

void __stdcall png_write_flush(png_struct_def* png_ptr) {
    int wrote_IDAT;

    if (png_ptr->row_number >= png_ptr->num_rows) {
        return;
    }

    do {
        int ret = d3dx_deflate(&png_ptr->zstream, 2);
        wrote_IDAT = 0;
        if (ret != 0) {
            if (png_ptr->zstream.msg != 0) {
                png_error(png_ptr, png_ptr->zstream.msg);
            } else {
                png_error(png_ptr, "zlib error");
            }
        }
        if (!png_ptr->zstream.avail_out) {
            png_write_IDAT(png_ptr, png_ptr->zbuf, png_ptr->zbuf_size);
            png_ptr->zstream.next_out = png_ptr->zbuf;
            png_ptr->zstream.avail_out = png_ptr->zbuf_size;
            wrote_IDAT = 1;
        }
    } while (wrote_IDAT);

    if (png_ptr->zbuf_size != png_ptr->zstream.avail_out) {
        png_write_IDAT(png_ptr, png_ptr->zbuf, png_ptr->zbuf_size - png_ptr->zstream.avail_out);
        png_ptr->zstream.next_out = png_ptr->zbuf;
        png_ptr->zstream.avail_out = png_ptr->zbuf_size;
    }
    png_ptr->flush_rows = 0;
    png_flush(png_ptr);
}

void __stdcall png_write_filtered_row(png_struct_def* png_ptr, unsigned char* filtered_row) {
    png_ptr->zstream.next_in = filtered_row;
    png_ptr->zstream.avail_in = (unsigned int)png_ptr->rowbytes + 1;

    do {
        int ret = d3dx_deflate(&png_ptr->zstream, 0);
        if (ret != 0) {
            if (png_ptr->zstream.msg != 0) {
                png_error(png_ptr, png_ptr->zstream.msg);
            } else {
                png_error(png_ptr, "zlib error");
            }
        }
        if (!png_ptr->zstream.avail_out) {
            png_write_IDAT(png_ptr, png_ptr->zbuf, png_ptr->zbuf_size);
            png_ptr->zstream.next_out = png_ptr->zbuf;
            png_ptr->zstream.avail_out = png_ptr->zbuf_size;
        }
    } while (png_ptr->zstream.avail_in != 0);

    if (png_ptr->prev_row != 0) {
        unsigned char* tptr = png_ptr->prev_row;
        png_ptr->prev_row = png_ptr->row_buf;
        png_ptr->row_buf = tptr;
    }

    png_write_finish_row(png_ptr);

    png_ptr->flush_rows++;
    if (png_ptr->flush_dist > 0 && png_ptr->flush_rows >= png_ptr->flush_dist) {
        png_write_flush(png_ptr);
    }
}

} // namespace D3DX
