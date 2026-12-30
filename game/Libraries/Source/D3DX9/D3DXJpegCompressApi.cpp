// cl: /O2 /MD /Oa
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jcapistd.obj.
namespace D3DX {

struct jpeg_compress_struct;
struct jpeg_common_struct;
void __stdcall jpeg_suppress_tables(jpeg_compress_struct*, int);
void __stdcall jinit_compress_master(jpeg_compress_struct*);

namespace {
enum { CSTATE_START = 100, CSTATE_SCANNING = 101, CSTATE_RAW_OK = 102 };
enum { JERR_BAD_STATE = 20, JERR_BUFFER_SIZE = 23, JWRN_TOO_MUCH_DATA = 123 };

struct ErrorManager {
    void (__stdcall *error_exit)(jpeg_common_struct*);
    void (__stdcall *emit_message)(jpeg_common_struct*, int);
    unsigned char pad08[8];
    void (__stdcall *reset_error_mgr)(jpeg_common_struct*);
    int msg_code;
    int msg_parm[8];
};
struct ProgressManager {
    void (__stdcall *progress_monitor)(jpeg_common_struct*);
    long pass_counter;
    long pass_limit;
};
struct DestinationManager {
    unsigned char pad00[8];
    void (__stdcall *init_destination)(jpeg_compress_struct*);
};
struct CompressionMaster {
    void (__stdcall *prepare_for_pass)(jpeg_compress_struct*);
    void (__stdcall *pass_startup)(jpeg_compress_struct*);
    unsigned char pad08[4];
    int call_pass_startup;
};
struct MainController {
    unsigned char pad00[4];
    void (__stdcall *process_data)(jpeg_compress_struct*, unsigned char**, unsigned*, unsigned);
};
struct CoefficientController {
    unsigned char pad00[4];
    int (__stdcall *compress_data)(jpeg_compress_struct*, unsigned char***);
};
// As in the SDK, the managers occupy separate storage from the compressor.
struct CompressState {
    ErrorManager* err;
    unsigned char pad04[4];
    ProgressManager* progress;
    unsigned char pad0c[8];
    int global_state;
    DestinationManager* dest;
    unsigned image_width;
    unsigned image_height;
    unsigned char pad24[0x8c];
    int raw_data_in;
    unsigned char padb4[0x34];
    unsigned next_scanline;
    unsigned char padec[8];
    int max_v_samp_factor;
    unsigned char padf8[0x5c];
    CompressionMaster* master;
    MainController* main;
    unsigned char pad15c[4];
    CoefficientController* coef;
};
}

void __stdcall jpeg_start_compress(jpeg_compress_struct* cinfo, int write_all_tables)
{
    CompressState* state = reinterpret_cast<CompressState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    if (state->global_state != CSTATE_START) {
        state->err->msg_code = JERR_BAD_STATE;
        state->err->msg_parm[0] = state->global_state;
        state->err->error_exit(common);
    }
    if (write_all_tables)
        jpeg_suppress_tables(cinfo, 0);
    state->err->reset_error_mgr(common);
    state->dest->init_destination(cinfo);
    jinit_compress_master(cinfo);
    state->master->prepare_for_pass(cinfo);
    state->next_scanline = 0;
    state->global_state = state->raw_data_in ? CSTATE_RAW_OK : CSTATE_SCANNING;
}

unsigned __stdcall jpeg_write_scanlines(jpeg_compress_struct* cinfo, unsigned char** scanlines,
                                        unsigned num_lines)
{
    CompressState* state = reinterpret_cast<CompressState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    if (state->global_state != CSTATE_SCANNING) {
        state->err->msg_code = JERR_BAD_STATE;
        state->err->msg_parm[0] = state->global_state;
        state->err->error_exit(common);
    }
    if (state->next_scanline >= state->image_height) {
        state->err->msg_code = JWRN_TOO_MUCH_DATA;
        state->err->emit_message(common, -1);
    }
    if (state->progress) {
        state->progress->pass_counter = state->next_scanline;
        state->progress->pass_limit = state->image_height;
        state->progress->progress_monitor(common);
    }
    if (state->master->call_pass_startup)
        state->master->pass_startup(cinfo);

    unsigned remaining = state->image_height - state->next_scanline;
    if (num_lines > remaining)
        num_lines = remaining;
    unsigned written = 0;
    state->main->process_data(cinfo, scanlines, &written, num_lines);
    state->next_scanline += written;
    return written;
}

unsigned __stdcall jpeg_write_raw_data(jpeg_compress_struct* cinfo, unsigned char*** data,
                                       unsigned num_lines)
{
    CompressState* state = reinterpret_cast<CompressState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    if (state->global_state != CSTATE_RAW_OK) {
        state->err->msg_code = JERR_BAD_STATE;
        state->err->msg_parm[0] = state->global_state;
        state->err->error_exit(common);
    }
    if (state->next_scanline >= state->image_height) {
        state->err->msg_code = JWRN_TOO_MUCH_DATA;
        state->err->emit_message(common, -1);
        return 0;
    }
    if (state->progress) {
        state->progress->pass_counter = state->next_scanline;
        state->progress->pass_limit = state->image_height;
        state->progress->progress_monitor(common);
    }
    if (state->master->call_pass_startup)
        state->master->pass_startup(cinfo);

    // The caller must provide one complete row of minimum coded units.
    unsigned lines = state->max_v_samp_factor * 8;
    if (num_lines < lines) {
        state->err->msg_code = JERR_BUFFER_SIZE;
        state->err->error_exit(common);
    }
    if (!state->coef->compress_data(cinfo, data))
        return 0;
    state->next_scanline += lines;
    return lines;
}

} // namespace D3DX
