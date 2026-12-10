// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// Retail 0x00211890, 74 bytes. The caller's damage source ID selects an
// Object, whose three float fields at +0x14/+0x24/+0x34 are copied to a
// local point before forwarding it. The second caller of the same destination
// proves a float plus three-float-pointer thiscall ABI. The original owner
// name remains unknown, so both methods retain address-derived identities.
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#define __PLACEMENT_VEC_NEW_INLINE
// stlport
#include <vector>
#include <algorithm>
#include "WWMath/matrix3d.h"

struct Rva00211890DamageInfo
{
    unsigned char m_beforeSourceID[8];
    int m_sourceID;
};

struct Rva00211890ObjectView
{
    unsigned char m_before14[0x14]; float m_field14;
    unsigned char m_before24[0x0c]; float m_field24;
    unsigned char m_before34[0x0c]; float m_field34;
};

struct Rva00211890Coord
{
    float x, y, z;
};

struct Rva002115C0Data
{
    char m_prefix[8];
    float m_axis0x, m_axis1x;
    char m_padding10[4];
    float m_basex, m_axis0y, m_axis1y;
    char m_padding20[4];
    float m_basey, m_axis0z, m_axis1z;
    char m_padding30[4];
    float m_basez;

    const Matrix3D *getTransform() const
    {
        return reinterpret_cast<const Matrix3D *>(&m_axis0x);
    }
};

class Rva002115C0Resource
{
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual void slot14();
    virtual float slot18();
};

class Object;
class GameLogic
{
public:
    Object *findObjectByID(int id);
};
extern GameLogic *TheGameLogic;

class Rva00211890Owner
{
public:
    void forwardSourcePosition(float amount, Rva00211890DamageInfo *damage);
    void applyAt(float amount, const Rva00211890Coord *point);

    void *m_vptr;
    void *m_extra04;
    Rva002115C0Data *m_data;
    void *m_object;
    Rva002115C0Resource m_resource;
    char m_toAc[0x98];
    float m_values[4];
};

void Rva00211890Owner::forwardSourcePosition(
    float amount, Rva00211890DamageInfo *damage)
{
    Rva00211890ObjectView *source = reinterpret_cast<Rva00211890ObjectView *>(
        TheGameLogic->findObjectByID(damage->m_sourceID));
    if (source != 0)
    {
        Rva00211890Coord point;
        point.x = source->m_field14;
        point.y = source->m_field24;
        point.z = source->m_field34;
        applyAt(amount, &point);
    }
}

void Rva00211890Owner::applyAt(
    float amount, const Rva00211890Coord *point)
{
    const Rva002115C0Data *data = m_data;
    Matrix3D mtx(*data->getTransform());
    Vector3 dir(
        mtx.Get_X_Translation() - point->x,
        mtx.Get_Y_Translation() - point->y,
        mtx.Get_Z_Translation() - point->z);
    float projections[4];
    projections[0] = Vector3::Dot_Product(-mtx.Get_X_Vector(), dir);
    projections[1] = Vector3::Dot_Product(mtx.Get_Y_Vector(), dir);
    projections[2] = -projections[0];
    projections[3] = -projections[1];

    std::vector<int> sorted;
    for (int i = 0; i < 4; ++i)
    {
        bool inserted = false;
        for (std::vector<int>::iterator where = sorted.begin();
             where != sorted.end(); ++where)
        {
            int orderedIndex = *where;
            if (projections[i] > projections[orderedIndex])
            {
                sorted.insert(where, i);
                inserted = true;
                break;
            }
        }
        if (!inserted)
            sorted.push_back(i);
    }

    float limit = m_resource.slot18() * 0.25f;
    limit *= 0.75f;
    float remaining = amount;
    for (int j = 0; remaining > 0.0f && j < 4; ++j)
    {
        float *current = &m_values[sorted[j]];
        float available = limit - *current;
        float applied = std::min(remaining, available);
        if (applied > 0.0f)
        {
            *current += applied;
            remaining -= applied;
        }
    }
}

// Retail 0x00212610, 285 bytes (RET 8 at +0x11A, INT3 from +0x11D), reached
// through ILT 0x000498D7. Its secondary interface sits 0x10 bytes into the
// object that owns applyAt above; the owning Object pointer is at this-8.
// Open-BFME-2 e2e99959950e Code/GameEngine/Source/GameLogic/Object/Body/
// ActiveBody.cpp gives the statement shapes (ActiveBody::setInitialHealth);
// the BFME 1 name is unproven, so the owner keeps an address-derived name.
// The retail file/line arguments are F:\bfme\...\ActiveBody.cpp lines
// 1156-1158. applyAt's definition must stay visible here: without it the
// jitter vector copy is rescheduled. Evidence:
// targets/game/reverse/identity_evidence/00212610-secondary-health-percent.md
struct Rva00212610Point
{
    float x, y, z;
    Rva00212610Point(const Rva00212610Point &other) { x = other.x; y = other.y; z = other.z; }
    ~Rva00212610Point() {}
};

struct Rva00212610Vector
{
    float x, y, z;
    Rva00212610Vector(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct Rva00212610Object
{
    unsigned char beforePosition[0x38];
    Rva00212610Point position;
};

// Unused virtual slots reserve positions only; their signatures are not claimed.
class Rva00212610Owner
{
public:
    virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
    virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
    virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot80(float value, int zero);

    unsigned char beforeCurrent[4];
    float current;
    float previous;
    float maximum;
    unsigned char beforeInitial[8];
    float initial;
    void operation(float percent, bool mode);
};

extern float GetGameLogicRandomValueReal(float low, float high, char *file, int line);

void Rva00212610Owner::operation(float percent, bool mode)
{
    if (percent > 100.0f)
        maximum = maximum * percent * 0.01f;
    float factor = percent * 0.01f;
    if (mode)
    {
        float target = maximum * (percent * 0.01f);
        previous = current;
        current += target - current;
        Rva00212610Point pos((*(Rva00212610Object **)((char *)this - 8))->position);
        pos.x += GetGameLogicRandomValueReal(-1.0f, 1.0f,
            (char *)"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Body\\ActiveBody.cpp", 1156);
        pos.y += GetGameLogicRandomValueReal(-1.0f, 1.0f,
            (char *)"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Body\\ActiveBody.cpp", 1157);
        pos.z += GetGameLogicRandomValueReal(-1.0f, 1.0f,
            (char *)"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Body\\ActiveBody.cpp", 1158);
        Rva00212610Vector jittered(pos.x, pos.y, pos.z);
        ((Rva00211890Owner *)((char *)this - 0x10))->applyAt(
            (1.0f - percent * 0.01f) * maximum, (const Rva00211890Coord *)&jittered);
    }
    else
    {
        slot80(factor * initial - current, 0);
    }
}
