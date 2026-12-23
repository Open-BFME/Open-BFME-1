// cl: /DNDEBUG /MD /EHa /Oy-

extern "C" const void *__identifier("??_7Rva0088FAA0DebugIOInterface@@6B@")[];

class __declspec(novtable) Rva0088FAA0DebugIOInterfaceView
{
protected:
    virtual ~Rva0088FAA0DebugIOInterfaceView(void) { *(const void ***)this = __identifier("??_7Rva0088FAA0DebugIOInterface@@6B@"); }

public:
    Rva0088FAA0DebugIOInterfaceView(void) { *(const void ***)this = __identifier("??_7Rva0088FAA0DebugIOInterface@@6B@"); }
    virtual int Read(char *, int) = 0;
    virtual void Write(int, const char *, const char *) = 0;
    virtual void EmergencyFlush(void) = 0;
    virtual void Execute(void) = 0;
    virtual void Delete(void) = 0;
};

class Rva0088FAA0DebugIOOds : public Rva0088FAA0DebugIOInterfaceView
{
public:
    explicit Rva0088FAA0DebugIOOds(void) {}
    virtual int Read(char *, int) { return 0; }
    virtual void Write(int, const char *, const char *) {}
    virtual void EmergencyFlush(void) {}
    virtual void Execute(void) {}
    virtual void Delete(void) { this->~Rva0088FAA0DebugIOOds(); }
};

Rva0088FAA0DebugIOInterfaceView *Rva0088FAA0Create(void)
{
    return new Rva0088FAA0DebugIOOds();
}
