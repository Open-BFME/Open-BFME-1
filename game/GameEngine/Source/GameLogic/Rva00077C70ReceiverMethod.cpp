// ?method@Rva00077C70Receiver@@QAEXK@Z
// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
// stlport
// SecuROM post-link marker blocks (push eax / mov eax,0xCFCECDCC /
// mov eax,OFFSET marker / mov eax,0 x2 / pop eax) are a proven codegen
// blocker: the label demotes the function to /Odty-style code.

#include <set>

class BfmeTreeYN;
BfmeTreeYN *bfmeTreeYN();

class Rva00077C70Receiver
{
public:
    void method(unsigned long key);
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in Rva00077CE0Apply.cpp.
inline __declspec(noinline) void Rva00077C70Receiver::method(unsigned long key)
{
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
}

// ?forceRva00077C70ReceiverMethod@@YAPAXXZ absent-from-retail
void *forceRva00077C70ReceiverMethod()
{
	void (Rva00077C70Receiver::*function)(unsigned long key) = &Rva00077C70Receiver::method;
	return *(void **)&function;
}
