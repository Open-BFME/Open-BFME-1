// cl: /O1 /MD
// Reconstructed D3DX9 vendored libpng leaf functions (Batch 4).

#pragma intrinsic(memset)

extern "C" void* __cdecl memset(void*, int, unsigned int);

namespace D3DX {

struct png_color_16_struct {
    unsigned char index;               // +0x00
    unsigned short red;                // +0x02
    unsigned short green;              // +0x04
    unsigned short blue;               // +0x06
    unsigned short gray;               // +0x08
};

struct png_struct_def {
    unsigned char pad00[0x58];
    unsigned int mode;                 // +0x58
    unsigned int flags;                // +0x5C
    unsigned int transformations;      // +0x60
    unsigned char pad64[0x9C - 0x64];
    unsigned char* zbuf;               // +0x9C
    unsigned int zbuf_size;            // +0xA0
    unsigned char padA4[0xBC - 0xA4];
    unsigned int height;               // +0xBC
    unsigned char padC0[0x100 - 0xC0];
    unsigned long crc;                 // +0x100
    unsigned char pad104[0x10C - 0x104];
    unsigned char chunk_name[5];       // +0x10C
    unsigned char pad111[0x11C - 0x111];
    unsigned char sig_bytes;           // +0x11C
    unsigned char pad11D[0x130 - 0x11D];
    float gamma;                       // +0x130
    float screen_gamma;                // +0x134
    unsigned char pad138[0x19C - 0x138];
};

struct png_info_struct {
    unsigned int width;                // +0x00
    unsigned int height;               // +0x04
    unsigned int valid;                // +0x08
    unsigned char pad0C[0x16 - 0x0C];
    unsigned short num_trans;          // +0x16
    unsigned char pad18[0x30 - 0x18];
    unsigned char* trans;              // +0x30
    png_color_16_struct trans_values;  // +0x34
};

struct png_row_info_struct {
    unsigned int width;                // +0x00
    unsigned int rowbytes;             // +0x04
    unsigned char color_type;          // +0x08
    unsigned char bit_depth;           // +0x09
    unsigned char channels;            // +0x0A
    unsigned char pixel_depth;         // +0x0B
};

typedef void (__cdecl *png_rw_ptr)(png_struct_def*, unsigned char*, unsigned int);
typedef void (__cdecl *png_flush_ptr)(png_struct_def*);

void __stdcall png_error(png_struct_def* png_ptr, const char* msg);
void __stdcall png_write_data(png_struct_def* png_ptr, unsigned char* data, unsigned int length);
void __stdcall png_read_data(png_struct_def* png_ptr, unsigned char* data, unsigned int length);
void __stdcall png_write_chunk(png_struct_def* png_ptr, unsigned char* chunk_name, unsigned char* data, unsigned int length);
void __stdcall png_set_sRGB(png_struct_def* png_ptr, png_info_struct* info_ptr, int intent);
void __stdcall png_set_gAMA(png_struct_def* png_ptr, png_info_struct* info_ptr, double file_gamma);
int __stdcall png_set_interlace_handling(png_struct_def* png_ptr);
void __stdcall png_write_row(png_struct_def* png_ptr, unsigned char* row);
unsigned long __stdcall png_get_uint_32(unsigned char* buf);

static const unsigned char png_signature[8] = { 137, 80, 78, 71, 13, 10, 26, 10 };
static unsigned char png_IDAT[5] = { 73, 68, 65, 84, 0 };
static unsigned char png_IEND[5] = { 73, 69, 78, 68, 0 };

void __stdcall png_write_IDAT(png_struct_def* png_ptr, unsigned char* data, unsigned int length) {
    png_write_chunk(png_ptr, png_IDAT, data, length);
    png_ptr->mode |= 0x04;
}

void __stdcall png_write_IEND(png_struct_def* png_ptr) {
    png_write_chunk(png_ptr, png_IEND, 0, 0);
    png_ptr->mode |= 0x10;
}

void __stdcall png_write_sig(png_struct_def* png_ptr) {
    png_write_data(png_ptr, (unsigned char*)&png_signature[png_ptr->sig_bytes], 8 - png_ptr->sig_bytes);
}

void __stdcall png_write_end(png_struct_def* png_ptr, png_info_struct* info_ptr) {
    if (!(png_ptr->mode & 0x04)) {
        png_error(png_ptr, "No IDATs written into file");
    }
    png_ptr->mode |= 0x08;
    png_write_IEND(png_ptr);
}

void __stdcall png_set_sRGB_gAMA_and_cHRM(png_struct_def* png_ptr, png_info_struct* info_ptr, int intent) {
    if (png_ptr == 0 || info_ptr == 0) {
        return;
    }
    png_set_sRGB(png_ptr, info_ptr, intent);
    png_set_gAMA(png_ptr, info_ptr, (double)0.45455f);
}

void __stdcall png_do_chop(png_row_info_struct* row_info, unsigned char* row) {
    if (row_info->bit_depth == 16) {
        unsigned char* sp = row;
        unsigned char* dp = row;
        unsigned int i;
        unsigned int istop = row_info->width * row_info->channels;
        for (i = 0; i < istop; i++) {
            *dp = *sp;
            sp += 2;
            dp++;
        }
        row_info->bit_depth = 8;
        row_info->pixel_depth = (unsigned char)(row_info->channels * 8);
        row_info->rowbytes = row_info->width * row_info->channels;
    }
}

void __stdcall png_write_image(png_struct_def* png_ptr, unsigned char** image) {
    int pass = png_set_interlace_handling(png_ptr);
    for (int j = 0; j < pass; j++) {
        unsigned char** rp = image;
        for (unsigned int i = 0; i < png_ptr->height; i++, rp++) {
            png_write_row(png_ptr, *rp);
        }
    }
}

void __stdcall png_set_tRNS(png_struct_def* png_ptr, png_info_struct* info_ptr, unsigned char* trans, int num_trans, png_color_16_struct* trans_values) {
    if (png_ptr == 0 || info_ptr == 0) {
        return;
    }
    if (trans != 0) {
        info_ptr->trans = trans;
    }
    if (trans_values != 0) {
        info_ptr->trans_values = *trans_values;
        if (num_trans == 0) {
            num_trans = 1;
        }
    }
    info_ptr->num_trans = (unsigned short)num_trans;
    info_ptr->valid |= 0x10;
}

int __stdcall png_crc_error(png_struct_def* png_ptr) {
    unsigned char crc_bytes[4];
    int need_crc = 1;

    if (png_ptr->chunk_name[0] & 0x20) {
        if ((png_ptr->flags & 0x300) == 0x300) {
            need_crc = 0;
        }
    } else {
        if (png_ptr->flags & 0x800) {
            need_crc = 0;
        }
    }

    png_read_data(png_ptr, crc_bytes, 4);

    if (need_crc) {
        return (png_get_uint_32(crc_bytes) != png_ptr->crc);
    }
    return 0;
}

} // namespace D3DX
