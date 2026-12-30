// cl: /O1 /MD

extern "C" unsigned long __stdcall d3dx_crc32(unsigned long crc, const unsigned char* buf, unsigned int len);

namespace D3DX {

struct JQUANT_TBL {
    unsigned char pad0[0x80];
    int sent_table;
};

struct JHUFF_TBL {
    unsigned char pad0[0x114];
    int sent_table;
};

struct jpeg_common_struct;

struct jpeg_error_mgr {
    unsigned char pad0[0x08];
    void (__stdcall *output_message)(jpeg_common_struct* cinfo);
    void (__stdcall *format_message)(jpeg_common_struct* cinfo, char* buffer);
};

struct jpeg_memory_mgr {
    void* (__stdcall *alloc_small)(jpeg_common_struct* cinfo, int pool_id, unsigned int sizeofobject);
    unsigned char pad0[0x24];
    void (__stdcall *self_destruct)(jpeg_common_struct* cinfo);
};

struct jpeg_common_struct {
    jpeg_error_mgr* err;
    jpeg_memory_mgr* mem;
    unsigned char pad0[0x0c];
    int global_state;
};

struct png_info_struct {
    unsigned char pad0[0x08];
    unsigned long valid;
    unsigned char pad1[0x1c];
    float gamma;
    unsigned char srgb_intent;
};

struct png_struct_def;

typedef void (__cdecl *png_error_ptr)(png_struct_def*, const char*);

struct png_struct_def {
    unsigned char pad0[0x40];
    png_error_ptr error_fn;
    png_error_ptr warning_fn;
    void* error_ptr;
    unsigned char pad1[0x10];
    unsigned long flags;
    unsigned char pad2[0xa0];
    unsigned long crc;
    unsigned char pad3[0x20];
    int flush_dist;
};

int __stdcall png_sig_cmp(unsigned char* sig, unsigned int start, unsigned int num_to_check);
void __stdcall png_read_data(png_struct_def* png_ptr, unsigned char* data, unsigned int length);
void __stdcall png_calculate_crc(png_struct_def* png_ptr, unsigned char* ptr, unsigned int length);
void __stdcall png_read_start_row(png_struct_def* png_ptr);
void __stdcall png_read_transform_info(png_struct_def* png_ptr, png_info_struct* info_ptr);

void __stdcall png_warning(png_struct_def* png_ptr, const char* warning_message) {
    if (png_ptr->warning_fn != 0) {
        png_ptr->warning_fn(png_ptr, warning_message);
    }
}

int __stdcall png_check_sig(unsigned char* sig, int num) {
    return png_sig_cmp(sig, 0, (unsigned int)num) == 0;
}

void __stdcall png_reset_crc(png_struct_def* png_ptr) {
    png_ptr->crc = d3dx_crc32(0, 0, 0);
}

void __stdcall png_set_flush(png_struct_def* png_ptr, int nrows) {
    png_ptr->flush_dist = (nrows < 0) ? 0 : nrows;
}

void __stdcall png_crc_read(png_struct_def* png_ptr, unsigned char* buf, unsigned int length) {
    png_read_data(png_ptr, buf, length);
    png_calculate_crc(png_ptr, buf, length);
}

long __stdcall jround_up(long a, long b) {
    a += b - 1L;
    return a - (a % b);
}

void __stdcall png_set_error_fn(png_struct_def* png_ptr, void* error_ptr, png_error_ptr error_fn, png_error_ptr warning_fn) {
    png_ptr->error_ptr = error_ptr;
    png_ptr->error_fn = error_fn;
    png_ptr->warning_fn = warning_fn;
}

void __stdcall png_set_gAMA(png_struct_def* png_ptr, png_info_struct* info_ptr, double file_gamma) {
    if (png_ptr == 0 || info_ptr == 0) {
        return;
    }
    info_ptr->gamma = (float)file_gamma;
    info_ptr->valid |= 1;
}

void __stdcall png_set_sRGB(png_struct_def* png_ptr, png_info_struct* info_ptr, int srgb_intent) {
    if (png_ptr == 0 || info_ptr == 0) {
        return;
    }
    info_ptr->srgb_intent = (unsigned char)srgb_intent;
    info_ptr->valid |= 0x800;
}

void __stdcall png_read_update_info(png_struct_def* png_ptr, png_info_struct* info_ptr) {
    if (!(png_ptr->flags & 0x40)) {
        png_read_start_row(png_ptr);
    }
    png_read_transform_info(png_ptr, info_ptr);
}

} // namespace D3DX
