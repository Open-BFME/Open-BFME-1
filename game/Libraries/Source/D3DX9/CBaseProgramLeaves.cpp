// cl: /O1 /MD /GX- /Ob0
// Reconstructed leaf methods from d3dx9.lib (Summer 2003 SDK).

namespace D3DXShader
{
class CPool
{
public:
    CPool();
    ~CPool();
    long Initialize(const char* name, unsigned long usage, unsigned int count, unsigned int size);
    long Initialize(CPool* other);

    unsigned char m_pad[0x34];
};

class CArgument
{
public:
    static void* __stdcall operator new(unsigned int size);
    static void __stdcall operator delete(void* ptr);
    CArgument();
    ~CArgument();
    long Initialize(unsigned int a, unsigned int b, unsigned int c, double d);
    long Initialize(CArgument* other);

    unsigned char m_pad[0x78];
};

class CInstruction
{
public:
    static void* __stdcall operator new(unsigned int size);
    static void __stdcall operator delete(void* ptr);
    CInstruction();
    ~CInstruction();
    long Initialize(unsigned long opcode, unsigned int a, unsigned int b, int c);
    long Initialize(CInstruction* other);

    unsigned char m_pad[0x74];
};

class CBaseProgram
{
public:
    CBaseProgram();
    virtual ~CBaseProgram();

    CPool* GetPool(unsigned int index);
    CArgument* GetArgument(unsigned int index);
    CInstruction* GetInstruction(unsigned int index);

    unsigned int AddPool(CPool* pool);
    unsigned int AddPool(const char* name, unsigned long usage, unsigned int count, unsigned int size);
    unsigned int CopyPool(CPool* other);

    unsigned int AddArgument(CArgument* arg);
    unsigned int AddArgument(unsigned int a, unsigned int b, unsigned int c, double d);
    unsigned int CopyArgument(CArgument* other);

    unsigned int AddInstruction(CInstruction* inst);
    unsigned int AddInstruction(unsigned long opcode, unsigned int a, unsigned int b);
    unsigned int CopyInstruction(CInstruction* other);

private:
    unsigned int m_poolCount;
    unsigned int m_argumentCount;
    unsigned int m_instructionCount;
    CPool** m_pools;
    CArgument** m_arguments;
    CInstruction** m_instructions;
    unsigned int m_poolCapacity;
    unsigned int m_argumentCapacity;
    unsigned int m_instructionCapacity;
};

CBaseProgram::CBaseProgram()
{
    m_poolCount = 0;
    m_poolCapacity = 0;
    m_pools = 0;
    m_argumentCount = 0;
    m_argumentCapacity = 0;
    m_arguments = 0;
    m_instructionCount = 0;
    m_instructionCapacity = 0;
    m_instructions = 0;
}

CPool* CBaseProgram::GetPool(unsigned int index)
{
    if (index < m_poolCount)
        return m_pools[index];
    return 0;
}

CArgument* CBaseProgram::GetArgument(unsigned int index)
{
    if (index < m_argumentCount)
        return m_arguments[index];
    return 0;
}

CInstruction* CBaseProgram::GetInstruction(unsigned int index)
{
    if (index < m_instructionCount)
        return m_instructions[index];
    return 0;
}

unsigned int CBaseProgram::AddPool(const char* name, unsigned long usage, unsigned int count, unsigned int size)
{
    CPool* pool = new CPool;
    if (!pool)
        return (unsigned int)-1;

    if (pool->Initialize(name, usage, count, size) < 0)
    {
        delete pool;
        return (unsigned int)-1;
    }

    return AddPool(pool);
}

unsigned int CBaseProgram::CopyPool(CPool* other)
{
    CPool* pool = new CPool;
    if (!pool)
        return (unsigned int)-1;

    if (pool->Initialize(other) < 0)
    {
        delete pool;
        return (unsigned int)-1;
    }

    return AddPool(pool);
}

unsigned int CBaseProgram::AddArgument(unsigned int a, unsigned int b, unsigned int c, double d)
{
    CArgument* arg = new CArgument;
    if (!arg)
        return (unsigned int)-1;

    if (arg->Initialize(a, b, c, d) < 0)
    {
        delete arg;
        return (unsigned int)-1;
    }

    return AddArgument(arg);
}

unsigned int CBaseProgram::CopyArgument(CArgument* other)
{
    CArgument* arg = new CArgument;
    if (!arg)
        return (unsigned int)-1;

    if (arg->Initialize(other) < 0)
    {
        delete arg;
        return (unsigned int)-1;
    }

    return AddArgument(arg);
}

unsigned int CBaseProgram::AddInstruction(unsigned long opcode, unsigned int a, unsigned int b)
{
    CInstruction* inst = new CInstruction;
    if (!inst)
        return (unsigned int)-1;

    if (inst->Initialize(opcode, a, b, 0) < 0)
    {
        delete inst;
        return (unsigned int)-1;
    }

    return AddInstruction(inst);
}

unsigned int CBaseProgram::CopyInstruction(CInstruction* other)
{
    CInstruction* inst = new CInstruction;
    if (!inst)
        return (unsigned int)-1;

    if (inst->Initialize(other) < 0)
    {
        delete inst;
        return (unsigned int)-1;
    }

    return AddInstruction(inst);
}
}
