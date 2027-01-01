// ?render@Rva005F1370Owner@@UAEHIABVAABoxClass@@PAH@Z
// ButterflyDrawModule particle geometry at 0x005F1370: every visible particle becomes
// two flapping quads (eight corners) in the shared sprite buffers.
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/Wwutil /Igame/Libraries/Source/WWVegas/WWDownload /Igame/Libraries/Source/Compression /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/sweep /Igame/Libraries/Include
#define Matrix4x4 Matrix4

#include "aabox.h"
#include "ascii_string.h"
#include "dx8wrapper.h"
#include "matrix4.h"
#include "sharebuf.h"
#include "texture.h"
#include "vector2.h"
#include "vector3.h"
#include "vector4.h"
#include "../../../../../Libraries/Source/math/MathCoord3D.h"

class Rva005C30A0Owner {
  public:
    float Rva005C30A0() const;
    float Rva005C3120() const;
};
class Rva005C3160Owner {
  public:
    float Rva005C3160() const;
};
class Rva005C3180 {
  public:
    int dispatch() const;
};
class Particle {
  public:
    bool isInvisible();
    unsigned char unknown00[0x10];
    Coord3D vector10;
    Coord3D vector1C;
    unsigned char unknown28[0x14];
    Particle *next3C;
};
class ParticleSystemZA {
  public:
    unsigned char unknown00[8];
    int field08;
    unsigned unknown0C;
    AsciiString name10;
    unsigned char unknown14[0x68];
    int field7C;
    bool field80;
    unsigned char unknown81[0x1F];
    Particle *firstA0;
};
ParticleSystemZA *bfmeNullSystemZA();

class BFMEWaterTrackTextureHandle {
  public:
    TextureBaseClass *texture;
    ~BFMEWaterTrackTextureHandle() {
        if (texture)
            texture->Release_Ref();
    }
    void operator=(const BFMEWaterTrackTextureHandle &that) {
        if (that.texture)
            ++*(unsigned short *)((char *)that.texture + 4);
        if (texture)
            texture->Release_Ref();
        texture = that.texture;
    }
};
BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(char *, int, int);

class Rva0090F8C0Holder {
  public:
    void set(int, RefCountClass *, RefCountClass *, RefCountClass *, RefCountClass *);
};
class Gen0090F680 {
  public:
    void render(unsigned);
    ShareBufferClass<Vector3> *positions;
    ShareBufferClass<Vector4> *colors;
    ShareBufferClass<Vector3> *normals;
    ShareBufferClass<Vector2> *uvs;
    int count;
    BFMEWaterTrackTextureHandle texture;
    ShaderClass shader;
    Vector4 defaultColor;
};
typedef char Rva005F1370_ParticleNext[(offsetof(Particle, next3C) == 0x3C) ? 1 : -1];
typedef char Rva005F1370_SystemFirst[(offsetof(ParticleSystemZA, firstA0) == 0xA0) ? 1 : -1];
typedef char Rva005F1370_RendererLayout[(sizeof(Gen0090F680) == 0x2C) ? 1 : -1];
extern ShareBufferClass<Vector3> *g_vector3Buffer;
extern ShareBufferClass<Vector4> *g_vector4Buffer;
extern Gen0090F680 *TheGen012F6D88;
// Preset shaders without a recorded name. By declaration order in shader.h 24 is
// Additive2D, 28 Alpha2D, 48 ATestSprite and 60 MultiplicativeSprite.
extern ShaderClass g_Va012D6E24, g_Va012D6E28, g_Va012D6E30, g_Va012D6E48;
extern "C" ShaderClass __identifier("?_PresetMultiplicativeSpriteShader@ShaderClass@@2V1@A");
#define g_Va012D6E60 __identifier("?_PresetMultiplicativeSpriteShader@ShaderClass@@2V1@A")

