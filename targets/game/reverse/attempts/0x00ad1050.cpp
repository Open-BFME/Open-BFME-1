// ?jpeg_idct_ifast@D3DX@@YGXPAUjpeg_decompress_struct@1@PAUjpeg_component_info@1@PAFPAPAEI@Z
// partial score=0.9697 date=2026-12-30
// cl: /O2 /MD /Oa
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jidctfst.obj.
namespace D3DX {

struct jpeg_decompress_struct;

struct jpeg_component_info;

// Inverse fast integer DCT. The column pass dequantizes each coefficient.
// The row pass removes the five scale bits and clips through the JPEG table.
void __stdcall jpeg_idct_ifast(jpeg_decompress_struct* cinfo,
                              jpeg_component_info* component,
                              short* coefficients,
                              unsigned char** output, unsigned int column)
{
    short tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    short tmp10, tmp11, tmp12, tmp13;
    short z5, z10, z11, z12, z13;
    short* in;
    short* quant;
    int* work;
    unsigned char* row;
    unsigned char* limit = *reinterpret_cast<unsigned char**>(
        reinterpret_cast<unsigned char*>(cinfo) + 0x148) + 128;
    int count, ac;
    int workspace[64];

    in = coefficients;
    quant = *reinterpret_cast<short**>(
        reinterpret_cast<unsigned char*>(component) + 0x50);
    work = workspace;
    for (count = 8; count > 0; --count) {
        if ((in[8] | in[16] | in[24] | in[32] | in[40] | in[48] | in[56]) == 0) {
            int value = in[0] * quant[0];
            work[0] = value;
            work[8] = value;
            work[16] = value;
            work[24] = value;
            work[32] = value;
            work[40] = value;
            work[48] = value;
            work[56] = value;
            ++in;
            ++quant;
            work += 1;
            continue;
        }

        // Even coefficients.
        tmp0 = in[0] * quant[0];
        tmp1 = in[16] * quant[16];
        tmp2 = in[32] * quant[32];
        tmp3 = in[48] * quant[48];
        tmp10 = tmp0 + tmp2;
        tmp11 = tmp0 - tmp2;
        tmp13 = tmp1 + tmp3;
        tmp12 = (((tmp1 - tmp3) * 362) >> 8) - tmp13;
        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        // Odd coefficients.
        tmp4 = in[8] * quant[8];
        tmp5 = in[24] * quant[24];
        tmp6 = in[40] * quant[40];
        tmp7 = in[56] * quant[56];
        z13 = tmp6 + tmp5;
        z10 = tmp6 - tmp5;
        z11 = tmp4 + tmp7;
        z12 = tmp4 - tmp7;
        tmp7 = z11 + z13;
        tmp11 = (((z11 - z13) * 362) >> 8);
        z5 = (((z10 + z12) * 473) >> 8);
        tmp10 = (((z12) * 277) >> 8) - z5;
        tmp12 = (((z10) * -669) >> 8) + z5;
        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        work[0] = tmp0 + tmp7;
        work[56] = tmp0 - tmp7;
        work[8] = tmp1 + tmp6;
        work[48] = tmp1 - tmp6;
        work[16] = tmp2 + tmp5;
        work[40] = tmp2 - tmp5;
        work[32] = tmp3 + tmp4;
        work[24] = tmp3 - tmp4;
        ++in;
        ++quant;
        work += 1;
    }

// Share butterfly variables while expanding two pairs of rows per iteration.
#define D3DX_IFAST_ROW_PAIR(rowIndex) \
    row = output[(rowIndex)] + column; \
    ac = work[7]; \
    if ((work[6] | work[5] | work[4] | work[3] | work[2] | work[1] | ac) == 0) { \
        unsigned char sample = limit[(work[0] >> 5) & 1023]; \
        row[0] = sample; \
        row[1] = sample; \
        row[2] = sample; \
        row[3] = sample; \
        row[4] = sample; \
        row[5] = sample; \
        row[6] = sample; \
        row[7] = sample; \
    } else { \
        tmp4 = (short)work[4]; \
        tmp10 = (short)work[0] + tmp4; \
        tmp11 = (short)work[0] - tmp4; \
        tmp13 = (short)work[2] + (short)work[6]; \
        tmp12 = ((((short)work[2] - (short)work[6]) * 362) >> 8) - tmp13; \
        tmp0 = tmp10 + tmp13; \
        tmp3 = tmp10 - tmp13; \
        tmp1 = tmp11 + tmp12; \
        tmp2 = tmp11 - tmp12; \
        z13 = (short)work[5] + (short)work[3]; \
        z10 = (short)work[5] - (short)work[3]; \
        z11 = (short)work[1] + (short)work[7]; \
        z12 = (short)work[1] - (short)work[7]; \
        tmp7 = z11 + z13; \
        tmp11 = (((z11 - z13) * 362) >> 8); \
        z5 = (((z10 + z12) * 473) >> 8); \
        tmp10 = (((z12) * 277) >> 8) - z5; \
        tmp12 = (((z10) * -669) >> 8) + z5; \
        tmp6 = tmp12 - tmp7; \
        tmp5 = tmp11 - tmp6; \
        tmp4 = tmp10 + tmp5; \
        row[0] = limit[(((tmp0 + tmp7) >> 5) & 1023)]; \
        row[7] = limit[(((tmp0 - tmp7) >> 5) & 1023)]; \
        row[1] = limit[(((tmp1 + tmp6) >> 5) & 1023)]; \
        row[6] = limit[(((tmp1 - tmp6) >> 5) & 1023)]; \
        row[2] = limit[(((tmp2 + tmp5) >> 5) & 1023)]; \
        row[5] = limit[(((tmp2 - tmp5) >> 5) & 1023)]; \
        row[4] = limit[(((tmp3 + tmp4) >> 5) & 1023)]; \
        row[3] = limit[(((tmp3 - tmp4) >> 5) & 1023)]; \
    } \
    work += 8; \
    row = output[(rowIndex) + 1] + column; \
    ac = work[7]; \
    if ((work[6] | work[5] | work[4] | work[3] | work[2] | work[1] | ac) == 0) { \
        unsigned char sample = limit[(work[0] >> 5) & 1023]; \
        row[0] = sample; \
        row[1] = sample; \
        row[2] = sample; \
        row[3] = sample; \
        row[4] = sample; \
        row[5] = sample; \
        row[6] = sample; \
        row[7] = sample; \
    } else { \
        tmp4 = (short)work[4]; \
        tmp10 = (short)work[0] + tmp4; \
        tmp11 = (short)work[0] - tmp4; \
        tmp13 = (short)work[2] + (short)work[6]; \
        tmp12 = ((((short)work[2] - (short)work[6]) * 362) >> 8) - tmp13; \
        tmp0 = tmp10 + tmp13; \
        tmp3 = tmp10 - tmp13; \
        tmp1 = tmp11 + tmp12; \
        tmp2 = tmp11 - tmp12; \
        tmp5 = (short)work[5]; \
        tmp4 = (short)work[3]; \
        z13 = tmp5 + tmp4; \
        z12 = (short)work[1]; \
        tmp7 = (short)work[7]; \
        z10 = tmp5 - tmp4; \
        z11 = z12 + tmp7; \
        z12 = z12 - tmp7; \
        tmp7 = z11 + z13; \
        tmp11 = (((z11 - z13) * 362) >> 8); \
        z5 = (((z10 + z12) * 473) >> 8); \
        tmp10 = (((z12) * 277) >> 8) - z5; \
        tmp12 = (((z10) * -669) >> 8) + z5; \
        tmp6 = tmp12 - tmp7; \
        tmp5 = tmp11 - tmp6; \
        tmp4 = tmp10 + tmp5; \
        row[0] = limit[(((tmp0 + tmp7) >> 5) & 1023)]; \
        row[7] = limit[(((tmp0 - tmp7) >> 5) & 1023)]; \
        row[1] = limit[(((tmp1 + tmp6) >> 5) & 1023)]; \
        row[6] = limit[(((tmp1 - tmp6) >> 5) & 1023)]; \
        row[2] = limit[(((tmp2 + tmp5) >> 5) & 1023)]; \
        row[5] = limit[(((tmp2 - tmp5) >> 5) & 1023)]; \
        row[4] = limit[(((tmp3 + tmp4) >> 5) & 1023)]; \
        row[3] = limit[(((tmp3 - tmp4) >> 5) & 1023)]; \
    } \
    work += 8;
    work = workspace;
    for (count = 0; count < 8; count += 4) {
        D3DX_IFAST_ROW_PAIR(count)
        D3DX_IFAST_ROW_PAIR(count + 2)
    }
#undef D3DX_IFAST_ROW_PAIR
}

} // namespace D3DX
