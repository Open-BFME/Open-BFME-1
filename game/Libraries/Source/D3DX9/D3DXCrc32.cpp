// cl: /O1 /MD
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\crc32.obj.
// The same 256 entries are used for bulk bytes and the tail.
extern const unsigned long Rva01158EE8D3DXCrcTable[256];

extern "C" unsigned long __stdcall d3dx_crc32(unsigned long crc, const unsigned char* data, unsigned int count)
{
    if (!data)
        return 0;
    crc = ~crc;
#define UPDATE_CRC() crc = Rva01158EE8D3DXCrcTable[(crc ^ *data++) & 255] ^ (crc >> 8)
    while (count >= 8) {
        UPDATE_CRC(); UPDATE_CRC(); UPDATE_CRC(); UPDATE_CRC();
        UPDATE_CRC(); UPDATE_CRC(); UPDATE_CRC(); UPDATE_CRC();
        count -= 8;
    }
    if (count) {
        do {
            UPDATE_CRC();
        } while (--count);
    }
#undef UPDATE_CRC
    return ~crc;
}