class Rva005F1370Owner {
  public:
    virtual int render(unsigned, const AABoxClass &, int *);
    ParticleSystemZA *system04;
    ParticleSystemZA *system() const { return system04 ? system04 : bfmeNullSystemZA(); }
};

static __forceinline void rotateCorner(const Matrix4 &m, const Vector4 &corner, Vector4 &result) {
    result.X = m[0][0] * corner[0] + m[0][1] * corner[1] + m[0][2] * corner[2] + m[0][3] * corner[3];
    result.Y = m[1][0] * corner[0] + m[1][1] * corner[1] + m[1][2] * corner[2] + m[1][3] * corner[3];
    result.Z = m[2][0] * corner[0] + m[2][1] * corner[1] + m[2][2] * corner[2] + m[2][3] * corner[3];
    result.W = m[3][0] * corner[0] + m[3][1] * corner[1] + m[3][2] * corner[2] + m[3][3] * corner[3];
}
static __forceinline void placeCorner(const Matrix4 &m, const Vector4 &corner, Vector4 &result, Vector3 *base, int index) {
    result.X = m[0].X * corner[0] + m[0].Y * corner[1] + m[0].Z * corner[2] + m[0].W * corner[3];
    result.Y = m[1].X * corner[0] + m[1].Y * corner[1] + m[1].Z * corner[2] + m[1].W * corner[3];
    result.Z = m[2].X * corner[0] + m[2].Y * corner[1] + m[2].Z * corner[2] + m[2].W * corner[3];
    base[index].X = result.X;
    base[index].Y = result.Y;
    base[index].Z = result.Z;
}

