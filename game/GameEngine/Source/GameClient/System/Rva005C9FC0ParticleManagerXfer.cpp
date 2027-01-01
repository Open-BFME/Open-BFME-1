// cl: /O2 /Ob2  /MD /EHsc /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB
#include <hash_map>
// Particle-manager transfer through the Snapshot receiver at primary +8.
// Evidence: targets/game/reverse/identity_evidence/005c9fc0-particle-manager-xfer.md.
#include "ascii_string.h"
#include "../../../../Libraries/Source/xfer/xfer.h"
// ?isEmpty@?$StringBase@D@@QBE_NXZ absent-from-retail in this TU; native inline accessor.
template<> inline bool StringBase<char>::isEmpty() const { return m_data==0 || m_data->length==0; }
#include "FXParticleSystem/fx_particle_system.h"

class ParticleSystemZA;
ParticleSystemZA *bfmeNullSystemZA();
struct Rva005C9FC0Particle;
#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem
{
public:
	unsigned char m_unreconstructed00[ 0x98 ];
	TrackingPtr<ParticleSystem> *m_firstTrackingPtr;
	TrackingPtr<ParticleSystem> *m_lastTrackingPtr;
};
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class ParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	ParticleSystemHandle( Rva005C9FC0Particle *obj ) : TrackingPtr<FXParticleSystem::ParticleSystem>( (FXParticleSystem::ParticleSystem *)obj ) {}
    // ??CParticleSystemHandle@@QBEPAURva005C9FC0Particle@@XZ absent-from-retail
    Rva005C9FC0Particle *operator->() const { if(!m_obj) return (Rva005C9FC0Particle *)bfmeNullSystemZA(); return (Rva005C9FC0Particle *)m_obj; }
};
struct Rva005C9FC0Particle {
    char bytes00[0x98];
    ParticleSystemHandle *m_firstHandle;
    ParticleSystemHandle *m_lastHandle;
    char bytesA0[0x19c-0xa0];
    FXParticleSystem::ParticleSystemTemplate *value19c;
    char bytes1A0[8];
    bool m_isDestroyed;
    char byte1A9;
    bool m_isSaveable;
    // ?getTemplate@Rva005C9FC0Particle@@QBEPAVParticleSystemTemplate@FXParticleSystem@@XZ absent-from-retail
    FXParticleSystem::ParticleSystemTemplate *getTemplate() const { return value19c; }
    // ?isDestroyed@Rva005C9FC0Particle@@QBE_NXZ absent-from-retail
    bool isDestroyed() const { return m_isDestroyed; }
    // ?isSaveable@Rva005C9FC0Particle@@QBE_NXZ absent-from-retail
    bool isSaveable() const { return m_isSaveable; }
};
// ??0ParticleSystemHandle@@QAE@PAURva005C9FC0Particle@@@Z absent-from-retail
struct Rva005C9FC0ListNode {
    Rva005C9FC0ListNode *next,*previous;
    ParticleSystemHandle value;
};
class ParticleSystemTemplate;
namespace rts { template<class T> struct hash { unsigned int operator()(T value) const; }; }
extern "C" int __cdecl memcmp(const void *, const void *, unsigned int);
#pragma intrinsic(memcmp)
struct CompareBlock005C9FC0 { int refs; unsigned short length, capacity; char data[1]; };
struct CompareFields005C9FC0 { CompareBlock005C9FC0 *m_data; };
// The retail body, 0x0005FEB0: the hash lookup expands it, equal_to calls it.
template <> inline int StringBase<char>::compare(const StringBase<char> &other) const
{
	const CompareFields005C9FC0 *that = (const CompareFields005C9FC0 *)&other;
	const CompareFields005C9FC0 *self = (const CompareFields005C9FC0 *)this;
	const int len = that->m_data ? that->m_data->length : 0;
	const char *data = that->m_data ? &that->m_data->data[0] : "";
	const int myLen = self->m_data ? self->m_data->length : 0;
	const char *myData = self->m_data ? &self->m_data->data[0] : "";
	const int result = memcmp(myData, data, myLen < len ? myLen : len);
	return result != 0 ? result : myLen - len;
}
template<> struct _STL::equal_to<AsciiString>
{
    bool operator()(const AsciiString &left, const AsciiString &right) const
    {
        return ((const StringBase<char> &)left).compare((const StringBase<char> &)right) == 0;
    }
};
typedef _STL::hash_map<AsciiString,ParticleSystemTemplate *,rts::hash<AsciiString>,_STL::equal_to<AsciiString> > Rva005C9FC0TemplateMap;
struct BfmeFormattedText { char *text; int tag; };
class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;
extern "C" void __cdecl __identifier("?Rva0010C2E0@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z")(Xfer *,void *);
namespace FXParticleSystem { class ParticleSystemManager {
public:
    TrackingPtr<ParticleSystem> createParticleSystem(ParticleSystemTemplate *,bool);
    char bytes00[0x9c];
    Rva005C9FC0TemplateMap value9c;
}; }
// ??0Rva005C9FC0Version@@QAE@EE@Z absent-from-retail
struct Rva005C9FC0Version : Xfer::Version { Rva005C9FC0Version(unsigned char minimum,unsigned char current) { data[0]=minimum; data[1]=current; } };
class Rva005C9FC0 {
public:
    void method(Xfer &);
    char bytes00[0x74];
    int value74;
    Rva005C9FC0ListNode *value78;
    unsigned value7c;
    unsigned value80;
    unsigned value84;
    int value88;
    unsigned value8c;
    int value90;
    char value94[16];
};

