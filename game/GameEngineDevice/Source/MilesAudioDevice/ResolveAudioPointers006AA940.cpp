// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Source/Common/System /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include <map>
typedef bool Bool;
#include "../../../Libraries/Source/subsystem/SubsystemInterface.h"
#include "snapshot.h"
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*,unsigned long);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void*);
class Guard006AA940 { void *handle; char owned; public:
    Guard006AA940(void *h) { owned=0; handle=h; if(WaitForSingleObject(h,~0u)!=0x102) owned=1; }
    ~Guard006AA940() { if(owned) { ReleaseMutex(handle); owned=0; } }
};
class BfmeEntryCN;
BfmeEntryCN *__cdecl bfmeLookup(void*);
class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};
// Retail passes its eight-byte exception object to the runtime, which owns
// the unwind. The existing data row covers only the throw record's first word.
struct XferErrorStorage
{
    char *text;
    int tag;
};
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;

// Eight-byte pointer/float element as plain data: retail's 305-byte overflow
// at 0x006A3F90 moves elements as block copies, which an _STL::pair base
// (out-of-line _Construct calls) does not reproduce.
struct Pair006AA940 { void *first; float second; };
struct Word006AA940 { int value; };
// The Snapshot vptr is at +8. LoadPostProcess receives that subobject,
// so the mutex at manager +0x95c is addressed as [ecx+0x954].
class MilesAudioManager : public SubsystemInterface, public Snapshot
{
protected:
    virtual void LoadPostProcess( void );

private:
    char pad00c[0x637 - 0x00c];
    bool byte_637;
    char pad638[0x95c - 0x638];
    void *mutex_95c;
    char pad960[0xadc - 0x960];
    _STL::vector<Pair006AA940> vector_adc, vector_ae8;
    _STL::map<int,Word006AA940> tree_af4;
};

void MilesAudioManager::LoadPostProcess( void )
{
    void *handle=mutex_95c; Guard006AA940 guard(handle);
    byte_637=false;
    vector_adc.clear();
    vector_adc.reserve(vector_ae8.size());
    for(Pair006AA940 *p=vector_ae8.begin();p!=vector_ae8.end();++p) {
        Pair006AA940 value; value.second=p->second; value.first=bfmeLookup(p->first);
        if(!value.first) {
            XferErrorStorage error;
            ((XferException *)&error)->XferException::XferException(5, 0);
            _CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
        }
        vector_adc.push_back(value);
    }
    vector_ae8.clear();
    tree_af4.clear();
}


