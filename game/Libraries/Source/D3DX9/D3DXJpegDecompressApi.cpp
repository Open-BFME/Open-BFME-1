// cl: /O2 /MD /Oa
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jdapistd.obj.
namespace D3DX {

struct jpeg_decompress_struct;
struct jpeg_common_struct;
void __stdcall jinit_master_decompress(jpeg_decompress_struct*);

namespace {
enum {
    DSTATE_READY = 202, DSTATE_PRELOAD = 203, DSTATE_PRESCAN = 204,
    DSTATE_SCANNING = 205, DSTATE_RAW_OK = 206, DSTATE_BUFIMAGE = 207,
    DSTATE_BUFPOST = 208
};
enum {
    JERR_BAD_STATE = 20, JERR_BUFFER_SIZE = 23,
    JERR_NOT_COMPILED = 48, JWRN_TOO_MUCH_DATA = 123
};
enum { JPEG_SUSPENDED = 0, JPEG_REACHED_SOS = 1, JPEG_REACHED_EOI = 2,
       JPEG_ROW_COMPLETED = 3 };

struct DecodeErrorManager {
    void (__stdcall *error_exit)(jpeg_common_struct*);
    void (__stdcall *emit_message)(jpeg_common_struct*, int);
    unsigned char pad08[12];
    int msg_code;
    int msg_parm[8];
};
struct DecodeProgressManager {
    void (__stdcall *progress_monitor)(jpeg_common_struct*);
    long pass_counter;
    long pass_limit;
};
struct DecompressionMaster {
    void (__stdcall *prepare_for_output_pass)(jpeg_decompress_struct*);
    void (__stdcall *finish_output_pass)(jpeg_decompress_struct*);
    int is_dummy_pass;
};
struct DecodeMainController {
    unsigned char pad00[4];
    void (__stdcall *process_data)(jpeg_decompress_struct*, unsigned char**, unsigned*, unsigned);
};
struct DecodeCoefficientController {
    unsigned char pad00[12];
    int (__stdcall *decompress_data)(jpeg_decompress_struct*, unsigned char***);
};
struct DecodeInputController {
    int (__stdcall *consume_input)(jpeg_decompress_struct*);
    unsigned char pad04[12];
    int has_multiple_scans;
    int eoi_reached;
};
// The progress and error managers are separate from the decoder state.
struct DecompressState {
    DecodeErrorManager* err;
    unsigned char pad04[4];
    DecodeProgressManager* progress;
    unsigned char pad0c[8];
    int global_state;
    unsigned char pad18[0x28];
    int buffered_image;
    int raw_data_out;
    unsigned char pad48[0x2c];
    unsigned output_height;
    unsigned char pad78[0x14];
    unsigned output_scanline;
    unsigned char pad90[4];
    int input_scan_number;
    unsigned char pad98[4];
    int output_scan_number;
    unsigned char pada0[0x9c];
    int max_v_samp_factor;
    int min_DCT_scaled_size;
    unsigned total_iMCU_rows;
    unsigned char pad148[0x60];
    DecompressionMaster* master;
    DecodeMainController* main;
    DecodeCoefficientController* coef;
    unsigned char pad1b4[4];
    DecodeInputController* inputctl;
};
}

static int __stdcall output_pass_setup(jpeg_decompress_struct* cinfo)
{
    DecompressState* state = reinterpret_cast<DecompressState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    if (state->global_state != DSTATE_PRESCAN) {
        state->master->prepare_for_output_pass(cinfo);
        state->output_scanline = 0;
        state->global_state = DSTATE_PRESCAN;
    }
    // This build lacks the optional two-pass color quantizer.
    while (state->master->is_dummy_pass) {
        state->err->msg_code = JERR_NOT_COMPILED;
        state->err->error_exit(common);
    }
    state->global_state = state->raw_data_out ? DSTATE_RAW_OK : DSTATE_SCANNING;
    return 1;
}

int __stdcall jpeg_start_output(jpeg_decompress_struct* cinfo, int scan_number)
{
    DecompressState* state = reinterpret_cast<DecompressState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    if (state->global_state != DSTATE_BUFIMAGE && state->global_state != DSTATE_PRESCAN) {
        state->err->msg_code = JERR_BAD_STATE;
        state->err->msg_parm[0] = state->global_state;
        state->err->error_exit(common);
    }
    if (scan_number <= 0)
        scan_number = 1;
    if (state->inputctl->eoi_reached && scan_number > state->input_scan_number)
        scan_number = state->input_scan_number;
    state->output_scan_number = scan_number;
    return output_pass_setup(cinfo);
}

unsigned __stdcall jpeg_read_scanlines(jpeg_decompress_struct* cinfo, unsigned char** scanlines,
                                       unsigned max_lines)
{
    DecompressState* state = reinterpret_cast<DecompressState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    if (state->global_state != DSTATE_SCANNING) {
        state->err->msg_code = JERR_BAD_STATE;
        state->err->msg_parm[0] = state->global_state;
        state->err->error_exit(common);
    }
    if (state->output_scanline >= state->output_height) {
        state->err->msg_code = JWRN_TOO_MUCH_DATA;
        state->err->emit_message(common, -1);
        return 0;
    }
    if (state->progress) {
        state->progress->pass_counter = state->output_scanline;
        state->progress->pass_limit = state->output_height;
        state->progress->progress_monitor(common);
    }
    unsigned read = 0;
    state->main->process_data(cinfo, scanlines, &read, max_lines);
    state->output_scanline += read;
    return read;
}

unsigned __stdcall jpeg_read_raw_data(jpeg_decompress_struct* cinfo, unsigned char*** data,
                                      unsigned max_lines)
{
    DecompressState* state = reinterpret_cast<DecompressState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    if (state->global_state != DSTATE_RAW_OK) {
        state->err->msg_code = JERR_BAD_STATE;
        state->err->msg_parm[0] = state->global_state;
        state->err->error_exit(common);
    }
    if (state->output_scanline >= state->output_height) {
        state->err->msg_code = JWRN_TOO_MUCH_DATA;
        state->err->emit_message(common, -1);
        return 0;
    }
    if (state->progress) {
        state->progress->pass_counter = state->output_scanline;
        state->progress->pass_limit = state->output_height;
        state->progress->progress_monitor(common);
    }
    unsigned lines = state->max_v_samp_factor * state->min_DCT_scaled_size;
    if (max_lines < lines) {
        state->err->msg_code = JERR_BUFFER_SIZE;
        state->err->error_exit(common);
    }
    if (!state->coef->decompress_data(cinfo, data))
        return 0;
    state->output_scanline += lines;
    return lines;
}

int __stdcall jpeg_finish_output(jpeg_decompress_struct* cinfo)
{
    DecompressState* state = reinterpret_cast<DecompressState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    if ((state->global_state == DSTATE_SCANNING || state->global_state == DSTATE_RAW_OK)
        && state->buffered_image) {
        state->master->finish_output_pass(cinfo);
        state->global_state = DSTATE_BUFPOST;
    } else if (state->global_state != DSTATE_BUFPOST) {
        state->err->msg_code = JERR_BAD_STATE;
        state->err->msg_parm[0] = state->global_state;
        state->err->error_exit(common);
    }
    while (state->input_scan_number <= state->output_scan_number && !state->inputctl->eoi_reached) {
        if (state->inputctl->consume_input(cinfo) == JPEG_SUSPENDED)
            return 0;
    }
    state->global_state = DSTATE_BUFIMAGE;
    return 1;
}

int __stdcall jpeg_start_decompress(jpeg_decompress_struct* cinfo)
{
    DecompressState* state = reinterpret_cast<DecompressState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    if (state->global_state == DSTATE_READY) {
        jinit_master_decompress(cinfo);
        if (state->buffered_image) {
            state->global_state = DSTATE_BUFIMAGE;
            return 1;
        }
        state->global_state = DSTATE_PRELOAD;
    }
    if (state->global_state == DSTATE_PRELOAD) {
        if (state->inputctl->has_multiple_scans) {
            for (;;) {
                if (state->progress)
                    state->progress->progress_monitor(common);
                int status = state->inputctl->consume_input(cinfo);
                if (status == JPEG_SUSPENDED)
                    return 0;
                if (status == JPEG_REACHED_EOI)
                    break;
                if (state->progress && (status == JPEG_ROW_COMPLETED || status == JPEG_REACHED_SOS)) {
                    if (++state->progress->pass_counter >= state->progress->pass_limit)
                        state->progress->pass_limit += state->total_iMCU_rows;
                }
            }
        }
        state->output_scan_number = state->input_scan_number;
    } else if (state->global_state != DSTATE_PRESCAN) {
        state->err->msg_code = JERR_BAD_STATE;
        state->err->msg_parm[0] = state->global_state;
        state->err->error_exit(common);
    }
    return output_pass_setup(cinfo);
}

} // namespace D3DX
