// cl:
// The editor's coordinate isInitialized() members and the two region constructors.
//
// WorldBuilder default-constructs coordinates to one shared constant (the
// RvaCFE3B8 / RvaCFE3B0 data rows); isInitialized() is true when no member still
// holds it. The game's headers declare none of the four, and they spell Region3D and
// IRegion3D as six loose members, while the constructors here (0x0001B856,
// 0x0001BBB5) call the exported Coord3D / ICoord3D constructor at +0 and at +0xC. So
// this file declares its own views of the classes and leaves the game headers alone.
extern float RvaCFE3B8;
extern int RvaCFE3B0;

struct Coord2DBase {
    bool isInitialized() const;

    float x;
    float y;
};

struct Coord3DBase {
    bool isInitialized() const;

    float x;
    float y;
    float z;
};

class Coord3D : public Coord3DBase {
public:
    Coord3D();
};

struct ICoord2DBase {
    bool isInitialized() const;

    int x;
    int y;
};

struct ICoord3D {
    ICoord3D();
    bool isInitialized() const;

    int x;
    int y;
    int z;
};

struct Region3D {
    Region3D();

    Coord3D minimum;
    Coord3D maximum;
};

struct IRegion3D {
    IRegion3D();

    ICoord3D minimum;
    ICoord3D maximum;
};

bool Coord3DBase::isInitialized() const
{
    return x != RvaCFE3B8 && y != RvaCFE3B8 && z != RvaCFE3B8;
}

bool Coord2DBase::isInitialized() const
{
    return x != RvaCFE3B8 && y != RvaCFE3B8;
}

bool ICoord3D::isInitialized() const
{
    return x != RvaCFE3B0 && y != RvaCFE3B0 && z != RvaCFE3B0;
}

bool ICoord2DBase::isInitialized() const
{
    return x != RvaCFE3B0 && y != RvaCFE3B0;
}

Region3D::Region3D()
{
}

IRegion3D::IRegion3D()
{
}
