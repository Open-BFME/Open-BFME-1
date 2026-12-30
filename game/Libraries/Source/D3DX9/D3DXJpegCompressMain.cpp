// cl: /O2 /MD /Oa
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jcmainct.obj.
namespace D3DX {

struct jpeg_compress_struct;
struct jpeg_common_struct;
enum J_BUF_MODE { JBUF_PASS_THRU, JBUF_SAVE_SOURCE, JBUF_CRANK_DEST, JBUF_SAVE_AND_PASS };

namespace {
enum { DCTSIZE = 8, JPOOL_IMAGE = 1, JERR_BAD_BUFFER_MODE = 4 };

struct MainError {
    void (__stdcall *error_exit)(jpeg_common_struct*);
    unsigned char pad04[0x10];
    int msg_code;
};
struct MainMemory {
    void* (__stdcall *alloc_small)(jpeg_common_struct*, int, unsigned);
    unsigned char pad04[4];
    unsigned char** (__stdcall *alloc_sarray)(jpeg_common_struct*, int, unsigned, unsigned);
};
struct MainComponent {
    unsigned char pad00[0xc];
    int v_samp_factor;
    unsigned char pad10[0xc];
    unsigned width_in_blocks;
    unsigned char pad20[0x34];
};
struct CompressMain {
    void (__stdcall *start_pass)(jpeg_compress_struct*, J_BUF_MODE);
    void (__stdcall *process_data)(jpeg_compress_struct*, unsigned char**, unsigned*, unsigned);
    unsigned cur_iMCU_row;
    unsigned rowgroup_ctr;
    int suspended;
    J_BUF_MODE pass_mode;
    unsigned char** buffer[10];
};
struct Preprocessor {
    unsigned char pad00[4];
    void (__stdcall *pre_process_data)(jpeg_compress_struct*, unsigned char**, unsigned*, unsigned,
                                       unsigned char***, unsigned*, unsigned);
};
struct MainCoefficients {
    unsigned char pad00[4];
    int (__stdcall *compress_data)(jpeg_compress_struct*, unsigned char***);
};
// The controller and the input row counter have storage separate from cinfo.
struct MainState {
    MainError* err;
    MainMemory* mem;
    unsigned char pad08[0x34];
    int num_components;
    unsigned char pad40[4];
    MainComponent* comp_info;
    unsigned char pad48[0x68];
    int raw_data_in;
    unsigned char padb4[0x44];
    unsigned total_iMCU_rows;
    unsigned char padfc[0x5c];
    CompressMain* main;
    Preprocessor* prep;
    MainCoefficients* coef;
};
}

static void __stdcall process_data_simple_main(jpeg_compress_struct* cinfo, unsigned char** input,
                                               unsigned* input_row, unsigned input_rows)
{
    MainState* state = reinterpret_cast<MainState*>(cinfo);
    CompressMain* main = state->main;
    while (main->cur_iMCU_row < state->total_iMCU_rows) {
        if (main->rowgroup_ctr < DCTSIZE) {
            state->prep->pre_process_data(cinfo, input, input_row, input_rows,
                                          main->buffer, &main->rowgroup_ctr, DCTSIZE);
        }
        if (main->rowgroup_ctr != DCTSIZE)
            return;
        // Withhold the last input row until the destination accepts this group.
        if (!state->coef->compress_data(cinfo, main->buffer)) {
            if (!main->suspended) {
                --*input_row;
                main->suspended = 1;
            }
            return;
        }
        if (main->suspended) {
            ++*input_row;
            main->suspended = 0;
        }
        main->rowgroup_ctr = 0;
        ++main->cur_iMCU_row;
    }
}

static void __stdcall start_pass_main(jpeg_compress_struct* cinfo, J_BUF_MODE mode)
{
    MainState* state = reinterpret_cast<MainState*>(cinfo);
    CompressMain* main = state->main;
    if (state->raw_data_in)
        return;
    main->cur_iMCU_row = 0;
    main->rowgroup_ctr = 0;
    main->suspended = 0;
    main->pass_mode = mode;
    if (mode != JBUF_PASS_THRU) {
        state->err->msg_code = JERR_BAD_BUFFER_MODE;
        state->err->error_exit(reinterpret_cast<jpeg_common_struct*>(cinfo));
        return;
    }
    main->process_data = process_data_simple_main;
}

void __stdcall jinit_c_main_controller(jpeg_compress_struct* cinfo, int need_full_buffer)
{
    MainState* state = reinterpret_cast<MainState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    CompressMain* main = static_cast<CompressMain*>(
        state->mem->alloc_small(common, JPOOL_IMAGE, sizeof(CompressMain)));
    state->main = main;
    main->start_pass = start_pass_main;
    if (state->raw_data_in)
        return;
    if (need_full_buffer) {
        state->err->msg_code = JERR_BAD_BUFFER_MODE;
        state->err->error_exit(common);
        return;
    }
    MainComponent* component = state->comp_info;
    for (int ci = 0; ci < state->num_components; ++ci, ++component) {
        main->buffer[ci] = state->mem->alloc_sarray(common, JPOOL_IMAGE,
            component->width_in_blocks * DCTSIZE, component->v_samp_factor * DCTSIZE);
    }
}

} // namespace D3DX
