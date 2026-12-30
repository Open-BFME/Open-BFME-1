// cl: /O2 /MD
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jutils.obj.
// JPEG sample rows contain bytes. Each coefficient block is 8 x 8 shorts.
#include <string.h>

namespace D3DX {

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

} // namespace D3DX
