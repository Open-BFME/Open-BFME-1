// cl: /O1 /MD /Oi
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\infutil.obj.
// C++ adaptation of zlib 1.1.4 infutil.c (C) 1995-2002 Mark Adler.
// See ../Compression/ZLib/zlib.h for distribution terms.

#include <string.h>

// The block and code readers in the SDK archive share this table with
// the flush routine's object. Entry n is the mask for n low bits.
extern "C" {
unsigned int d3dx_inflate_mask[17] = {
    0, 1, 3, 7, 15, 31, 63, 127, 255,
    511, 1023, 2047, 4095, 8191, 16383, 32767, 65535
};
}

namespace {
struct InflateWindow {
    unsigned char pad00[0x28];
    unsigned char* window;
    unsigned char* end;
    unsigned char* read;
    unsigned char* write;
    unsigned long (__stdcall *checkfn)(unsigned long, const unsigned char*, unsigned int);
    unsigned long check;
};
struct Stream {
    unsigned char pad00[0x0c];
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    unsigned char pad18[0x18];
    unsigned long adler;
};
}

extern "C" int __stdcall d3dx_inflate_flush(InflateWindow* s, Stream* z, int status)
{
    unsigned int n;
    unsigned char* dst = z->next_out;
    unsigned char* src = s->read;

    n = (src <= s->write ? s->write : s->end) - src;
    if (n > z->avail_out)
        n = z->avail_out;
    if (n && status == -5)
        status = 0;
    z->avail_out -= n;
    z->total_out += n;
    if (s->checkfn)
        z->adler = s->check = s->checkfn(s->check, src, n);
    memcpy(dst, src, n);
    dst += n;
    src += n;

    if (src == s->end) {
        src = s->window;
        if (s->write == s->end)
            s->write = s->window;
        n = s->write - src;
        if (n > z->avail_out)
            n = z->avail_out;
        if (n && status == -5)
            status = 0;
        z->avail_out -= n;
        z->total_out += n;
        if (s->checkfn)
            z->adler = s->check = s->checkfn(s->check, src, n);
        memcpy(dst, src, n);
        dst += n;
        src += n;
    }

    z->next_out = dst;
    s->read = src;
    return status;
}
