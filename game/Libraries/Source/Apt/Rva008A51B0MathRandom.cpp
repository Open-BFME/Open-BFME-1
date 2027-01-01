// Apt Math.random callback at 0x008A51B0.
// Retail converts the RNG word as unsigned and scales it to a float.
class AptValue;
unsigned int __cdecl bfmeNext1221();
class AptFloat { public: static AptFloat *Create(float value); };
AptValue* aptMathRandom(void* self, int argc)
{
    unsigned int randomBits = bfmeNext1221();
    return (AptValue *)AptFloat::Create((float)randomBits * 2.3283064365386962890625e-10f);
}
