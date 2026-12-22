// Retail RVA 0x0041E9E0, 391 bytes. Called by the reaction at 0x0041EBD0.
// The original method name is unproved. The receiver has Drawable's witnessed
// Object pointer at +0xFC; returned objects expose Drawable through slot +0x28.
// Template +0x400 is passed as a float radius. +0x438 contributes to +0x310's
// deadline. These BFME-only fields have no name-oracle witness.
// Filter vtables are 0x01097144 (player payload at +8) and 0x010C995C.
// The iterator owns a five-word vector/cursor/refcount block; native STLport
// cleanup and lexical filter lifetimes reproduce retail's EH state sequence.
// Coord3D is forward-declared with the struct ABI used by this pinned callee.
// stlport
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
class Player;
class Overridable
{
  public:
    const Overridable *getFinalOverride() const;
};
class DrawableTiming0041E9E0;
class Object
{
  public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual DrawableTiming0041E9E0 *s28();
    Player *getControllingPlayer() const;
};
extern "C" void * const __identifier("??_7PartitionFilter@@6B@");
extern "C" void * const __identifier("??_7Rva0016A9F0FunctorValueWrapper@@6B@");

class PartitionFilter
{
  public:
    PartitionFilter() : m_next(0)
    {
    }
    PartitionFilter(void *vptr)
    {
        m_next = 0;
        m_vptr = vptr;
    }
    inline ~PartitionFilter()
    {
        m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7PartitionFilter@@6B@")));
    }
    bool allow(Object *);
    int getPlayerMask();
    PartitionFilter *link(PartitionFilter *);
    void *m_vptr;
    PartitionFilter *m_next;
};
// The player filter this unit builds is the class whose table dir32_addresses.csv
// records at 0x01097144 as ??_7Rva0016A9F0FunctorValueWrapper@@6B@, the same
// destructor/allow/getPlayerMask shape AIAttackFireWeaponStateUpdateThunk.cpp and
// LargeGroupBonusUpdate_update.cpp already spell that way; the private view was
// earlier named PlayerFilter0041E9E0 after this row's own RVA.
class Rva0016A9F0FunctorValueWrapper : public PartitionFilter
{
  public:
    Rva0016A9F0FunctorValueWrapper(Player *p)
        : PartitionFilter(const_cast<void *>(static_cast<const void *>(&__identifier("??_7Rva0016A9F0FunctorValueWrapper@@6B@")))), m_08(p)
    {
    }
    ~Rva0016A9F0FunctorValueWrapper()
    {
    }
    bool allow(Object *);
    int getPlayerMask();
    Player *m_08;
};
// Retail 0x010C995C is already recorded (dir32_addresses.csv) as
// ?g_target_002C74F0@@3HA, so this private filter spelling was the debt: the
// table is one address with one recorded identity. novtable suppresses the
// private table and the ctor stores the recorded address.
// retired debt: ??_7RootFilter0041E9E0@@6B@ replaced with ?g_target_002C74F0@@3HA
extern "C" int __identifier("?g_target_002C74F0@@3HA");
class __declspec(novtable) RootFilter0041E9E0 : public PartitionFilter
{
  public:
    RootFilter0041E9E0()
    {
        *(volatile void **)this = (void *)&__identifier("?g_target_002C74F0@@3HA");
    }
    ~RootFilter0041E9E0()
    {
    }
    bool allow(Object *);
};
struct Entry0041E9E0
{
    Object *object;
    unsigned m_04;
};
struct Data0041E9E0
{
    std::vector<Entry0041E9E0> entries;
    Entry0041E9E0 *current;
    int references;
};
struct BfmeWideResult
{
    Data0041E9E0 *value;
    BfmeWideResult();
    BfmeWideResult(const BfmeWideResult &);
    ~BfmeWideResult()
    {
        if (--value->references == 0)
            delete value;
    }
    Object *next()
    {
        if (value->current == value->entries.end())
            return 0;
        return (value->current++)->object;
    }
};
class BfmeWideForwardC
{
  public:
    BfmeWideResult bfmeForwardWideC(int, int, int, int, int);
};
class PartitionManager;
extern PartitionManager *ThePartitionManager;

class GameLogic
{
  public:
    char m_00[0x3c];
    unsigned m_frame;
};
extern GameLogic *TheGameLogic;
struct Coord3D;
class BFMERopeDrawable
{
  public:
    const Coord3D *getPosition() const;
};
class DrawableTiming0041E9E0
{
  public:
    char m_00[4];
    Overridable *m_04;
    char m_08[0xfc - 8];
    Object *m_object;
    char m_100[0x310 - 0x100];
    unsigned m_310;
    void update();
    const Overridable *finalTemplate() const
    {
        const Overridable *p = m_04;
        if (!p)
            return 0;
        const Overridable *n = *(const Overridable **)((char *)p + 4);
        return n ? n->getFinalOverride() : p;
    }
};
void DrawableTiming0041E9E0::update()
{
    if (m_object)
    {
        Player *player = m_object->getControllingPlayer();
        const Overridable *t = finalTemplate();
        if (player && t)
        {
            Rva0016A9F0FunctorValueWrapper f1(player);
            RootFilter0041E9E0 f2;
            f1.link(&f2);
            float radius = *(float *)((char *)t + 0x400);
            BfmeWideResult iterator = (*reinterpret_cast<BfmeWideForwardC **>(&ThePartitionManager))->bfmeForwardWideC(
                (int)((BFMERopeDrawable *)this)->getPosition(),
                *(int *)&radius, 1, (int)&f1, 0);
            Object *obj;
            while ((obj = iterator.next()) != 0)
            {
                DrawableTiming0041E9E0 *d = obj->s28();
                if (d)
                {
                    const Overridable *t2 = d->finalTemplate();
                    if (t2 && TheGameLogic)
                        d->m_310 = *(unsigned *)((char *)t2 + 0x438) + TheGameLogic->m_frame;
                }
            }
        }
    }
}
