// cl: /O1 /MD /Iinputs/toolchains/vs2003/native/Vc7/PlatformSDK/Include
// DirectX 9.0 SDK Update (Summer 2003), d3dx9.lib, obj\i386\calloc.obj.
#include <windows.h>

namespace D3DXCore
{
class CAlloc
{
public:
    CAlloc(unsigned reserveSize, unsigned commitSize);
    ~CAlloc();
    unsigned char *Alloc(unsigned size, unsigned alignment);

private:
    struct Block { Block *previous; };
    Block *m_block;
    unsigned m_commitSize;
    unsigned m_used;
    unsigned m_committed;
    unsigned m_reserved;
    unsigned m_reserveSize;
};

static __forceinline unsigned alignUp(unsigned size, unsigned alignment)
{
    return (size + alignment - 1) & ~(alignment - 1);
}

CAlloc::CAlloc(unsigned reserveSize, unsigned commitSize)
{
    m_block = 0;
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    m_commitSize = alignUp(commitSize, info.dwPageSize);
    m_used = 0;
    m_committed = 0;
    m_reserved = 0;
    if (!reserveSize)
        reserveSize = 1024 * 1024;
    m_reserveSize = alignUp(reserveSize, m_commitSize);
}

CAlloc::~CAlloc()
{
    while (m_block)
    {
        Block *block = m_block;
        m_block = block->previous;
        VirtualFree(block, 0, MEM_RELEASE);
    }
}

unsigned char *CAlloc::Alloc(unsigned size, unsigned alignment)
{
    unsigned end = alignUp(m_used, alignment) + size;
    if (end > m_reserved)
    {
        // Each new reservation starts with the link to the preceding block.
        end = alignUp(sizeof(Block), alignment) + size;
        m_reserved = m_reserveSize;
        while (end > m_reserved)
            m_reserved *= 2;

        Block *block = static_cast<Block *>(VirtualAlloc(0, m_reserved, MEM_RESERVE, PAGE_READWRITE));
        if (!block)
            return 0;

        unsigned committed = alignUp(end, m_commitSize);
        if (!VirtualAlloc(block, committed, MEM_COMMIT, PAGE_READWRITE))
            return 0;

        block->previous = m_block;
        m_block = block;
        m_committed = committed;
    }
    else if (end > m_committed)
    {
        unsigned committed = alignUp(end, m_commitSize);
        if (!VirtualAlloc(reinterpret_cast<unsigned char *>(m_block) + m_committed,
                          committed - m_committed, MEM_COMMIT, PAGE_READWRITE))
            return 0;
        m_committed = committed;
    }

    m_used = end;
    return reinterpret_cast<unsigned char *>(m_block) + end - size;
}
} // namespace D3DXCore
