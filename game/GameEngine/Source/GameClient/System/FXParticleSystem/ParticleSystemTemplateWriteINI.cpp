// ?writeINI@ParticleSystemTemplate@FXParticleSystem@@QBEXAAVFile@@I@Z
// score 1.0; code-only EXACT1568/83relocs; canonical extern tables; strict dependency blocked; model=gpt-6.1-sol
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/GameClient/System/FXParticleSystem /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include
// stlport
#define __PLACEMENT_VEC_NEW_INLINE
#include <string>
#include <sstream>
#include "fx_particle_system.h"
class Rva005CCAB0FileView { public: virtual ~Rva005CCAB0FileView(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual int write(const void *, int); };
class U1ByteFlagged { public: bool m_flag; };
class U1Pair { public: char m_pad[4]; float m_x; float m_y; };
class U1Counted { public: char m_pad[4]; unsigned short m_count; };
class U1CountedHolder { public: U1Counted *m_item; };
class U1DwordFlagged { public: void *m_pointer; };
class U1Tail_005C97A0 { public: void broadcast(void *, void *); };
extern const float g_rva01075350;
void u1Call_005C7110(void *, void *, void *, void **);
void u1Do_005C7410(void *, void *, void *, U1ByteFlagged *);
void u1Do_005C71F0(void *, void *, void *, U1CountedHolder *);
void u1Do_005C9030(void *, void *, void *, U1Pair *);
void u1Do_005C90D0(void *, void *, void *, U1DwordFlagged *);
void u4Next005F8AE0(INI *, void *, void *, const void *);
void Rva005EE070WriteIndentedLine(const char *, File *, unsigned int *);
void Rva005EE1D0Finish(File *, unsigned int *);
class Rva005CB9F0StreamText { public: std::string getText(); };
static inline void writeStreamText(File &file, const std::string &text)
{
    reinterpret_cast<Rva005CCAB0FileView &>(file).write(text.data(), text.size());
}
extern const char *const g_rva01110208Names[];
extern const char *const g_rva01110180Names[];
extern const char *const g_rva011101B0Names[];
namespace FXParticleSystem {
void ParticleSystemTemplate::writeINI(File &file, unsigned int flags) const
{
    File *output = &file;
    const AsciiString &name = *(const AsciiString *)((const char *)this + 0x98);
    Rva005EE070WriteIndentedLine((std::string("FXParticleSystem") + ' ' + name.str()).c_str(), output, &flags);
    Rva005EE070WriteIndentedLine("System", output, &flags);
    std::ostringstream stream(std::ios::out);
    unsigned int priority = *(const unsigned int *)((const unsigned char *)this + 0x7c);
    if (priority != 1)
        u1Call_005C7110(
            (void *)&stream, (void *)flags, (void *)"Priority",
            (void **)(g_rva01110208Names + priority));

    U1ByteFlagged *oneShot =
        (U1ByteFlagged *)((unsigned char *)this + 0x04);
    if (oneShot->m_flag)
        u1Do_005C7410(
            (void *)&stream, (void *)flags, (void *)"IsOneShot", oneShot);

    unsigned int shader = *(const unsigned int *)((const unsigned char *)this + 0x08);
    if (shader != 1)
        u1Call_005C7110(
            (void *)&stream, (void *)flags, (void *)"Shader",
            (void **)(g_rva01110180Names + shader));

    unsigned int type = *(const unsigned int *)((const unsigned char *)this + 0x0c);
    if (type != 1)
        u1Call_005C7110(
            (void *)&stream, (void *)flags, (void *)"Type",
            (void **)(g_rva011101B0Names + type));

    u1Do_005C71F0(
            (void *)&stream, (void *)flags, (void *)"ParticleName",
            (U1CountedHolder *)((unsigned char *)this + 0x10));

    U1CountedHolder *slaveSystem =
        (U1CountedHolder *)((unsigned char *)this + 0x68);
    U1Counted *slaveSystemItem = slaveSystem->m_item;
    if (slaveSystemItem != 0 && slaveSystemItem->m_count != 0) {
        u1Do_005C71F0(
            (void *)&stream, (void *)flags, (void *)"SlaveSystem", slaveSystem);

    u4Next005F8AE0(
        (INI *)&stream, (void *)flags, (void *)"SlavePosOffset",
        (const void *)((unsigned char *)this + 0x6c));
    }

    U1CountedHolder *attachedSystem =
        (U1CountedHolder *)((unsigned char *)this + 0x78);
    U1Counted *attachedSystemItem = attachedSystem->m_item;
    if (attachedSystemItem != 0 && attachedSystemItem->m_count != 0)
        u1Do_005C71F0(
            (void *)&stream, (void *)flags, (void *)"PerParticleAttachedSystem", attachedSystem);

    U1Pair *lifetime = (U1Pair *)((unsigned char *)this + 0x14);
    if (lifetime->m_x != g_rva01075350 || lifetime->m_y != g_rva01075350)
        u1Do_005C9030(
            (void *)&stream, (void *)flags, (void *)"Lifetime", lifetime);

    U1DwordFlagged *systemLifetime = (U1DwordFlagged *)((unsigned char *)this + 0x20);
    if (systemLifetime->m_pointer)
        u1Do_005C90D0(
            (void *)&stream, (void *)flags, (void *)"SystemLifetime", systemLifetime);

    U1DwordFlagged *sortLevel = (U1DwordFlagged *)((unsigned char *)this + 0x24);
    if (sortLevel->m_pointer)
        u1Do_005C90D0(
            (void *)&stream, (void *)flags, (void *)"SortLevel", sortLevel);

    U1Pair *size = (U1Pair *)((unsigned char *)this + 0x28);
    if (size->m_x != g_rva01075350 || size->m_y != g_rva01075350)
        u1Do_005C9030(
            (void *)&stream, (void *)flags, (void *)"Size", size);

    U1Pair *startSizeRate = (U1Pair *)((unsigned char *)this + 0x34);
    if (startSizeRate->m_x != g_rva01075350 ||
        startSizeRate->m_y != g_rva01075350)
        u1Do_005C9030(
            (void *)&stream, (void *)flags, (void *)"StartSizeRate", startSizeRate);

    U1Pair *burstDelay = (U1Pair *)((unsigned char *)this + 0x44);
    if (burstDelay->m_x != g_rva01075350 ||
        burstDelay->m_y != g_rva01075350)
        u1Do_005C9030(
            (void *)&stream, (void *)flags, (void *)"BurstDelay", burstDelay);

    U1Pair *burstCount = (U1Pair *)((unsigned char *)this + 0x50);
    if (burstCount->m_x != g_rva01075350 ||
        burstCount->m_y != g_rva01075350)
        u1Do_005C9030(
            (void *)&stream, (void *)flags, (void *)"BurstCount", burstCount);

    U1Pair *initialDelay = (U1Pair *)((unsigned char *)this + 0x5c);
    if (initialDelay->m_x != g_rva01075350 ||
        initialDelay->m_y != g_rva01075350)
        u1Do_005C9030(
            (void *)&stream, (void *)flags, (void *)"InitialDelay", initialDelay);

    U1ByteFlagged *groundAligned =
        (U1ByteFlagged *)((unsigned char *)this + 0x80);
    if (groundAligned->m_flag)
        u1Do_005C7410(
            (void *)&stream, (void *)flags, (void *)"IsGroundAligned", groundAligned);

    U1ByteFlagged *aboveGround =
        (U1ByteFlagged *)((unsigned char *)this + 0x81);
    if (aboveGround->m_flag)
        u1Do_005C7410(
            (void *)&stream, (void *)flags, (void *)"IsEmitAboveGroundOnly", aboveGround);

    U1ByteFlagged *upTowardsEmitter =
        (U1ByteFlagged *)((unsigned char *)this + 0x82);
    if (upTowardsEmitter->m_flag)
        u1Do_005C7410(
            (void *)&stream, (void *)flags, (void *)"IsParticleUpTowardsEmitter", upTowardsEmitter);

    U1ByteFlagged *maximumHeight =
        (U1ByteFlagged *)((unsigned char *)this + 0x83);
    if (maximumHeight->m_flag)
        u1Do_005C7410(
            (void *)&stream, (void *)flags, (void *)"UseMaximumHeight", maximumHeight);

    writeStreamText(file, reinterpret_cast<Rva005CB9F0StreamText *>(&stream)->getText());

    Rva005EE1D0Finish(output, &flags);
    unsigned int flagsValue = flags;

    class ModuleWriter
    {
    public:
        virtual void slot0();
        virtual void slot1();
        virtual void slot2();
        virtual void writeINI(File &file, unsigned int flags) const;
    };

    ModuleWriter *module0 =
        *(ModuleWriter **)((unsigned char *)this + 0xa0);
    if (module0)
        module0->writeINI(file, flagsValue);

    ModuleWriter *module1 =
        *(ModuleWriter **)((unsigned char *)this + 0xa4);
    if (module1)
        module1->writeINI(file, flagsValue);

    ModuleWriter *module2 =
        *(ModuleWriter **)((unsigned char *)this + 0xa8);
    if (module2)
        module2->writeINI(file, flagsValue);

    ((U1Tail_005C97A0 *)((unsigned char *)this + 0xac))->broadcast(
        output, (void *)flagsValue);

    Rva005EE1D0Finish(output, &flags);
}
}