// ?method@Rva005C9FC0@@QAEXAAVXfer@@@Z
void Rva005C9FC0::method(Xfer &xfer) {
    if(xfer.IsLightCRC()) return;
    Rva005C9FC0Version version(1,2);
    xfer==version;
    __identifier("?Rva0010C2E0@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z")(&xfer,&value74);
    unsigned systemCount=value84;
    xfer==systemCount;
    if(version.data[1]>=2) { xfer==value88; xfer==value90; }
    if(xfer.IsStoring()) {
        for(Rva005C9FC0ListNode *it=value78->next;it!=value78;it=it->next) {
            --systemCount;
            ParticleSystemHandle system(((Rva005C9FC0Particle *)it->value.m_obj));
            if(system->isDestroyed()==true || system->isSaveable()==false) {
                AsciiString mtString="";
                xfer==mtString;
                continue;
            }
            AsciiString systemName=system->getTemplate()->getName();
            xfer==systemName;
            xfer==*(Snapshot *)((Rva005C9FC0Particle *)system.m_obj);
        }
    } else {
        for(unsigned i=0;i<systemCount;++i) {
            AsciiString systemName;
            xfer==systemName;
            if(systemName.isEmpty()) continue;
            FXParticleSystem::ParticleSystemManager *manager=(FXParticleSystem::ParticleSystemManager *)((char *)this-8);
            FXParticleSystem::ParticleSystemTemplate *systemTemplate=0;
            const Rva005C9FC0TemplateMap &table=manager->value9c;
            Rva005C9FC0TemplateMap::const_iterator find=table.find(systemName);
            if(find!=table.end()) systemTemplate=(FXParticleSystem::ParticleSystemTemplate *)find->second;
            if(!systemTemplate) {
                { BfmeFormattedText error; ((XferException *)&error)->XferException::XferException(5,0); _CxxThrowException(&error,&g_guardTargetTypeThrowInfo); }
            }
            TrackingPtr<FXParticleSystem::ParticleSystem> created=manager->createParticleSystem(systemTemplate,false);
            ParticleSystemHandle &system=(ParticleSystemHandle &)created;
            if(!system.m_obj) {
                { BfmeFormattedText error; ((XferException *)&error)->XferException::XferException(5,0); _CxxThrowException(&error,&g_guardTargetTypeThrowInfo); }
            }
            xfer==*(Snapshot *)((Rva005C9FC0Particle *)system.m_obj);
        }
    }
}
