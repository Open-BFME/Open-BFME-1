// cl: /O1 /MD
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\adler32.obj.
// C++ adaptation of zlib 1.1.4 adler32.c (C) 1995-2002 Mark Adler.
// See ../Compression/ZLib/zlib.h for distribution terms.

extern "C" unsigned long __stdcall d3dx_adler32(unsigned long value, const unsigned char* data, unsigned int size)
{
    unsigned long low = value & 0xffff;
    unsigned long high = value >> 16;
    if (!data)
        return 1;

    // Up to 5552 bytes can be accumulated without overflowing either sum.
    while (size > 0) {
        int count = size < 5552 ? size : 5552;
        size -= count;
        while (count >= 16) {
#define ADD_BYTE(i) low += data[i]; high += low
            ADD_BYTE(0);  ADD_BYTE(1);  ADD_BYTE(2);  ADD_BYTE(3);
            ADD_BYTE(4);  ADD_BYTE(5);  ADD_BYTE(6);  ADD_BYTE(7);
            ADD_BYTE(8);  ADD_BYTE(9);  ADD_BYTE(10); ADD_BYTE(11);
            ADD_BYTE(12); ADD_BYTE(13); ADD_BYTE(14); ADD_BYTE(15);
#undef ADD_BYTE
            data += 16;
            count -= 16;
        }
        if (count) {
            do {
                low += *data++;
                high += low;
            } while (--count);
        }
        low %= 65521;
        high %= 65521;
    }
    return (high << 16) | low;
}
