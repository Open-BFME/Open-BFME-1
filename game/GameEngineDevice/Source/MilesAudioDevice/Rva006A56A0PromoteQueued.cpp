// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/vendor/stlport
// Retail 0x006A56A0, 237 bytes, from MilesAudioManager.cpp.  Takes the last
// playing audio out of one queue, makes it the current one of its group and
// starts or cancels its fade.  The only caller is 0x006A57D0, which first drains
// the queue to the requested level.  No name was recovered, so the function and
// its owner keep the address.
#define _STLP_USE_OWN_NAMESPACE 1
#include <deque>

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *);

class PlayingAudio
{
public:
    virtual ~PlayingAudio();
    void Release_Ref() { if (InterlockedDecrement(&m_refCount) <= 0) delete this; }

    long m_refCount;
    unsigned char pad08[0x20];
    float value28;
    unsigned char pad2c[8];
    unsigned char flag34;
    unsigned char flag35;
};

class PlayingAudioRef
{
public:
    // The reference-counted assignment at 0x00696810; its real name is not known.
    PlayingAudioRef &rva00696810(const PlayingAudioRef &rhs);
    ~PlayingAudioRef() { if (m_ptr) m_ptr->Release_Ref(); }
    PlayingAudio *operator->() const { return m_ptr; }
private:
    PlayingAudio *m_ptr;
};

typedef _STL::deque<PlayingAudioRef> PlayingAudioDeque;

struct OwnerValue
{
    unsigned char pad[0x3c];
    int value3c;
};

class Rva006A56A0
{
public:
    void rva006A56A0(int group, int queue, int mode);
private:
    unsigned char pad000[0x0c];
    OwnerValue *owner;
    unsigned char pad010[0x9c4];
    PlayingAudioDeque cells[3][2];      // +0x9D4
    int map[3];                         // +0xAC4
    PlayingAudioRef current[3];          // +0xAD0
};

void Rva006A56A0::rva006A56A0(int group, int queue, int mode)
{
    if (cells[group][queue].empty())
        return;

    current[group].rva00696810(cells[group][queue].back());
    if (mode == 0) {
        if (current[group]->flag34)
            current[group]->flag34 = 0;
        else
            current[group]->value28 = (float)owner->value3c;
        current[group]->flag35 = 1;
    } else {
        current[group]->flag34 = 0;
        current[group]->flag35 = 0;
        current[group]->value28 = 0;
    }
    cells[group][queue].pop_back();
}
