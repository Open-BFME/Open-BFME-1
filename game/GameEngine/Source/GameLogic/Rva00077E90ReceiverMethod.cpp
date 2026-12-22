// ?method@Rva00077E90Receiver@@QAEXK@Z
// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
// stlport
// Retail 0x00077E90 reads an unsigned key from the word map singleton
// bfmeTreeYM and, on a hit, uses the mapped word to look up a ModifierRecord
// in bfmeTreeYK and clear its processed flag at +0x30.  The two
// marker-bracketed asm blocks are the proven SecuROM codegen blocker: a
// label-referenced marker demotes the function to /Odty codegen under
// /O2 /Ob2 (see targets/game/reverse/attempt_support/20261106-00077ce0-marker-stream-frame.md).

#include <map>

class BfmeTreeYM;
class BfmeTreeYK;
BfmeTreeYM *bfmeTreeYM();
BfmeTreeYK *bfmeTreeYK();

struct ModifierRecord
{
    char pad_00[0x18];
    int op;
    char pad_1c[4];
    int value;
    int *dest;
    char pad_28[8];
    int processed;
};

class Rva00077E90Receiver
{
public:
    void method(unsigned long key);
};

// ?method@Rva00077E90Receiver@@QAEXK@Z
void Rva00077E90Receiver::method(unsigned long key)
{
    typedef _STL::map<unsigned long, unsigned long> WordMap;
    typedef _STL::map<unsigned long, ModifierRecord *> RecordMap;
    WordMap::iterator found = ((WordMap *)bfmeTreeYM())->find(key);
    if (found != ((WordMap *)bfmeTreeYM())->end())
    {
        unsigned long nextKey = found->second;
        __asm {
            push eax
            mov eax, 0CFCECDCCh
        rva00077e90Marker:
            mov eax, OFFSET rva00077e90Marker
            mov eax, 0
            mov eax, 0
            mov eax, 0CFCECDCCh
            pop eax
        }
        RecordMap::iterator recIt = ((RecordMap *)bfmeTreeYK())->find(nextKey);
        if (recIt != ((RecordMap *)bfmeTreeYK())->end())
        {
            RecordMap::value_type recPair(*recIt);
            ModifierRecord *rec = recPair.second;
            rec->processed = 0;
        }
    }
    __asm {
        push eax
        mov eax, 0CFCECDCCh
        mov eax, OFFSET rva00077e90Marker
        mov eax, 0
        mov eax, 0
        mov eax, 0CECDCCCBh
        pop eax
    }
}
