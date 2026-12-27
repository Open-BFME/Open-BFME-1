// Open-BFME: field store followed by notification reconstructed from retail RVA 0x001BF2E0.

extern "C" void __identifier("?notifyBehaviorModulesOfValue@Object@@QAEXXZ")() throw(...);

class Rva001BF2E0Source
{
public:
    void setAndNotify(int value);

private:
    unsigned char m_padding[0x370];
    int m_value;
};

void Rva001BF2E0Source::setAndNotify(int value)
{
    m_value = value;
    __identifier("?notifyBehaviorModulesOfValue@Object@@QAEXXZ")();
}
