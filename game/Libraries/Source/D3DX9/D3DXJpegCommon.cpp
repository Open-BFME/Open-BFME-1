// cl: /O2 /MD
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jcomapi.obj.
// Partial JPEG layouts for the common API. The table sizes and sent_table
// offsets come from the allocation calls and stores in the two helpers.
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
struct jpeg_error_mgr;
struct jpeg_marker_struct;

// jinit_memory_mgr (RVA 0x00AAA900) installs these three callbacks.
struct jpeg_memory_mgr {
    void* (__stdcall *alloc_small)(jpeg_common_struct* cinfo, int pool_id, unsigned int sizeofobject);
    unsigned char pad04[0x20];
    void (__stdcall *free_pool)(jpeg_common_struct* cinfo, int pool_id);
    void (__stdcall *self_destruct)(jpeg_common_struct* cinfo);
};

struct jpeg_common_struct {
    jpeg_error_mgr* err;
    jpeg_memory_mgr* mem;
    unsigned char pad08[0x08];
    int is_decompressor;
    int global_state;
};

// save_marker (0x00A60CF9) reads the list at +0x134. Only the decompressor
// has this tail, beyond the common fields used by both codecs.
namespace {
struct DecompressPrefix {
    jpeg_common_struct common;
    unsigned char pad18[0x134 - sizeof(jpeg_common_struct)];
    jpeg_marker_struct* marker_list;
};
} // namespace

enum { JPOOL_PERMANENT = 0, JPOOL_IMAGE = 1 };
enum { CSTATE_START = 100, DSTATE_START = 200 };

void __stdcall jpeg_abort(jpeg_common_struct* cinfo)
{
    if (!cinfo->mem)
        return;

    cinfo->mem->free_pool(cinfo, JPOOL_IMAGE);
    if (cinfo->is_decompressor) {
        cinfo->global_state = DSTATE_START;
        reinterpret_cast<DecompressPrefix*>(cinfo)->marker_list = 0;
    } else {
        cinfo->global_state = CSTATE_START;
    }
}

void __stdcall jpeg_destroy(jpeg_common_struct* cinfo)
{
    if (cinfo->mem)
        cinfo->mem->self_destruct(cinfo);
    cinfo->mem = 0;
    cinfo->global_state = 0;
}

JQUANT_TBL* __stdcall jpeg_alloc_quant_table(jpeg_common_struct* cinfo)
{
    JQUANT_TBL* table = static_cast<JQUANT_TBL*>(
        cinfo->mem->alloc_small(cinfo, JPOOL_PERMANENT, sizeof(JQUANT_TBL)));
    table->sent_table = 0;
    return table;
}

JHUFF_TBL* __stdcall jpeg_alloc_huff_table(jpeg_common_struct* cinfo)
{
    JHUFF_TBL* table = static_cast<JHUFF_TBL*>(
        cinfo->mem->alloc_small(cinfo, JPOOL_PERMANENT, sizeof(JHUFF_TBL)));
    table->sent_table = 0;
    return table;
}

} // namespace D3DX
