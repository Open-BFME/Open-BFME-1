// cl: /O1 /MD
// Reconstructed D3DX9 vendored libpng leaf functions (Batch 5).

extern "C" {
    void* __cdecl malloc(unsigned int size);
    void __cdecl free(void* ptr);
}

namespace D3DX {

struct png_struct_def;
void __stdcall png_error(png_struct_def* png_ptr, const char* msg);

void __stdcall png_destroy_struct(void* struct_ptr) {
    if (struct_ptr != 0) {
        free(struct_ptr);
    }
}

void __stdcall png_free(png_struct_def* png_ptr, void* ptr) {
    if (png_ptr == 0 || ptr == 0) {
        return;
    }
    free(ptr);
}

void* __stdcall png_malloc(png_struct_def* png_ptr, unsigned long size) {
    void* ret;
    if (png_ptr == 0 || size == 0) {
        return 0;
    }
    ret = malloc(size);
    if (ret == 0) {
        png_error(png_ptr, "Out of Memory");
    }
    return ret;
}

} // namespace D3DX
