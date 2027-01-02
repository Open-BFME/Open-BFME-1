# D3DX9 `obj\i386\jdinput.obj` remaining bodies blocked on same-TU `object-symbol=` resolution

## Status

In `game/Libraries/Source/D3DX9/D3DXJpegDecompressInput.cpp` (flags `// cl: /O2 /MD /Ow`),
three of the six remaining `d3dx9.lib` (`obj\i386\jdinput.obj`) functions landed in commit `5032d57ac8`:

- `0x00AA9AD0` (394 B) `D3DX::per_scan_setup` (`static`, ESI register ABI)
- `0x00AA9C60` (158 B) `D3DX::latch_quant_tables` (`static`, EBX register ABI)
- `0x00AA9D00` (58 B)  `D3DX::start_input_pass` (`?start_input_pass@D3DX@@YGXPAUjpeg_decompress_struct@1@@Z$obj\i386\jdinput`, `object-symbol=?start_input_pass@D3DX@@YGXPAUjpeg_decompress_struct@1@@Z`)

The remaining three `obj\i386\jdinput.obj` bodies all compile **100% byte-exact** under `tools/probe.py`
with `/O2 /MD /Ow` (0 non-relocation byte differences):

- `0x00AA98F0` (465 B, 5 relocs) `D3DX::initial_setup` (`static`, ESI register ABI, sole caller `consume_markers`)
- `0x00AA9D40` (183 B, 2 relocs) `D3DX::consume_markers` (`static __stdcall`)
- `0x00AA9E70` (73 B, 4 relocs)  `D3DX::jinit_input_controller` (`__stdcall`)

## Blocker (`false-reject build.py/object-symbol-same-tu`)

Both `obj\i386\jdinput.obj` (`0x00AA9D00`, 58 B) and `obj\i386\jdcoefct.obj` (`0x00AC1E60`, 22 B)
define a file-scoped `static void __stdcall D3DX::start_input_pass(jpeg_decompress_struct*)`,
so both rows in `targets/game/reverse/functions.csv` carry
`object-symbol=?start_input_pass@D3DX@@YGXPAUjpeg_decompress_struct@1@@Z` under
`$obj\i386\jdinput` and `$obj\i386\jdcoefct` row names respectively.

1. `tools/build.py` (`load_symbol_map`, lines 1705-1712) skips any `object-symbol=` shared by more
   than one ledger row (`len(found) == 2`), and `compile_function` does not resolve a same-TU
   `static` call/DIR32 reference against the TU's own matched `object-symbol=` row (`0x00AA9D00`).
2. `consume_markers` (`0x00AA9D40`) calls `start_input_pass` (`0x00AA9D00`, REL32 at `+0xAA`) and
   fails `build.py` with `unresolved call(s): ?start_input_pass@D3DX@@YGXPAUjpeg_decompress_struct@1@@Z`.
3. `jinit_input_controller` (`0x00AA9E70`) stores `inputctl->pub.start_input_pass = start_input_pass`
   (DIR32 at `+0x25` to `0x00EA9D00`), which also relies on `symbol_map` in `unrecorded_dir32_problem`.
4. `initial_setup` (`0x00AA98F0`) verified 4/4 in `build.py` while `consume_markers` was present in
   the TU, but `initial_setup` uses MSVC's internal `ESI` register ABI whose sole caller is
   `consume_markers`, so it cannot be committed without `consume_markers`.
5. A `symbols.csv` pin cannot work around this without violating the gates: `tools/pin_consistency.py`
   (`_judge_pin`) rejects a plain pin at `0x00AA9D00` as `pin-on-other-identity` against the
   `$obj\i386\jdinput` row name, and `tools/abi_view.py` (`Decode`) rejects `abi-view=` targeting
   a `$obj\i386\...` suffix (`sym[i:] not in ("@Z", "Z")`).

Once `tools/build.py` resolves same-TU `static` references to a TU's own matched `object-symbol=`
row (for both REL32 and DIR32), the exact bodies below drop straight into
`game/Libraries/Source/D3DX9/D3DXJpegDecompressInput.cpp` (with `start_input_pass` and
`consume_markers` marked `static`) and land all 721 remaining bytes of `obj\i386\jdinput.obj`.

## Verified byte-exact C++ bodies (probed 2027-01-02, `/O2 /MD /Ow`)

