// cl: /O1 /MD
// Reconstructed D3DX9 vendored libpng leaf functions (Batch 3).

#pragma intrinsic(memset)
#pragma intrinsic(memcmp)
#pragma intrinsic(fabs)

extern "C" int __cdecl memcmp(const void*, const void*, unsigned int);
extern "C" void* __cdecl memset(void*, int, unsigned int);
extern "C" double __cdecl fabs(double);

namespace D3DX {

struct png_color_struct;
struct png_struct_def;

typedef void (__cdecl *png_rw_ptr)(png_struct_def*, unsigned char*, unsigned int);
typedef void (__cdecl *png_flush_ptr)(png_struct_def*);

struct png_struct_def {
    unsigned char pad00[0x4C];
    png_rw_ptr write_data_fn;          // +0x4C
    png_rw_ptr read_data_fn;           // +0x50
    void* io_ptr;                      // +0x54
    unsigned int mode;                 // +0x58
    unsigned int flags;                // +0x5C (note: transformations at +0x60)
    unsigned int transformations;      // +0x60
    unsigned char pad64[0xA8 - 0x64];
    int zlib_method;                   // +0xA8
    int zlib_window_bits;              // +0xAC
    unsigned char padB0[0xBC - 0xB0];
    unsigned int height;               // +0xBC
    unsigned int num_rows;             // +0xC0
    unsigned char padC4[0x10C - 0xC4];
    unsigned char chunk_name[5];       // +0x10C
    unsigned char pad111[0x11C - 0x111];
    unsigned char sig_bytes;           // +0x11C
    unsigned char pad11D[0x120 - 0x11D];
    png_flush_ptr output_flush_fn;     // +0x120
    unsigned char pad124[0x130 - 0x124];
    float gamma;                       // +0x130
    float screen_gamma;                // +0x134
};

struct png_info_struct {
    unsigned int width;                // +0x00
    unsigned int height;               // +0x04
    unsigned int valid;                // +0x08
    unsigned char pad0C[0x10 - 0x0C];
    png_color_struct* palette;         // +0x10
    unsigned short num_palette;        // +0x14
    unsigned char pad16[0x18 - 0x16];
    unsigned char bit_depth;           // +0x18
    unsigned char color_type;          // +0x19
    unsigned char compression_type;    // +0x1A
    unsigned char filter_type;         // +0x1B
    unsigned char interlace_type;      // +0x1C
};

struct png_row_info_struct {
    unsigned int width;                // +0x00
    unsigned int rowbytes;             // +0x04
    unsigned char color_type;          // +0x08
    unsigned char bit_depth;           // +0x09
    unsigned char channels;            // +0x0A
    unsigned char pixel_depth;         // +0x0B
};

void __stdcall png_error(png_struct_def* png_ptr, const char* msg);
void __stdcall png_warning(png_struct_def* png_ptr, const char* msg);
void __stdcall png_chunk_error(png_struct_def* png_ptr, const char* msg);
void* __stdcall png_malloc(png_struct_def* png_ptr, unsigned long size);
void __stdcall png_write_sig(png_struct_def* png_ptr);
void __stdcall png_write_IHDR(png_struct_def* png_ptr, unsigned long width, unsigned long height, int bit_depth, int color_type, int compression_method, int filter_method, int interlace_method);
void __stdcall png_write_PLTE(png_struct_def* png_ptr, png_color_struct* palette, unsigned long num_pal);
int __stdcall png_set_interlace_handling(png_struct_def* png_ptr);
void __stdcall png_write_row(png_struct_def* png_ptr, unsigned char* row);
void __stdcall png_read_row(png_struct_def* png_ptr, unsigned char* row, unsigned char* display_row);
int __stdcall png_crc_finish(png_struct_def* png_ptr, unsigned long skip);
void __stdcall png_check_chunk_name(png_struct_def* png_ptr, unsigned char* chunk_name);

void __stdcall png_set_compression_method(png_struct_def* png_ptr, int method) {
    if (method != 8) {
        png_warning(png_ptr, "Only compression method 8 is supported by PNG");
    }
    png_ptr->flags |= 0x10;
    png_ptr->zlib_method = method;
}

void __stdcall png_write_data(png_struct_def* png_ptr, unsigned char* data, unsigned int length) {
    if (png_ptr->write_data_fn != 0) {
        (*png_ptr->write_data_fn)(png_ptr, data, length);
    } else {
        png_error(png_ptr, "Call to NULL write function");
    }
}

void __stdcall png_read_data(png_struct_def* png_ptr, unsigned char* data, unsigned int length) {
    if (png_ptr->read_data_fn != 0) {
        (*png_ptr->read_data_fn)(png_ptr, data, length);
    } else {
        png_error(png_ptr, "Call to NULL read function");
    }
}

void __stdcall png_set_sig_bytes(png_struct_def* png_ptr, int num_bytes) {
    if (num_bytes > 8) {
        png_error(png_ptr, "Too many bytes for PNG signature.");
    }
    png_ptr->sig_bytes = (unsigned char)(num_bytes < 0 ? 0 : num_bytes);
}

void __stdcall png_set_compression_window_bits(png_struct_def* png_ptr, int window_bits) {
    if (window_bits > 15) {
        png_warning(png_ptr, "Only compression windows <= 32k supported by PNG");
    } else if (window_bits < 8) {
        png_warning(png_ptr, "Only compression windows >= 256 supported by PNG");
    }
    png_ptr->flags |= 0x08;
    png_ptr->zlib_window_bits = window_bits;
}

void __stdcall png_set_read_fn(png_struct_def* png_ptr, void* io_ptr, png_rw_ptr read_data_fn) {
    png_ptr->io_ptr = io_ptr;
    png_ptr->read_data_fn = read_data_fn;
    if (png_ptr->write_data_fn != 0) {
        png_ptr->write_data_fn = 0;
        png_warning(png_ptr, "It's an error to set both read_data_fn and write_data_fn in the ");
        png_warning(png_ptr, "same structure.  Resetting write_data_fn to NULL.");
    }
    png_ptr->output_flush_fn = 0;
}

void __stdcall png_read_image(png_struct_def* png_ptr, unsigned char** image) {
    unsigned int i, image_height;
    int pass, j;
    pass = png_set_interlace_handling(png_ptr);
    image_height = png_ptr->height;
    png_ptr->num_rows = image_height;
    for (j = 0; j < pass; j++) {
        unsigned char** rp = image;
        for (i = 0; i < image_height; i++) {
            png_read_row(png_ptr, *rp, 0);
            rp++;
        }
    }
}

void __stdcall png_set_write_fn(png_struct_def* png_ptr, void* io_ptr, png_rw_ptr write_data_fn, png_flush_ptr output_flush_fn) {
    png_ptr->io_ptr = io_ptr;
    png_ptr->write_data_fn = write_data_fn;
    png_ptr->output_flush_fn = output_flush_fn;
    if (png_ptr->read_data_fn != 0) {
        png_ptr->read_data_fn = 0;
        png_warning(png_ptr, "Attempted to set both read_data_fn and write_data_fn in");
        png_warning(png_ptr, "the same structure.  Resetting read_data_fn to NULL.");
    }
}

void __stdcall png_handle_IEND(png_struct_def* png_ptr, png_info_struct* info_ptr, unsigned long length) {
    if (!(png_ptr->mode & 0x01) || !(png_ptr->mode & 0x04)) {
        png_error(png_ptr, "No image in file");
        if (info_ptr == 0) {
            return;
        }
    }
    png_ptr->mode |= 0x18;
    if (length != 0) {
        png_warning(png_ptr, "Incorrect IEND chunk length");
    }
    png_crc_finish(png_ptr, length);
}

void __stdcall png_handle_unknown(png_struct_def* png_ptr, png_info_struct* info_ptr, unsigned long length) {
    png_check_chunk_name(png_ptr, png_ptr->chunk_name);
    if (!(png_ptr->chunk_name[0] & 0x20)) {
        png_chunk_error(png_ptr, "unknown critical chunk");
        if (info_ptr == 0) {
            return;
        }
    }
    if (png_ptr->mode & 0x04) {
        png_ptr->mode |= 0x08;
    }
    png_crc_finish(png_ptr, length);
}

void __stdcall png_write_info(png_struct_def* png_ptr, png_info_struct* info_ptr) {
    png_write_sig(png_ptr);
    png_write_IHDR(
        png_ptr,
        info_ptr->width,
        info_ptr->height,
        info_ptr->bit_depth,
        info_ptr->color_type,
        info_ptr->compression_type,
        info_ptr->filter_type,
        info_ptr->interlace_type);
    if (info_ptr->valid & 0x08) {
        png_write_PLTE(png_ptr, info_ptr->palette, info_ptr->num_palette);
    } else if (info_ptr->color_type == 3) {
        png_error(png_ptr, "Valid palette required for paletted images\n");
    }
}

} // namespace D3DX
