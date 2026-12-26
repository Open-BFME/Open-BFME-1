// ?helper@Rva006AE610@@AAEXHPAX@Z
// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB
// stlport
// Retail 0x006ADAE0 calls the sound slot lookup at 0x0069D620 through
// ILT 0x0001815B. Both views of the manager use the list at +0x9d0.
// The list erase call is spelled through an identical PlayingAudioRef element
// view so its symbol matches the ledgered 0x0069DBE0 list-erase identity.
#define _STLP_NO_EXCEPTIONS 1
#include <list>
#include <deque>
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
extern "C" __declspec(dllimport) void __stdcall AIL_pause_stream(void*,int);
struct Holder006ADAE0 { char pad0[0x84]; void *busy84; };
struct Event006ADAE0 { char pad0[8]; Holder006ADAE0 *holder8; char padc[0x28-0xc]; int group28; char pad2c[0x64-0x2c]; int inner64; };
class RefCountedThing { public:
 virtual ~RefCountedThing(); long count4; void *stream8; int dwordc,dword10; Event006ADAE0 *event14;
 char pad18[0x10]; float value28; char pad2c[8]; bool flag34,flag35;
 void release() { if(InterlockedDecrement(&count4)<=0) delete this; }
};
class ThingRef { public:
 RefCountedThing *ptr;
 ThingRef(const ThingRef &r):ptr(r.ptr) { if(ptr) InterlockedIncrement(&ptr->count4); }
 ~ThingRef() { if(ptr) ptr->release(); }
 void clear() { if(ptr) { ptr->release(); ptr=0; } }
};
class PlayingAudioRef { public:
 RefCountedThing *ptr;
 PlayingAudioRef(const PlayingAudioRef &r):ptr(r.ptr) { if(ptr) InterlockedIncrement(&ptr->count4); }
 ~PlayingAudioRef() { if(ptr) ptr->release(); }
 void clear() { if(ptr) { ptr->release(); ptr=0; } }
};
struct Clock006ADAE0 { char pad0[0x3c]; int value3c; };
struct Rva0069F740Node;
struct Rva0069F740Ref {
 Rva0069F740Node *m_value;
};
class Rva0069F740Owner {
public:
 Rva0069F740Ref rva0069D620(int group, int inner);

 char m_pad0[0x9d0];
 Rva0069F740Node *m_sentinel;
};

class Rva006AE610 {
 void helper(int,void*);
public:
 char pad0[0xc]; Clock006ADAE0 *clockc; char pad10[0x9d0-0x10]; _STL::list<ThingRef> streams;
 _STL::deque<ThingRef> queues[3][2]; int current[3]; ThingRef refs[3];
};
void Rva006AE610::helper(int index,void *extra) {
 int selected=current[index];
 if(refs[index].ptr) {
  queues[index][refs[index].ptr->event14->inner64].push_back(refs[index]);
  refs[index].clear();
 } else {
  _STL::list<ThingRef>::iterator it;
  {
   // The lookup returns a node, with the sentinel denoting no match.
   Rva0069F740Ref found = reinterpret_cast<Rva0069F740Owner *>(this)->rva0069D620(index, selected);
   it._M_node = reinterpret_cast<_STL::_List_node<ThingRef> *>(found.m_value);
  }
  if(it!=streams.end()) {
   ThingRef ref=*it;
   queues[index][selected].push_back(ref);
   ref.ptr->flag35=false;
   if(!extra) ref.ptr->flag34=true;
   else {
    ref.ptr->flag34=false;
    AIL_pause_stream(ref.ptr->stream8,1);
    ref.ptr->value28=(float)clockc->value3c;
    typedef _STL::list<PlayingAudioRef>::iterator PlayingIter;
    ((_STL::list<PlayingAudioRef> *)&streams)->erase(*(PlayingIter *)&it);
   }
  }
 }
}
