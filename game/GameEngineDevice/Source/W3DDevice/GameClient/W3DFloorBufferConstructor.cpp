// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
#include <memory>

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?DoXfer@W3DFloorBuffer@@MAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?get_006f9290@@YAPADXZ")() throw(...);
extern "C" void __identifier("?run@Rva006F75F0@@QAEXXZ")() throw(...);

// W3DFloorBuffer constructor, retail 0x006F92D0: installs vtable 0x01120360, whose name getter
// returns "W3DFloorBuffer"; the terrain stores the result at +0x30A4.

struct Rva006F92D0ListNode
{
    Rva006F92D0ListNode *m_next;
    Rva006F92D0ListNode *m_prev;
    unsigned char m_pad[4];
};

// The list cleanup at ILT 0x0003CC9F, spelled as in W3DFloorBufferDestructor.cpp.
extern void j_0003cc9f(void);

class Rva006F92D0List
{
public:
    Rva006F92D0List() : m_head(0)
    {
        Rva006F92D0ListNode *node = static_cast<Rva006F92D0ListNode *>(
            _STL::__node_alloc<true, 0>::allocate(12));
        node->m_next = node;
        node->m_prev = node;
        m_head = node;
    }

    ~Rva006F92D0List()
    {
        typedef void (Rva006F92D0List::*MemberThunk)(void);
        union {
            void (*function)(void);
            MemberThunk member;
        } thunk;
        thunk.function = j_0003cc9f;
        (this->*thunk.member)();
    }

    Rva006F92D0ListNode *m_head;
};

struct Rva006F92D0RefPtr
{
    Rva006F92D0RefPtr() : m_value(0) {}
    ~Rva006F92D0RefPtr();

    void *m_value;
};

__declspec(noinline) Rva006F92D0RefPtr::~Rva006F92D0RefPtr()
{
    m_value = 0;
}

class Rva006F92D0Base
{
public:
    virtual ~Rva006F92D0Base() {}
};

class W3DFloorBuffer : public Rva006F92D0Base
{
public:
    BFME_TABLE_BASE
    W3DFloorBuffer();
    virtual ~W3DFloorBuffer();
    BFME_TABLE_SLOT( run, W3DFloorBuffer, "?run@Rva006F75F0@@QAEXXZ" )
    BFME_TABLE_SLOT( get, W3DFloorBuffer, "?get_006f9290@@YAPADXZ" )
    BFME_TABLE_SLOT( render, W3DFloorBuffer, "?DoXfer@W3DFloorBuffer@@MAEXAAVXfer@@@Z" )
    void init();

    void *m_04;
    void *m_08;
    void *m_0c;
    Rva006F92D0RefPtr m_10;
    void *m_14;
    void *m_18;
    Rva006F92D0RefPtr m_1c;
    Rva006F92D0List m_list;
    void *m_24;
    unsigned char m_28;
    unsigned char m_29;
    unsigned char m_2a;
};

W3DFloorBuffer::W3DFloorBuffer()
    : m_10(), m_1c(), m_list()
{
    m_28 = 0;
    m_0c = 0;
    m_04 = 0;
    m_08 = 0;
    m_14 = 0;
    m_18 = 0;
    m_24 = 0;
    init();
    unsigned char ready = 1;
    m_28 = ready;
    m_2a = ready;
}

