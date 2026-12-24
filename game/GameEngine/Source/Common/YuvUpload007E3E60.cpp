// ?upload@YuvUpload007E3E60@@QAEXXZ
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail 0x007E3E60, 1804 bytes: draws the current VP6 video frame into the video
// buffer, with or without the alpha plane, two rows and two pixels at a time.
// Owner: slot 3 of vtable 0x01128DA8, the class landed as Rva007E3C20Vp6Stream;
// the method name is not known, so the address-derived view is kept.
//
// The two conversion loops are written in the method itself. As inlined helpers
// they give the same code except that `this` is reloaded first, not last, after
// the inner loop of the version without alpha.
#include <string.h>
struct PlaneDescriptor007E3E60 {
    int width, height, stride, uvWidth, uvHeight, uvStride;
    unsigned char *y, *u, *v, *allocation;
};
// 0x009A51A0: fills the ten dwords of the plane descriptor.
void Rva009A51A0DecodeFrame(void *, unsigned int *);
#define DecodePlanes009A51A0(context, planes) \
    Rva009A51A0DecodeFrame(context, (unsigned int *)(planes))
void W3DRadarResetLock();
char bfmeUnlock1179();
struct ScopedLock007E3E60 {
    ScopedLock007E3E60() { W3DRadarResetLock(); }
    ~ScopedLock007E3E60() { bfmeUnlock1179(); }
};
// Colour tables filled by 0x007E4D40: alpha, V to red, V to green, U to green,
// U to blue and the clamp table.
extern unsigned int g_Va01307438[256];
extern int g_Va01307838[256];
extern int g_Va01307C38[256];
extern int g_Va01308038[256];
extern int g_Va01308438[256];
extern unsigned int g_Va01308838[1024];
// Prefix agrees with W3DVideoBufferCtorBfme.cpp; retail calls lock at slot 0x10
// and unlock at 0x14. Slots 0..0x0c are not invoked by this body.
class Buffer007E3E60 {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0c();
    virtual void *lock();
    virtual void unlock();
    unsigned int x, y, width, height, textureWidth, textureHeight;
    int pitch;
    float at20;
    int format;
};
class YuvUpload007E3E60 {
public:
    void upload();
    void *vtable;
    int at04, at08, at0c, at10;
    void *at14, *at18;
    int at1c[4];
    Buffer007E3E60 *at2c;
    int at30, at34;
    bool at38;
    int at3c, at40, at44, at48, at4c;
};
#define RGB007E3E60(Y) (((g_Va01308838[(Y) + red] << 8) | g_Va01308838[(Y) + green]) << 8 | g_Va01308838[(Y) + blue])
#define OPAQUE007E3E60(Y) ((((g_Va01308838[(Y) + red] | 0xffffff00U) << 8) | g_Va01308838[(Y) + green]) << 8 | g_Va01308838[(Y) + blue])
void YuvUpload007E3E60::upload()
{
    if (!at2c || !at14 || (at38 && !at18))
        return;
    ScopedLock007E3E60 lock;
    if (at2c->format != 5 && at2c->format != 2)
        return;
    void *bits = at2c->lock();
    if (!bits)
        return;
    int pitch = at2c->pitch;
    if (at38 && at2c->format == 5) {
        PlaneDescriptor007E3E60 frame;
        PlaneDescriptor007E3E60 alpha;
        DecodePlanes009A51A0(at14, &frame);
        DecodePlanes009A51A0(at18, &alpha);
        frame.width = at30; frame.height = at34;
        frame.uvWidth = at30 >> 1; frame.uvHeight = at34 >> 1;
        alpha.width = at30; alpha.height = at34;
        alpha.uvWidth = at30 >> 1; alpha.uvHeight = at34 >> 1;
        unsigned int row[1024];
        unsigned char *y0 = frame.y + (frame.height - 1) * frame.stride;
        unsigned char *y1 = y0 - frame.stride;
        int j;
        unsigned char *u = frame.u + (frame.uvHeight - 1) * frame.uvStride;
        unsigned char *v = frame.v + (frame.uvHeight - 1) * frame.uvStride;
        unsigned char *a0 = alpha.y + (alpha.height - 1) * alpha.stride;
        unsigned char *a1 = a0 - alpha.stride;
        unsigned int *dest = (unsigned int *)bits;
        unsigned char *next = (unsigned char *)bits + pitch;
        unsigned int *temp = row;
        int ystep = -frame.width - 2 * frame.stride;
        int uvstep = -frame.uvWidth - frame.uvStride;
        int astep = -alpha.width - 2 * alpha.stride;
        int dststep = (pitch - 2 * frame.width) * 2;
        for (j = frame.uvHeight - 1; j >= 0; --j) {
            for (int i = frame.uvWidth - 1; i >= 0; --i) {
                int blue = g_Va01308438[*u];
                int green = g_Va01308038[*u] + g_Va01307C38[*v];
                int red = g_Va01307838[*v];
                ++u; ++v;
                *dest++ = RGB007E3E60(*y0) | g_Va01307438[*a0];
                ++y0; ++a0;
                *dest++ = RGB007E3E60(*y0) | g_Va01307438[*a0];
                ++y0; ++a0;
                *temp++ = RGB007E3E60(*y1) | g_Va01307438[*a1];
                ++y1; ++a1;
                *temp++ = RGB007E3E60(*y1) | g_Va01307438[*a1];
                ++y1; ++a1;
            }
            y0 += ystep; y1 += ystep;
            u += uvstep; v += uvstep;
            a0 += astep; a1 += astep;
            dest = (unsigned int *)((unsigned char *)dest + dststep);
            memcpy(next, row, at30 * 4);
            temp = row;
            next += pitch * 2;
        }
    } else {
        PlaneDescriptor007E3E60 frame;
        DecodePlanes009A51A0(at14, &frame);
        frame.width = at30; frame.height = at34;
        frame.uvWidth = at30 >> 1; frame.uvHeight = at34 >> 1;
        unsigned int row[1024];
        unsigned char *y0 = frame.y + (frame.height - 1) * frame.stride;
        unsigned char *y1 = y0 - frame.stride;
        int j;
        unsigned char *u = frame.u + (frame.uvHeight - 1) * frame.uvStride;
        unsigned char *v = frame.v + (frame.uvHeight - 1) * frame.uvStride;
        unsigned int *dest = (unsigned int *)bits;
        unsigned char *next = (unsigned char *)bits + pitch;
        unsigned int *temp = row;
        int ystep = -frame.width - 2 * frame.stride;
        int uvstep = -frame.uvWidth - frame.uvStride;
        int dststep = (pitch - 2 * frame.width) * 2;
        for (j = frame.uvHeight - 1; j >= 0; --j) {
            for (int i = frame.uvWidth - 1; i >= 0; --i) {
                int blue = g_Va01308438[*u];
                int green = g_Va01308038[*u] + g_Va01307C38[*v];
                int red = g_Va01307838[*v];
                ++u; ++v;
                *dest++ = OPAQUE007E3E60(*y0); ++y0;
                *dest++ = OPAQUE007E3E60(*y0); ++y0;
                *temp++ = OPAQUE007E3E60(*y1); ++y1;
                *temp++ = OPAQUE007E3E60(*y1); ++y1;
            }
            y0 += ystep; y1 += ystep;
            u += uvstep; v += uvstep;
            dest = (unsigned int *)((unsigned char *)dest + dststep);
            memcpy(next, row, at30 * 4);
            temp = row;
            next += pitch * 2;
        }
    }
    at2c->unlock();
    at4c = at48;
}
