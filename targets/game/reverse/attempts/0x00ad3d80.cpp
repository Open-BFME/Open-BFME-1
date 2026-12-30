// ?jpeg_fdct_float@D3DX@@YGXPAM@Z
// partial score=0.2527 date=2026-12-30
// cl: /O2 /MD
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jfdctflt.obj.
namespace D3DX {

void __stdcall jpeg_fdct_float(float* data)
{
    float s0, s1, s2, s3, d4, d5, d6, d7, even0, even1, even2, even3, diagonal, lo, middle, hi, common, plus, minus, odd0, odd1, odd2;
    float* p = data;
    unsigned count;
    for (count = 8; count > 0; --count) {
        s0 = p[0] + p[7 * 1];
        d7 = p[0] - p[7 * 1];
        s1 = p[1] + p[6 * 1];
        d6 = p[1] - p[6 * 1];
        s2 = p[2 * 1] + p[5 * 1];
        d5 = p[2 * 1] - p[5 * 1];
        s3 = p[3 * 1] + p[4 * 1];
        d4 = p[3 * 1] - p[4 * 1];

        even0 = s0 + s3;
        even3 = s0 - s3;
        even1 = s1 + s2;
        even2 = s1 - s2;
        p[0] = even0 + even1;
        p[4 * 1] = even0 - even1;
        diagonal = (even2 + even3) * 0.707106781f;
        p[2 * 1] = even3 + diagonal;
        p[6 * 1] = even3 - diagonal;

        odd0 = d4 + d5;
        odd1 = d5 + d6;
        odd2 = d6 + d7;
        common = (odd0 - odd2) * 0.382683433f;
        lo = (odd0) * 0.541196100f + common;
        hi = (odd2) * 1.306562965f + common;
        middle = (odd1) * 0.707106781f;
        plus = d7 + middle;
        minus = d7 - middle;
        p[5 * 1] = minus + lo;
        p[3 * 1] = minus - lo;
        p[1] = plus + hi;
        p[7 * 1] = plus - hi;
        p += 8;
    }

    p = data;
    for (count = 8; count > 0; --count) {
        s0 = p[0] + p[7 * 8];
        d7 = p[0] - p[7 * 8];
        s1 = p[8] + p[6 * 8];
        d6 = p[8] - p[6 * 8];
        s2 = p[2 * 8] + p[5 * 8];
        d5 = p[2 * 8] - p[5 * 8];
        s3 = p[3 * 8] + p[4 * 8];
        d4 = p[3 * 8] - p[4 * 8];

        even0 = s0 + s3;
        even3 = s0 - s3;
        even1 = s1 + s2;
        even2 = s1 - s2;
        p[0] = even0 + even1;
        p[4 * 8] = even0 - even1;
        diagonal = (even2 + even3) * 0.707106781f;
        p[2 * 8] = even3 + diagonal;
        p[6 * 8] = even3 - diagonal;

        odd0 = d4 + d5;
        odd1 = d5 + d6;
        odd2 = d6 + d7;
        common = (odd0 - odd2) * 0.382683433f;
        lo = (odd0) * 0.541196100f + common;
        hi = (odd2) * 1.306562965f + common;
        middle = (odd1) * 0.707106781f;
        plus = d7 + middle;
        minus = d7 - middle;
        p[5 * 8] = minus + lo;
        p[3 * 8] = minus - lo;
        p[8] = plus + hi;
        p[7 * 8] = plus - hi;
        p += 1;
    }
}

} // namespace D3DX
