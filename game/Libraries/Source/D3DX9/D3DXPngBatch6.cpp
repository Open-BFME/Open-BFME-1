// cl: /O1 /MD
// Reconstructed D3DX9 vendored libpng leaf functions (Batch 6).

namespace D3DX {

struct png_color_struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
};

struct png_info_struct;

struct png_struct_def {
    int jmpbuf[16];                                                 // +0x00
    void (__cdecl* error_fn)(png_struct_def*, const char*);         // +0x40
    unsigned char pad44[0x19];                                      // +0x44
    unsigned char flags;                                            // +0x5d
    unsigned char pad5e[0x3e];                                      // +0x5e
    unsigned char* zbuf;                                            // +0x9c
    unsigned int zbuf_size;                                         // +0xa0
    unsigned char padA4[0x68];                                      // +0xa4
    unsigned char chunk_name[5];                                    // +0x10c
};

void __stdcall png_destroy_struct(void* struct_ptr);
void __stdcall png_chunk_error(png_struct_def* png_ptr, const char* msg);
void __stdcall png_chunk_warning(png_struct_def* png_ptr, const char* msg);
void __stdcall png_read_destroy(png_struct_def* png_ptr, png_info_struct* info_ptr, png_info_struct* end_info_ptr);
void __stdcall png_crc_read(png_struct_def* png_ptr, unsigned char* buf, unsigned int length);
int __stdcall png_crc_error(png_struct_def* png_ptr);

unsigned short __stdcall png_get_uint_16(unsigned char* buf) {
    unsigned short i = (unsigned short)(((unsigned int)buf[0] << 8) + (unsigned int)buf[1]);
    return i;
}

void __stdcall png_build_grayscale_palette(int bit_depth, png_color_struct* palette) {
    int num_palette;
    int color_inc;
    int i;
    int v;

    if (palette == 0) {
        return;
    }

    switch (bit_depth) {
    case 1:
        num_palette = 2;
        color_inc = 0xff;
        break;
    case 2:
        num_palette = 4;
        color_inc = 0x55;
        break;
    case 4:
        num_palette = 16;
        color_inc = 0x11;
        break;
    case 8:
        num_palette = 256;
        color_inc = 1;
        break;
    default:
        num_palette = 0;
        color_inc = 0;
        break;
    }

    for (i = 0, v = 0; i < num_palette; i++, v += color_inc) {
        palette[i].red = (unsigned char)v;
        palette[i].green = (unsigned char)v;
        palette[i].blue = (unsigned char)v;
    }
}

void __stdcall png_check_chunk_name(png_struct_def* png_ptr, unsigned char* chunk_name) {
    if (chunk_name[0] < 41 || chunk_name[0] > 122 || (chunk_name[0] > 90 && chunk_name[0] < 97) ||
        chunk_name[1] < 41 || chunk_name[1] > 122 || (chunk_name[1] > 90 && chunk_name[1] < 97) ||
        chunk_name[2] < 41 || chunk_name[2] > 122 || (chunk_name[2] > 90 && chunk_name[2] < 97) ||
        chunk_name[3] < 41 || chunk_name[3] > 122 || (chunk_name[3] > 90 && chunk_name[3] < 97)) {
        png_chunk_error(png_ptr, "invalid chunk type");
    }
}

void __stdcall png_destroy_read_struct(png_struct_def** png_ptr_ptr, png_info_struct** info_ptr_ptr, png_info_struct** end_info_ptr_ptr) {
    png_struct_def* png_ptr = 0;
    png_info_struct* info_ptr = 0;
    png_info_struct* end_info_ptr = 0;

    if (png_ptr_ptr != 0) {
        png_ptr = *png_ptr_ptr;
    }
    if (info_ptr_ptr != 0) {
        info_ptr = *info_ptr_ptr;
    }
    if (end_info_ptr_ptr != 0) {
        end_info_ptr = *end_info_ptr_ptr;
    }

    if (png_ptr != 0) {
        png_read_destroy(png_ptr, info_ptr, end_info_ptr);
    }

    if (info_ptr != 0) {
        png_destroy_struct(info_ptr);
        *info_ptr_ptr = 0;
    }

    if (end_info_ptr != 0) {
        png_destroy_struct(end_info_ptr);
        *end_info_ptr_ptr = 0;
    }

    if (png_ptr != 0) {
        png_destroy_struct(png_ptr);
        *png_ptr_ptr = 0;
    }
}

int __stdcall png_crc_finish(png_struct_def* png_ptr, unsigned long skip) {
    unsigned int i;
    unsigned int istop = png_ptr->zbuf_size;

    for (i = (unsigned int)skip; i > istop; i -= istop) {
        png_crc_read(png_ptr, png_ptr->zbuf, png_ptr->zbuf_size);
    }
    if (i) {
        png_crc_read(png_ptr, png_ptr->zbuf, i);
    }

    if (png_crc_error(png_ptr)) {
        if (((png_ptr->chunk_name[0] & 0x20) && !(png_ptr->flags & 0x02)) ||
            (!(png_ptr->chunk_name[0] & 0x20) && (png_ptr->flags & 0x04))) {
            png_chunk_warning(png_ptr, "CRC error");
        } else {
            png_chunk_error(png_ptr, "CRC error");
        }
        return 1;
    }
    return 0;
}

} // namespace D3DX
