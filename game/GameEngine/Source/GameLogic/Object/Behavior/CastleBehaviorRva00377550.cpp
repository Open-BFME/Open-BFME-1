// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// CastleBehavior's pending step at 0x00377550. The members and the calls into
// matched CastleBehavior bodies prove the owner; the method name is
// address-derived. While pendingA4 is set it looks for the player its data
// names, hands the castle object over and creates that player's extra objects.
#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include <utility>
#include "ascii_string.h"
extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Emits no code. One more use of the loop counter gives it retail's register.
#define KEEP_USE(v) { if (v) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

class Player;
class PlayerList { public: Player *getNthPlayer(int); char pad00[0x10]; int count10; };
extern PlayerList *ThePlayerList;
struct Flags00377550 {
 unsigned bits[10];
 unsigned test(int i) const { return bits[i>>5] & (1u << (i&31)); }
 void set(int i) { bits[i>>5] |= 1u << (i&31); }
};
class Object {
public:
    virtual void unused00(); virtual void unused04(); virtual void unused08(); virtual void unused0c();
    virtual void unused10(); virtual void unused14(); virtual void unused18(); virtual void unused1c();
    virtual void unused20(); virtual void unused24(); virtual void unused28(); virtual void unused2c();
    virtual void unused30(); virtual void unused34(); virtual void unused38(); virtual void unused3c();
    virtual void unused40(); virtual void unused44(); virtual void unused48(); virtual void unused4c();
    virtual void slot50(void *);
    void rva001CA2E0();
    void rva001C15F0();
    void notifyModelConditionChanged();
    char pad04[0x10c]; Flags00377550 flags;
};
class Player { public: char pad00[0x1c]; AsciiString name1c; char pad20[0x210]; void *ptr230; };
typedef _STL::pair<AsciiString,int> StringInt00377550;
struct Data00377550 { char pad00[0x1c]; AsciiString name1c; char pad20[0x34]; _STL::vector<StringInt00377550> entries54; };
class ThingTemplate;
class BfmeThingFactory { public: const ThingTemplate *findTemplate(const AsciiString &); };
class ThingFactory;
extern ThingFactory *TheThingFactory;
// The owners two matched callees were landed under.
class BfmeQ1086 { public: void bfmeGo1086A(); };
class Rva00372FA0Owner { public: int method(const void *, int, bool); };
enum ObjectStatusTypes { Status78 = 78 };
class CastleBehavior {
public:
    bool rva00377550();
    void rva00371ee0(ObjectStatusTypes, bool);
private:
    void unpack(bool);
    void *vtable; Data00377550 *data04; Object *object08; char pad0c[0x98]; bool pendingA4;
};
bool CastleBehavior::rva00377550()
{
    if (pendingA4) {
    Data00377550 *data = data04;
    Object *object = object08;
    for (int i=0; i<ThePlayerList->count10; ++i) {
        Player *player = ThePlayerList->getNthPlayer(i);
        if (player && player->name1c.StringBase<char>::compare(data->name1c)==0) {
            void *value = player->ptr230;
            KEEP_USE(i);
            if (value) {
                object->slot50(value);
                ((BfmeQ1086 *)object)->bfmeGo1086A();
                object->rva001CA2E0();
                object->rva001C15F0();
                unpack(true);
                int count = data->entries54.size();
                for (int j=0; j<count; ++j) {
                    StringInt00377550 entry = data->entries54[j];
                    const ThingTemplate *type=((BfmeThingFactory *)TheThingFactory)->findTemplate(entry.first);
                    if (type) ((Rva00372FA0Owner *)this)->method(type,entry.second,true);
                }
            }
            break;
        }
    }
    pendingA4=false;
    if (!(object->flags.test(207))) {
        object->flags.set(207);
        object->notifyModelConditionChanged();
    }
    rva00371ee0(Status78,false);
    return true;
    }
    return false;
}
