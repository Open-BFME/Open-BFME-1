// Retail 0x000FB610 / 477 B: versioned vector of 96-byte records.
// Owning class remains unidentified. All typed calls reuse matched contracts.
// Player+0x24 is m_playerIndex per name_oracle.
// Native STLport push_back and nontrivial version construction reproduce the
// retail saved registers and stack lifetimes. The erase specialization reuses
// the separately matched 96-byte-record erase contract; _Construct delegates
// to the matched copy constructor at 0x000F9FF0.
// cl: /DNDEBUG /MD /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringinline /Igame/GameEngine/Source/Common/System
#include "StringInline.h"
#include "../../../../Libraries/Source/xfer/xfer.h"
#include <new>
// stlport
#include <vector>
class Rva000F9CF0 { public: void xfer(Xfer *); };
class Rva000F9FF0 { public: Rva000F9FF0(const Rva000F9FF0 &); };
class Rva000FA610 { public:
    Rva000FA610() throw();
    char body[0x60];
};
struct BfmeVecElem_000FAFF0 { char body[96]; };
struct Rva000FB210Element {
    char body[96];
    Rva000FB210Element(const Rva000FB210Element&);
    ~Rva000FB210Element();
};
extern void j_0002e3bb(void); // -> _Construct 0x000FA390
extern void j_000290a5(void); // -> _M_clear 0x000FAFF0
namespace _STL {
template<> BfmeVecElem_000FAFF0 *vector<BfmeVecElem_000FAFF0>::erase(BfmeVecElem_000FAFF0 *, BfmeVecElem_000FAFF0 *);
template<> inline void _Construct(Rva000FB210Element *p, const Rva000FB210Element &v) {
    new (p) Rva000F9FF0(*(const Rva000F9FF0*)&v);
}
__forceinline void outOfLineConstruct(Rva000FB210Element *p, const Rva000FB210Element &v) {
    ((void (__cdecl *)(Rva000FB210Element *, const Rva000FB210Element &))j_0002e3bb)(p, v);
}
__forceinline Rva000FB210Element *outOfLineCopy(Rva000FB210Element *first,
    Rva000FB210Element *last, Rva000FB210Element *result) {
    if (first != last) {
        do {
            outOfLineConstruct(result, *first);
            ++first;
            ++result;
        } while (first != last);
    }
    return result;
}
__forceinline Rva000FB210Element *outOfLineFill(Rva000FB210Element *result,
    size_t count, const Rva000FB210Element &value) {
    for (; count > 0; --count) {
        outOfLineConstruct(result, value);
        ++result;
    }
    return result;
}
// Same bytes as retail 0x000FB080, which constructs through 0x000FA390 and
// clears through 0x000FAFF0 instead of expanding both.
template<> inline __declspec(noinline) void vector<Rva000FB210Element>::_M_insert_overflow(
    Rva000FB210Element *position, const Rva000FB210Element &value,
    const __false_type &, size_t fillLength, bool atEnd) {
    size_t oldSize = (size_t)(_M_finish - _M_start);
    const size_t &growth = oldSize < fillLength ? fillLength : oldSize;
    size_t length = growth + oldSize;
    Rva000FB210Element *newStart;
    if (length)
        newStart = (Rva000FB210Element *)__node_alloc<true, 0>::allocate(length * sizeof(Rva000FB210Element));
    else
        newStart = 0;
    Rva000FB210Element *newFinish = outOfLineCopy(_M_start, position, newStart);
    if (fillLength == 1) {
        outOfLineConstruct(newFinish, value);
        ++newFinish;
    } else {
        newFinish = outOfLineFill(newFinish, fillLength, value);
    }
    if (!atEnd)
        newFinish = outOfLineCopy(position, _M_finish, newFinish);
    union { void (__cdecl *function)(void); void (vector<Rva000FB210Element>::*member)(); } clearThunk;
    clearThunk.function = j_000290a5;
    (this->*clearThunk.member)();
    _M_finish = newFinish;
    _M_start = newStart;
    _M_end_of_storage._M_data = newStart + length;
}
}
struct RecordVector000FB610 : _STL::vector<Rva000FB210Element> {
    unsigned int size() const { return _STL::vector<Rva000FB210Element>::size(); }
    Rva000FA610 *first() const { return (Rva000FA610*)begin(); }
    Rva000FA610 *last() const { return (Rva000FA610*)end(); }
    void clear() {
        ((_STL::vector<BfmeVecElem_000FAFF0>*)this)->erase((BfmeVecElem_000FAFF0*)begin(),(BfmeVecElem_000FAFF0*)end());
    }
    void append(const Rva000FA610 &v) { push_back(*(const Rva000FB210Element*)&v); }
};
// File-unique view of one record. The members carry no constructor of their own,
// because the retail constructor at 0x000FA570 sets all of them.
struct RecordNarrow_RecordVectorView {
    void *data;
    ~RecordNarrow_RecordVectorView() { ((AsciiString *)this)->~AsciiString(); }
};
struct RecordWide_RecordVectorView {
    void *data;
    ~RecordWide_RecordVectorView() { ((UnicodeString *)this)->~UnicodeString(); }
};
struct RecordTail_RecordVectorView {
    char field00[0x14];
    RecordWide_RecordVectorView field14;
    RecordNarrow_RecordVectorView field18;
};
struct Record_RecordVectorView {
    Record_RecordVectorView() { ((Rva000FA610 *)this)->Rva000FA610::Rva000FA610(); }
    RecordNarrow_RecordVectorView field00;
    char field04[0x40];
    RecordTail_RecordVectorView field44;
};
struct Version000FB610 : Xfer::Version { Version000FB610(unsigned char a,unsigned char b) { data[0]=a; data[1]=b; } };
class Player;
class PlayerList { public: Player *getNthPlayer(int); };
extern PlayerList *ThePlayerList;
class RecordVectorXfer000FB610 { public:
    void xfer(Xfer *xfer);
    int field00;
    RecordVector000FB610 field04;
    Player *field10;
};
void RecordVectorXfer000FB610::xfer(Xfer *xfer) {
    Version000FB610 version(1,1);
    *xfer == version;
    unsigned int count = field04.size();
    *xfer == count;
    if(xfer->IsStoring()) {
        for(Rva000FA610 *it = field04.first(); it != field04.last(); ++it)
            ((Rva000F9CF0*)it)->xfer(xfer);
        int index = field10 ? *(int*)((char*)field10 + 0x24) : -1;
        *xfer == index;
    } else {
        field04.clear();
        for(unsigned int i=0;i<count;++i) {
            Record_RecordVectorView record;
            ((Rva000F9CF0*)&record)->xfer(xfer);
            field04.append((const Rva000FA610 &)record);
        }
        int index;
        *xfer == index;
        if(index != -1) field10 = ThePlayerList->getNthPlayer(index);
        else field10 = 0;
    }
}
