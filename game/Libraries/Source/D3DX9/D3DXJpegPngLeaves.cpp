// cl: /O1 /MD

extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

namespace D3DX {

struct jpeg_error_mgr {
    unsigned char pad0[0x14];
    int msg_code;
    unsigned char pad1[0x54];
    long num_warnings;
};

struct jpeg_memory_mgr {
    unsigned char pad0[0x2c];
    long max_memory_to_use;
};

struct jpeg_common_struct {
    jpeg_error_mgr* err;
    jpeg_memory_mgr* mem;
};

struct jpeg_component_info {
    int dummy;
};

struct jpeg_decompress_struct;

int __stdcall consume_markers(jpeg_decompress_struct* cinfo);

struct jpeg_input_controller {
    int (__stdcall *consume_input)(jpeg_decompress_struct* cinfo);
};

struct jpeg_decompress_struct {
    unsigned char pad0[0x1b8];
    jpeg_input_controller* inputctl;
};

struct jpeg_compress_struct;

struct jpeg_marker_writer {
    unsigned char pad0[0x18];
    void (__stdcall *write_marker_byte)(jpeg_compress_struct* cinfo, int val);
};

struct jpeg_compress_struct {
    unsigned char pad0[0x164];
    jpeg_marker_writer* marker;
};

struct png_info_struct {
    unsigned char raw[0x40];
};

struct png_struct_def {
    unsigned char pad0[0x5c];
    unsigned long flags;
    unsigned char pad1[0x44];
    int zlib_level;
    unsigned char pad2[0x08];
    int zlib_mem_level;
    int zlib_strategy;
    unsigned char pad3[0x68];
    void (__cdecl *output_flush_fn)(png_struct_def*);
    unsigned char pad4[0x48];
    void (__cdecl *read_row_fn)(png_struct_def*, unsigned long, int);
    void (__cdecl *write_row_fn)(png_struct_def*, unsigned long, int);
    unsigned char pad5[0x24];
    unsigned char empty_plte_permitted;
};

void __stdcall png_read_start_row(png_struct_def* png_ptr);

long __stdcall jpeg_mem_init(jpeg_common_struct* cinfo) {
    (void)cinfo;
    return 1000000L;
}

void __stdcall fullsize_upsample(jpeg_decompress_struct* cinfo, jpeg_component_info* compptr, unsigned char** input_data, unsigned char*** output_data_ptr) {
    (void)cinfo;
    (void)compptr;
    *output_data_ptr = input_data;
}

void __stdcall png_info_init(png_info_struct* info_ptr) {
    memset(info_ptr, 0, sizeof(png_info_struct));
}

void __stdcall png_info_destroy(png_struct_def* png_ptr, png_info_struct* info_ptr) {
    (void)png_ptr;
    memset(info_ptr, 0, sizeof(png_info_struct));
}

void __stdcall png_set_write_status_fn(png_struct_def* png_ptr, void (__cdecl *write_row_fn)(png_struct_def*, unsigned long, int)) {
    png_ptr->write_row_fn = write_row_fn;
}

void __stdcall png_set_read_status_fn(png_struct_def* png_ptr, void (__cdecl *read_row_fn)(png_struct_def*, unsigned long, int)) {
    png_ptr->read_row_fn = read_row_fn;
}

long __stdcall jdiv_round_up(long a, long b) {
    return (a + b - 1L) / b;
}

void __stdcall png_start_read_image(png_struct_def* png_ptr) {
    if (!(png_ptr->flags & 0x40)) {
        png_read_start_row(png_ptr);
    }
}

void __stdcall png_set_compression_level(png_struct_def* png_ptr, int level) {
    png_ptr->flags |= 2;
    png_ptr->zlib_level = level;
}

void __stdcall png_set_compression_mem_level(png_struct_def* png_ptr, int mem_level) {
    png_ptr->flags |= 4;
    png_ptr->zlib_mem_level = mem_level;
}

void __stdcall png_set_compression_strategy(png_struct_def* png_ptr, int strategy) {
    png_ptr->flags |= 1;
    png_ptr->zlib_strategy = strategy;
}

void __stdcall png_flush(png_struct_def* png_ptr) {
    if (png_ptr->output_flush_fn != 0) {
        png_ptr->output_flush_fn(png_ptr);
    }
}

void __stdcall png_permit_empty_plte(png_struct_def* png_ptr, int empty_plte_permitted) {
    if (png_ptr != 0) {
        png_ptr->empty_plte_permitted = (unsigned char)empty_plte_permitted;
    }
}

void __stdcall png_save_uint_16(unsigned char* buf, unsigned int i) {
    buf[0] = (unsigned char)((i >> 8) & 0xff);
    buf[1] = (unsigned char)(i & 0xff);
}

} // namespace D3DX