```cpp
static void __stdcall initial_setup(jpeg_decompress_struct* cinfo)
{
    int ci;
    jpeg_component_info* compptr;

    if ((long) cinfo->image_height > (long) JPEG_MAX_DIMENSION ||
        (long) cinfo->image_width > (long) JPEG_MAX_DIMENSION) {
        cinfo->err->msg_code = JERR_IMAGE_TOO_BIG;
        cinfo->err->msg_parm.i[0] = (unsigned int) JPEG_MAX_DIMENSION;
        (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
    }

    if (cinfo->data_precision != BITS_IN_JSAMPLE) {
        cinfo->err->msg_code = JERR_BAD_PRECISION;
        cinfo->err->msg_parm.i[0] = cinfo->data_precision;
        (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
    }

    if (cinfo->num_components > MAX_COMPONENTS) {
        cinfo->err->msg_code = JERR_COMPONENT_COUNT;
        cinfo->err->msg_parm.i[0] = cinfo->num_components;
        cinfo->err->msg_parm.i[1] = MAX_COMPONENTS;
        (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
    }

    cinfo->max_h_samp_factor = 1;
    cinfo->max_v_samp_factor = 1;
    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components;
         ci++, compptr++) {
        if (compptr->h_samp_factor <= 0 || compptr->h_samp_factor > MAX_SAMP_FACTOR ||
            compptr->v_samp_factor <= 0 || compptr->v_samp_factor > MAX_SAMP_FACTOR) {
            cinfo->err->msg_code = JERR_BAD_SAMPLING;
            (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
        }
        cinfo->max_h_samp_factor =
            (cinfo->max_h_samp_factor > compptr->h_samp_factor) ?
            cinfo->max_h_samp_factor : compptr->h_samp_factor;
        cinfo->max_v_samp_factor =
            (cinfo->max_v_samp_factor > compptr->v_samp_factor) ?
            cinfo->max_v_samp_factor : compptr->v_samp_factor;
    }

    cinfo->min_DCT_scaled_size = DCTSIZE;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components;
         ci++, compptr++) {
        compptr->DCT_scaled_size = DCTSIZE;
        compptr->width_in_blocks = (JDIMENSION)
            jdiv_round_up((long) cinfo->image_width * (long) compptr->h_samp_factor,
                          (long) (cinfo->max_h_samp_factor * DCTSIZE));
        compptr->height_in_blocks = (JDIMENSION)
            jdiv_round_up((long) cinfo->image_height * (long) compptr->v_samp_factor,
                          (long) (cinfo->max_v_samp_factor * DCTSIZE));
        compptr->downsampled_width = (JDIMENSION)
            jdiv_round_up((long) cinfo->image_width * (long) compptr->h_samp_factor,
                          (long) cinfo->max_h_samp_factor);
        compptr->downsampled_height = (JDIMENSION)
            jdiv_round_up((long) cinfo->image_height * (long) compptr->v_samp_factor,
                          (long) cinfo->max_v_samp_factor);
        compptr->component_needed = 1;
        compptr->quant_table = 0;
    }

    cinfo->total_iMCU_rows = (JDIMENSION)
        jdiv_round_up((long) cinfo->image_height,
                      (long) (cinfo->max_v_samp_factor * DCTSIZE));

    if (cinfo->comps_in_scan < cinfo->num_components || cinfo->progressive_mode)
        cinfo->inputctl->has_multiple_scans = 1;
    else
        cinfo->inputctl->has_multiple_scans = 0;
}

static int __stdcall consume_markers(jpeg_decompress_struct* cinfo)
{
    my_input_controller* inputctl = (my_input_controller*) cinfo->inputctl;
    int val;

    if (inputctl->pub.eoi_reached)
        return JPEG_REACHED_EOI;

    val = (*cinfo->marker->read_markers)(cinfo);

    switch (val) {
    case JPEG_REACHED_SOS:
        if (inputctl->inheaders) {
            initial_setup(cinfo);
            inputctl->inheaders = 0;
        } else {
            if (!inputctl->pub.has_multiple_scans) {
                cinfo->err->msg_code = JERR_EOI_EXPECTED;
                (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
            }
            start_input_pass(cinfo);
        }
        break;
    case JPEG_REACHED_EOI:
        inputctl->pub.eoi_reached = 1;
        if (inputctl->inheaders) {
            if (cinfo->marker->saw_SOF) {
                cinfo->err->msg_code = JERR_SOF_NO_SOS;
                (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
            }
        } else {
            if (cinfo->output_scan_number > cinfo->input_scan_number)
                cinfo->output_scan_number = cinfo->input_scan_number;
        }
        break;
    case JPEG_SUSPENDED:
        break;
    }

    return val;
}

void __stdcall jinit_input_controller(jpeg_decompress_struct* cinfo)
{
    my_input_controller* inputctl;

    inputctl = (my_input_controller*)
        (*cinfo->mem->alloc_small)((jpeg_common_struct*) cinfo, JPOOL_PERMANENT,
                                   sizeof(my_input_controller));
    cinfo->inputctl = (jpeg_input_controller*) inputctl;
    inputctl->pub.consume_input = consume_markers;
    inputctl->pub.reset_input_controller = reset_input_controller;
    inputctl->pub.start_input_pass = start_input_pass;
    inputctl->pub.finish_input_pass = finish_input_pass;
    inputctl->pub.has_multiple_scans = 0;
    inputctl->pub.eoi_reached = 0;
    inputctl->inheaders = 1;
}
```
