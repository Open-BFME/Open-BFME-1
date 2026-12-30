// cl: /O2 /MD
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jutils.obj.
// JPEG sample rows contain bytes. Each coefficient block is 8 x 8 shorts.
#include <string.h>

namespace D3DX {

long __stdcall jdiv_round_up(long a, long b) {
    return (a + b - 1L) / b;
}

long __stdcall jround_up(long a, long b) {
    a += b - 1L;
    return a - (a % b);
}

void __stdcall jcopy_sample_rows(unsigned char** input, int sourceRow,
                                unsigned char** output, int destRow,
                                int rowCount, unsigned int columns)
{
    input += sourceRow;
    output += destRow;
    while (rowCount > 0)
    {
        memcpy(*output, *input, columns);
        ++input;
        ++output;
        --rowCount;
    }
}

typedef short CoefficientBlock[64];

void __stdcall jcopy_block_row(CoefficientBlock* input, CoefficientBlock* output,
                              unsigned int blockCount)
{
    memcpy(output, input, blockCount * sizeof(CoefficientBlock));
}

void __stdcall jzero_far(void* target, unsigned int bytes)
{
    memset(target, 0, bytes);
}

// Map JPEG zigzag positions to row-major indices in an 8 x 8 block.
// The last 16 entries keep a long run at the final coefficient.
extern const int jpeg_natural_order[80] = {
     0,  1,  8, 16,  9,  2,  3, 10,
    17, 24, 32, 25, 18, 11,  4,  5,
    12, 19, 26, 33, 40, 48, 41, 34,
    27, 20, 13,  6,  7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36,
    29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46,
    53, 60, 61, 54, 47, 55, 62, 63,
    63, 63, 63, 63, 63, 63, 63, 63,
    63, 63, 63, 63, 63, 63, 63, 63
};

} // namespace D3DX
