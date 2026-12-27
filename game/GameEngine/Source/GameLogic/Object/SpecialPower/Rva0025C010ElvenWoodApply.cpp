// Full266B 25C7C0..25C8CA. File identity from shipped random-site filename;
// exact member name remains unresolved. The caller passes this unchanged to
// 25C010 through ILT28C5E with a location pointer and an AsciiString reference.
// That full382B callee returns a created object pointer or null and ends RET8.
// Indexed vector access preserves retail's extent reload and x87 accumulation;
// hoisting a separate entries pointer changes both the loop and register layout.
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/stringbaseascii /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include
// stlport
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include "Common/AsciiString.h"
#include "Lib/BaseType.h"
#include "Common/BitFlags.h"
#include "matrix3d.h"
class Object;
extern "C" unsigned int __cdecl strlen(const char *);
#pragma intrinsic(strlen)
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }
template<> inline bool StringBase<char>::isEmpty() const {
    return m_data==0 || m_data->length==0;
}
template<> inline const char *StringBase<char>::str() const {
    return m_data ? m_data->data : "";
}
template<> inline void StringBase<char>::set(const char *s) {
    set(s,s ? strlen(s) : 0);
}
extern int GetGameLogicRandomValue(int,int,const char *,int);
struct Rva0025C7C0Entry { AsciiString name; float weight; };
struct Rva0025C7C0Data {
    char prefix[0x210];
    _STL::vector<Rva0025C7C0Entry> choices;
};
class Rva0025C7C0Location;
class Rva0025C7C0Owner {
public:
    void chooseAt0025C7C0(Rva0025C7C0Location *);
    void *applyAt0025C010(Rva0025C7C0Location *,const AsciiString &);
    void *vtable;
    Rva0025C7C0Data *data;
    Object *owner;
};
class Team;
class ThingTemplate {
public:
    char prefix[0xD0];
    unsigned int wordD0, wordD4;
    char gapD8[0x2E8];
    float m_assetScale;
};
class Object {
public:
#define OBJECT_SLOT(N) virtual void slot##N();
    OBJECT_SLOT(00) OBJECT_SLOT(01) OBJECT_SLOT(02) OBJECT_SLOT(03)
    OBJECT_SLOT(04) OBJECT_SLOT(05) OBJECT_SLOT(06) OBJECT_SLOT(07)
    OBJECT_SLOT(08) OBJECT_SLOT(09) OBJECT_SLOT(10) OBJECT_SLOT(11)
    OBJECT_SLOT(12) OBJECT_SLOT(13) OBJECT_SLOT(14) OBJECT_SLOT(15)
    OBJECT_SLOT(16) OBJECT_SLOT(17) OBJECT_SLOT(18) OBJECT_SLOT(19)
#undef OBJECT_SLOT
    virtual void slot50(Team *);
    void setPosition(const Coord3D *);
    char prefix4[0x238];
    Team *m_team;
};
class ThingFactory {
public:
    ThingTemplate *findTemplate(const AsciiString &);
    Object *newObject(const ThingTemplate *,Team *,const BitFlags<86> &,unsigned int);
};
extern ThingFactory *TheThingFactory;
class TerrainLogic {
public:
    void placeAt001AD080(const ThingTemplate *,const Coord3D *,const Matrix3D *,float);
    void placeAt001A7A90(const ThingTemplate *,const Coord3D *,const Matrix3D *,float);
    void placeAt001A34C0(const ThingTemplate *,const Coord3D *,const Matrix3D *,float);
};
extern TerrainLogic *TheTerrainLogic;
void j_00028560();
void j_0004494a();
void j_0003a1a7();
void j_000364ad();
extern "C" void __identifier("?Rva001A7A90AddShrub@@YGXPBVThingTemplate@@PBUCoord3D@@MM@Z")() throw(...);
void j_00037f83();
struct Rva0025C010Pos { void setPosition(const Coord3D *); };
typedef char Rva0025C010PtrOk[
 (sizeof(ThingTemplate *(ThingFactory::*)(const AsciiString &))==4 &&
  sizeof(void (Rva0025C010Pos::*)(const Coord3D *))==4 &&
  sizeof(void (TerrainLogic::*)(const ThingTemplate *,const Coord3D *,const Matrix3D *,float))==4) ? 1 : -1];
extern "C" void _ReadWriteBarrier();
extern "C" void _WriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#pragma intrinsic(_WriteBarrier)
// ?applyAt0025C010@Rva0025C7C0Owner@@QAEPAXPAVRva0025C7C0Location@@ABVAsciiString@@@Z
void *Rva0025C7C0Owner::applyAt0025C010(Rva0025C7C0Location *location,const AsciiString &name)
{
    union { void (*raw)(); ThingTemplate *(ThingFactory::*fn)(const AsciiString &); } findCall;
    findCall.raw=j_00028560;
    ThingTemplate *thingTemplate=(TheThingFactory->*findCall.fn)(name);
    if (thingTemplate) {
        if (!(thingTemplate->wordD4&8) && !(thingTemplate->wordD0&0x60000000)) {
            BitFlags<86> status;
            union { void (*raw)(); Object *(ThingFactory::*fn)(const ThingTemplate *,Team *,const BitFlags<86> &,unsigned); } newCall;
            newCall.raw=j_0004494a;
            Object *object=(TheThingFactory->*newCall.fn)(thingTemplate,0,status,0);
            if (object) {
                object->slot50(owner->m_team);
                union { void (*raw)(); void (Rva0025C010Pos::*fn)(const Coord3D *); } posCall;
                posCall.raw=j_0003a1a7;
                ((Rva0025C010Pos *)object->*posCall.fn)(reinterpret_cast<const Coord3D *>(location));
                return object;
            }
        } else {
            Matrix3D matrix(true);
            float extra=thingTemplate->m_assetScale;
            _ReadWriteBarrier();
            union { void (*raw)(); void (TerrainLogic::*fn)(const ThingTemplate *,const Coord3D *,const Matrix3D *,float); } place;
            if (thingTemplate->wordD0&0x20000000) {
                place.raw=j_000364ad;
                (TheTerrainLogic->*place.fn)(thingTemplate,reinterpret_cast<const Coord3D *>(location),&matrix,extra);
            } else if (thingTemplate->wordD0&0x40000000) {
                place.raw=__identifier("?Rva001A7A90AddShrub@@YGXPBVThingTemplate@@PBUCoord3D@@MM@Z");
                (TheTerrainLogic->*place.fn)(thingTemplate,reinterpret_cast<const Coord3D *>(location),&matrix,extra);
            } else {
                place.raw=j_00037f83;
                (TheTerrainLogic->*place.fn)(thingTemplate,reinterpret_cast<const Coord3D *>(location),&matrix,extra);
            }
        }
        return 0;
    }
    return 0;
}
