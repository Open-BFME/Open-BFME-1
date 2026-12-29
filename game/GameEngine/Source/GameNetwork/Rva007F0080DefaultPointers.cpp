// The defaults are the shared pooled operator new/delete bodies 0x007EFFE0 and
// 0x007EFFF0, the same pair Rva007F00B0AllocatorInit.cpp installs.
class DynamicAudioEventRTS
{
public:
    enum DynamicAudioEventRTSMagicEnum { DYNAMIC_AUDIO_EVENT_RTS_GLUE_NOT_IMPLEMENTED = 0 };
    void *operator new(unsigned int size, DynamicAudioEventRTSMagicEnum magic);
    void operator delete(void *p, DynamicAudioEventRTSMagicEnum magic);
};

extern void *g_0112A5C4[];

// Former ??_7Rva007F0080Owner@@6B@: table is recorded data row ?g_0112A5C4@@3PAPAXA at VA 0x0112A5C4.
class Rva007F0080Owner
{
public:
    Rva007F0080Owner(void *first, void *second);
private:
    void *m_vtable;
    void *m_first;
    void *m_second;
};

Rva007F0080Owner::Rva007F0080Owner(void *first, void *second)
{
    m_vtable = g_0112A5C4;
    m_first = first ? first : (void *)&DynamicAudioEventRTS::operator new;
    m_second = second ? second : (void *)&DynamicAudioEventRTS::operator delete;
}
