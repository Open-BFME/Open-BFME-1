// Six inline four-float operators in the statically linked d3dx9 region:
// 0x009FAEE9, 0x009FB2CF (constructors), 0x009FAF55 (add), 0x009FAF8E
// (subtract), 0x009FBE45 and 0x009FBF7F (dot products). D3DXVECTOR4,
// D3DXQUATERNION, D3DXPLANE and D3DXCOLOR all compile to these bodies and no
// direct call reaches them, so the owners keep address-derived names, as
// 0x009FB02D does.
// cl: /O1
class Rva009FAEE9Float4
{
public:
    float x, y, z, w;

    Rva009FAEE9Float4(float xx, float yy, float zz, float ww);
};

Rva009FAEE9Float4::Rva009FAEE9Float4(float xx, float yy, float zz, float ww)
{
    x = xx;
    y = yy;
    z = zz;
    w = ww;
}

class Rva009FB2CFFloat4
{
public:
    float x, y, z, w;

    Rva009FB2CFFloat4(float xx, float yy, float zz, float ww);
};

Rva009FB2CFFloat4::Rva009FB2CFFloat4(float xx, float yy, float zz, float ww)
{
    x = xx;
    y = yy;
    z = zz;
    w = ww;
}

// The inlined four-argument constructor makes VC7.1 evaluate every component
// before the first store into the result.
class Rva009FAF55Result
{
public:
    float x, y, z, w;

    __forceinline Rva009FAF55Result(float xx, float yy, float zz, float ww)
    {
        x = xx;
        y = yy;
        z = zz;
        w = ww;
    }
};

class Rva009FAF55Float4
{
public:
    float x, y, z, w;

    Rva009FAF55Result add(const Rva009FAF55Float4 &other) const;
    Rva009FAF55Result subtract(const Rva009FAF55Float4 &other) const;
};

Rva009FAF55Result Rva009FAF55Float4::add(const Rva009FAF55Float4 &other) const
{
    return Rva009FAF55Result(x + other.x, y + other.y, z + other.z, w + other.w);
}

Rva009FAF55Result Rva009FAF55Float4::subtract(const Rva009FAF55Float4 &other) const
{
    return Rva009FAF55Result(x - other.x, y - other.y, z - other.z, w - other.w);
}

float __stdcall rva009FBE45Dot(const Rva009FAF55Float4 *a, const Rva009FAF55Float4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
}

float __stdcall rva009FBF7FDot(const Rva009FAF55Float4 *a, const Rva009FAF55Float4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
}
