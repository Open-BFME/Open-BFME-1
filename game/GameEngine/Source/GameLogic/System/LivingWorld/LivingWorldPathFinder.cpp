// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#include <vector>
#include "ascii_string.h"
extern "C" void __identifier("?erase@?$vector@UGen_t_00065960_p4cd@@V?$allocator@UGen_t_00065960_p4cd@@@_STL@@@_STL@@QAEPAUGen_t_00065960_p4cd@@PAU3@0@Z")() throw(...);
// The output path is a vector<AsciiString>; retail clears it through ILT
// 0x00024C17, the 76-byte erase(first,last) copy at 0x00065960, not the
// GameAudio copy 0x006FA560 that _STL's own name is ledgered at.  A stand-in
// view names that ILT (the spelling CRCParameterList and the other
// 0x00065960 callers use).
class Rva00065960Names {
public:
    __forceinline void erase(AsciiString *first, AsciiString *last)
    {
        union { void (*symbol)(); void (Rva00065960Names::*member)(AsciiString *, AsciiString *); } call;
        call.symbol = &__identifier("?erase@?$vector@UGen_t_00065960_p4cd@@V?$allocator@UGen_t_00065960_p4cd@@@_STL@@@_STL@@QAEPAUGen_t_00065960_p4cd@@PAU3@0@Z");
        (this->*call.member)(first, last);
    }
    AsciiString *m_start, *m_finish;
};
struct DistanceNode003C5990 { char m_00[0x1c]; float m_1C,m_20,m_24; DistanceNode003C5990 *m_parent; };
class DistanceUpdate003C5990 { public: void update(DistanceNode003C5990 *, int); };
class BfmeObjHC {
public:
    bool bfmeDoHC(void *,void *,void *,int);
    DistanceNode003C5990 *find003C5360(void *,void *);
    void trace003C5C10(DistanceNode003C5990 *,void *);
    char m_00[0xc];
    DistanceNode003C5990 *m_startNode,*m_goalNode;
    std::vector<DistanceNode003C5990 *> m_openList,m_20;
};
bool BfmeObjHC::bfmeDoHC(void *a,void *b,void *out,int flag) {
    m_openList.clear();
    m_20.clear();
    if(out) ((Rva00065960Names*)out)->erase(((Rva00065960Names*)out)->m_start,((Rva00065960Names*)out)->m_finish);
    DistanceNode003C5990 *start=find003C5360(this,a);
    m_startNode=start;
    m_goalNode=find003C5360(this,b);
    if(start && m_goalNode) {
        start->m_1C=0;
        start->m_20=0;
        start->m_24=0;
        m_startNode->m_parent=0;
        m_openList.push_back(m_startNode);
        while(m_openList.size()) {
            DistanceNode003C5990 *current=m_openList[0];
            m_openList.erase(m_openList.begin());
            if(current==m_goalNode) {
                if(out) trace003C5C10(current,out);
                return true;
            }
            ((DistanceUpdate003C5990*)this)->update(current,flag);
            m_20.push_back(current);
        }
    }
    return false;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?find003C5360@BfmeObjHC@@QAEPAUDistanceNode003C5990@@PAX0@Z=?Rva003C5360Find@@YGPAURva003C5360String@@PAURva003C5360Vector@@PAU1@@Z")
#pragma comment(linker, "/alternatename:?trace003C5C10@BfmeObjHC@@QAEXPAUDistanceNode003C5990@@PAX@Z=?bfmeGoIC@@YGXPAUBfmeNodeIC@@PAVBfmeThingIC@@@Z")
#pragma comment(linker, "/alternatename:?update@DistanceUpdate003C5990@@QAEXPAUDistanceNode003C5990@@H@Z=?update@DistanceUpdate003C5990@@QAEXPAUDistanceNode003C5990@@_N@Z")
