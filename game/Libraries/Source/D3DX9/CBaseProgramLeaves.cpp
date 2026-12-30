// cl: /O1 /MD
// Reconstructed leaf methods from d3dx9.lib (Summer 2003 SDK).

namespace D3DXShader
{
class CPool;
class CArgument;
class CInstruction;

class CBaseProgram
{
public:
    CPool* GetPool(unsigned int index);
    CArgument* GetArgument(unsigned int index);
    CInstruction* GetInstruction(unsigned int index);

private:
    unsigned int m_reserved0;
    unsigned int m_poolCount;
    unsigned int m_argumentCount;
    unsigned int m_instructionCount;
    CPool** m_pools;
    CArgument** m_arguments;
    CInstruction** m_instructions;
};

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
}
