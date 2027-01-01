// cl: /DNDEBUG /MD /EHsc
// RVA 0x008A60D0: wrap the signed result of callback slot 0x013378BC as a float.
class AptValue;
int (__cdecl *Rva013378BC)(void *, int);
class AptFloat { public: static AptFloat *Create(float value); };

AptValue *aptCallbackFloat008A60D0()
{
    float value = (float)Rva013378BC(0, 3);
    return (AptValue *)AptFloat::Create(value);
}
