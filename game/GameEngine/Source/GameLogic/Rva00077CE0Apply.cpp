// ?apply@Rva00077ce0@@QAEXK@Z
// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
// stlport
// Decoded 0x00077CE0; unsigned keys and copied key-pointer value.
// SecuROM post-link marker blocks (push eax / mov eax,0xCFCECDCC /
// mov eax,OFFSET marker / mov eax,0 x2 / pop eax) are a proven codegen
// blocker: the label demotes the function to /Odty-style code and the
// inline candidates reserve the 28-byte frame region (see
// targets/game/reverse/attempt_support/20261106-00077ce0-marker-stream-frame.md).

#include <map>
#include <set>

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

class BfmeTreeYN;
class BfmeTreeYK;
BfmeTreeYN *bfmeTreeYN();
BfmeTreeYK *bfmeTreeYK();

class Rva00077C70Receiver
{
public:
    void method(unsigned long key)
    {
        __asm {
            push eax
            mov eax, 0CFCECDCCh
        rva00077c70Marker:
            mov eax, OFFSET rva00077c70Marker
            mov eax, 0
            mov eax, 0
            mov eax, 0CFCECDCCh
            pop eax
        }
        ((_STL::set<unsigned long> *)bfmeTreeYN())->insert(key);
        __asm {
            push eax
            mov eax, 0CFCECDCCh
            mov eax, OFFSET rva00077c70Marker
            mov eax, 0
            mov eax, 0
            mov eax, 0CECDCCCBh
            pop eax
        }
    }
};
class Rva00077ce0
{
public:
    void apply(unsigned long key);
};

// ?apply@Rva00077ce0@@QAEXK@Z
void Rva00077ce0::apply(unsigned long key)
{
    __asm {
        push eax
        mov eax, 0CFCECDCCh
    rva00077ce0Marker:
        mov eax, OFFSET rva00077ce0Marker
        mov eax, 0
        mov eax, 0
        mov eax, 0CFCECDCCh
        pop eax
    }
    typedef _STL::set<unsigned long> Set;
    typedef _STL::map<unsigned long, ModifierRecord *> Map;
    Set::iterator range1first = ((Set *)bfmeTreeYN())->find(key);
    if (range1first == ((Set *)bfmeTreeYN())->end())
    {
        Map::iterator range2first = ((Map *)bfmeTreeYK())->find(key);
        if (range2first != ((Map *)bfmeTreeYK())->end())
        {
            ModifierRecord *rec;
            {
                Map::value_type range2second(*range2first);
                rec = range2second.second;
            }
            if (rec->processed == 0)
            {
                switch (rec->op)
                {
                case 0: *rec->dest = rec->value; break;
                case 1: *rec->dest = *rec->dest + rec->value; break;
                case 2: *rec->dest = *rec->dest - rec->value; break;
                }
                rec->processed = 1;
            }
            else
            {
                Rva00077C70Receiver().method(key);
            }
        }
    }
    __asm {
        push eax
        mov eax, 0CFCECDCCh
        mov eax, OFFSET rva00077ce0Marker
        mov eax, 0
        mov eax, 0
        mov eax, 0CECDCCCBh
        pop eax
    }
}