int Rva005F1370Owner::render(unsigned info, const AABoxClass &box, int *fieldCount) {
    Vector3 *positions = g_vector3Buffer->Get_Array();
    Vector4 *colors = g_vector4Buffer->Get_Array();
    int count = 0;
    int n = 0;
    const float centerX = box.Center.X, centerY = box.Center.Y, centerZ = box.Center.Z;
    const float extentX = box.Extent.X, extentY = box.Extent.Y, extentZ = box.Extent.Z;
    Matrix4 view;
    DX8Wrapper::Get_Transform(D3DTS_VIEW, view);
    for (Particle *p = system()->firstA0; p; p = p->next3C) {
        if (p->isInvisible())
            continue;
        const Coord3D *position = &p->vector1C;
        float size = ((Rva005C30A0Owner *)p)->Rva005C30A0();
        float angle = ((Rva005C30A0Owner *)p)->Rva005C3120();
        if (WWMath::Fabs(position->x - centerX) > extentX + size)
            continue;
        if (WWMath::Fabs(position->y - centerY) > extentY + size)
            continue;
        if (WWMath::Fabs(position->z - centerZ) > extentZ + size)
            continue;
        *fieldCount += (system()->field7C == 11 && system()->field80);
        float c = WWMath::Cos(angle);
        float height = c * size * 2.0f;
        if (height < -size)
            height = -size;
        float s = WWMath::Sin(angle);
        float spread = s * size * 2.0f;

        Vector4 vertices[8];
        vertices[0].Set(0.0f, size, 0.0f, 1.0f);
        vertices[1].Set(spread, size, height, 1.0f);
        vertices[2].Set(0.0f, -size, 0.0f, 1.0f);
        vertices[3].Set(spread, -size, height, 1.0f);
        vertices[4].Set(0.0f, size, 0.0f, 1.0f);
        vertices[5].Set(-spread, size, height, 1.0f);
        vertices[6].Set(0.0f, -size, 0.0f, 1.0f);
        vertices[7].Set(-spread, -size, height, 1.0f);

        if ((float)fabs(p->vector10.x) > 0.0001f) {
            Matrix4 rotation;
            Vector4 rotated;
            // No cast here: an explicit (float) shifts the instruction order of the block.
            float z = atan2(-p->vector10.y, p->vector10.x) - 1.5707963267948966;
            D3DXMatrixRotationZ((D3DXMATRIX *)&rotation, z);
            {
                Vector4 &corner = vertices[0];
                rotateCorner(rotation, corner, rotated);
                corner = rotated;
            }
            {
                Vector4 &corner = vertices[1];
                rotateCorner(rotation, corner, rotated);
                corner = rotated;
            }
            {
                Vector4 &corner = vertices[2];
                rotateCorner(rotation, corner, rotated);
                corner = rotated;
            }
            {
                Vector4 &corner = vertices[3];
                rotateCorner(rotation, corner, rotated);
                corner = rotated;
            }
            {
                Vector4 &corner = vertices[4];
                rotateCorner(rotation, corner, rotated);
                corner = rotated;
            }
            {
                Vector4 &corner = vertices[5];
                rotateCorner(rotation, corner, rotated);
                corner = rotated;
            }
            {
                Vector4 &corner = vertices[6];
                rotateCorner(rotation, corner, rotated);
                corner = rotated;
            }
            vertices[7] = rotation * vertices[7];
        }

        Vector4 placed;
        const Vector4 offset(position->x, position->y, position->z, 0.0f);
        vertices[0] += offset;
        placeCorner(view, vertices[0], placed, positions + n, 0);
        vertices[1] += offset;
        placeCorner(view, vertices[1], placed, positions + n, 1);
        vertices[2] += offset;
        placeCorner(view, vertices[2], placed, positions + n, 2);
        vertices[3] += offset;
        placeCorner(view, vertices[3], placed, positions + n, 3);
        vertices[4] += offset;
        placeCorner(view, vertices[4], placed, positions + n, 4);
        vertices[5] += offset;
        placeCorner(view, vertices[5], placed, positions + n, 5);
        vertices[6] += offset;
        placeCorner(view, vertices[6], placed, positions + n, 6);
        vertices[7] += offset;
        const Vector4 last = view * vertices[7];
        positions[n + 7].X = last.X;
        positions[n + 7].Y = last.Y;
        positions[n + 7].Z = last.Z;

        const Vector3 *rgb = (const Vector3 *)((Rva005C3180 *)p)->dispatch();
        float alpha = ((Rva005C3160Owner *)p)->Rva005C3160();
        if (rgb) {
            for (int i = 0; i < 8; ++i) {
                colors[n + i].X = rgb->X;
                colors[n + i].Y = rgb->Y;
                colors[n + i].Z = rgb->Z;
                colors[n + i].W = alpha;
            }
        } else {
            for (int i = 0; i < 8; ++i) {
                colors[n + i].X = 0.0f;
                colors[n + i].Y = 0.0f;
                colors[n + i].Z = 0.0f;
                colors[n + i].W = alpha;
            }
        }
        count += 2;
        n += 8;
        if (count >= 512)
            break;
    }
    if (count > 0) {
        BFMEWaterTrackTextureHandle texture = BFMEGetWaterTrackTexture((char *)system()->name10.str(), 0, 0);
        if (TheGen012F6D88) {
            TheGen012F6D88->texture = texture;
            switch (system()->field08) {
            case 1:
                TheGen012F6D88->shader = ShaderClass::_PresetAdditiveSpriteShader;
                break;
            case 2:
                TheGen012F6D88->shader = g_Va012D6E30;
                break;
            case 3:
                TheGen012F6D88->shader = ShaderClass::_PresetAlphaSpriteShader;
                break;
            case 4:
                TheGen012F6D88->shader = g_Va012D6E48;
                break;
            case 5:
                TheGen012F6D88->shader = g_Va012D6E60;
                break;
            case 6:
                TheGen012F6D88->shader = g_Va012D6E24;
                break;
            case 7:
                TheGen012F6D88->shader = g_Va012D6E28;
                break;
            }
            ((Rva0090F8C0Holder *)TheGen012F6D88)->set(count, g_vector3Buffer, g_vector4Buffer, 0, 0);
            TheGen012F6D88->render(info);
        }
    }
    return count;
}
