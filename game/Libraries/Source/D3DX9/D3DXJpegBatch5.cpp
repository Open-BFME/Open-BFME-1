// cl: /O2 /MD /Oa
// Reconstructed D3DX9 vendored libjpeg leaf functions (Batch 5).

extern "C" {
    int __cdecl fclose(void* stream);
    __declspec(noreturn) void __cdecl exit(int code);
    void __stdcall jpeg_mem_term(void* cinfo);
}

namespace D3DX {

struct jpeg_common_struct;
struct backing_store_struct {
    unsigned char pad00[0x0C];
    void* temp_file; // +0x0C
};

struct jpeg_error_mgr {
    void (__stdcall *error_exit)(jpeg_common_struct* cinfo);       // +0x00
    unsigned char pad04[0x04];
    void (__stdcall *output_message)(jpeg_common_struct* cinfo);   // +0x08
    void (__stdcall *format_message)(jpeg_common_struct* cinfo, char* buffer); // +0x0C
};

struct jpeg_memory_mgr {
    void* (__stdcall *alloc_small)(jpeg_common_struct* cinfo, int pool_id, unsigned int sizeofobject); // +0x00
};

struct jpeg_common_struct {
    jpeg_error_mgr* err;   // +0x00
    jpeg_memory_mgr* mem;  // +0x04
};

void __stdcall jpeg_destroy(jpeg_common_struct* cinfo);
void __stdcall free_pool(jpeg_common_struct* cinfo, int pool_id);
void __stdcall jpeg_free_small(jpeg_common_struct* cinfo, void* object, unsigned int sizeofobject);

void __stdcall close_backing_store(jpeg_common_struct* cinfo, backing_store_struct* info) {
    fclose(info->temp_file);
}

void __stdcall error_exit(jpeg_common_struct* cinfo) {
    (*cinfo->err->output_message)(cinfo);
    jpeg_destroy(cinfo);
    exit(1);
}

void __stdcall self_destruct(jpeg_common_struct* cinfo) {
    for (int pool = 1; pool >= 0; pool--) {
        free_pool(cinfo, pool);
    }
    jpeg_free_small(cinfo, cinfo->mem, 0x54);
    cinfo->mem = 0;
    jpeg_mem_term(cinfo);
}

} // namespace D3DX
