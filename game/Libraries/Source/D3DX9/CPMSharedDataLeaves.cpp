// cl: /O1 /MD
// Reconstructed leaf methods from d3dx9.lib (Summer 2003 SDK).

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long* lpAddend);

class CPMSharedData
{
public:
    CPMSharedData();
    ~CPMSharedData();
    virtual unsigned long __stdcall AddRef();

private:
    long m_refCount;
    void* m_ptr08;
    void* m_ptr0C;
};

CPMSharedData::CPMSharedData()
    : m_refCount(1)
    , m_ptr08(0)
    , m_ptr0C(0)
{
}

CPMSharedData::~CPMSharedData()
{
    delete m_ptr08;
    delete m_ptr0C;
}

unsigned long __stdcall CPMSharedData::AddRef()
{
    return (unsigned long)InterlockedIncrement(&m_refCount);
}
