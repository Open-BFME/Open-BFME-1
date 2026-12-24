// ?rva0089D180@Rva8D0D80Table@@QAEXXZ
// cl: /O2 /DNDEBUG /MD /EHsc
// Doubles an Apt native hash table and reinserts its live entries. Based on
// AptNativeHash::Expand and HashSet (inlined here) from BFME 2's AptNativeHash.cpp.

struct Rva8D0D80StringBlock
{
    unsigned short m_refs;
    unsigned short m_field02;
    unsigned short m_field04;
    unsigned short m_hash;
};
class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;
// VA 0x01337A30 is Apt.cpp's ?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A (data_rows).
struct BfmeStringPool3AF0 { void *m_alloc; void (__cdecl *m_free)(void *storage); };
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
extern "C" int __cdecl _strcmpi(const char *, const char *);

class Rva8D0D80String
{
public:
    Rva8D0D80StringBlock *m_block;
    __forceinline bool hasData() const { return m_block != 0; }
    __forceinline bool isEmpty() const { return m_block == (void *)&g_rva012D5298Empty; }
    __forceinline unsigned short hash() const { return m_block->m_hash; }
    __forceinline void initialize(const Rva8D0D80String &other)
    {
        m_block = other.m_block;
        ++m_block->m_refs;
    }
    __forceinline bool equals(const Rva8D0D80String &other) const
    {
        if (m_block == other.m_block) return true;
        if (hash() != other.hash()) return false;
        bool equal = _strcmpi((const char *)(m_block + 1), (const char *)(other.m_block + 1)) == 0;
        return equal;
    }
    __forceinline void assign(const Rva8D0D80String &other)
    {
        ++other.m_block->m_refs;
        Rva8D0D80StringBlock *old = m_block;
        --old->m_refs;
        if (old->m_refs == 0) g_rva01337A30AllocPair->m_free(old);
        m_block = other.m_block;
    }
};
class Rva8D0D80Value
{
public:
    virtual void addRef();
    virtual void release();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned char slot5();
};
class BfmeHeldC680;
class BfmeHeldC6E0;
class AptNativeHash { public: void SetAt(int, BfmeHeldC680 *); };
class BfmeStoreC6E0 { public: void bfmePutC6E0(int, BfmeHeldC6E0 *); };
struct Rva0089D5B0Entry { Rva8D0D80String key; void *value; };
class Rva8D0D80Table
{
public:
    int count;
    Rva0089D5B0Entry *entries;
    int nEventHandlers8;
    int fieldC;
    void rva0089D180();
    void rva0089D5B0(const Rva8D0D80String &key, Rva8D0D80Value *value);
};

class Gen0089C880 { public: void handle(); };
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memset)

// The temporary table is the ledger's 16-byte Q3EhMember0089C900.
class Q3EhMember0089C900 : public Rva8D0D80Table
{
public:
    __forceinline Q3EhMember0089C900(int size)
    {
        count = size;
        entries = 0;
        nEventHandlers8 = 0;
        fieldC = 0;
    }
    ~Q3EhMember0089C900();
    __forceinline void allocate()
    {
        entries = (Rva0089D5B0Entry *)Rva008C5D70Alloc(count * 8);
        memset(entries, 0, count * 8);
    }
    __forceinline void hashSet(const Rva8D0D80String &key, Rva8D0D80Value *value)
    {
        int empty = -1;
        int slot = key.hash() & (count - 1);
        if (!entries[slot].key.hasData())
        {
            entries[slot].key.initialize(key);
            ((BfmeStoreC6E0 *)this)->bfmePutC6E0(slot, (BfmeHeldC6E0 *)value);
            return;
        }
        if (entries[slot].key.isEmpty())
            empty = slot;
        else if (entries[slot].key.equals(key))
        {
            ((AptNativeHash *)this)->SetAt(slot, (BfmeHeldC680 *)value);
            return;
        }
        int low, high;
        low = slot - 8;
        if (low < 0)
        {
            low = 0;
            high = 16;
            if (high >= count) high = count - 1;
        }
        else
        {
            high = slot + 8;
            if (high > count - 1)
            {
                high = count - 1;
                low = high - 16;
                if (low < 0) low = 0;
            }
        }
        int index = slot;
        int remaining = high - slot;
        while (remaining-- != 0)
        {
            ++index;
            if (entries[index].key.hasData() == false)
            {
                entries[index].key.initialize(key);
                ((BfmeStoreC6E0 *)this)->bfmePutC6E0(index, (BfmeHeldC6E0 *)value);
                return;
            }
            if (entries[index].key.isEmpty())
            {
                if (empty != -1) empty = index;
            }
            else if (entries[index].key.equals(key))
            {
                ((AptNativeHash *)this)->SetAt(index, (BfmeHeldC680 *)value);
                return;
            }
        }
        index = slot;
        remaining = slot - low;
        while (remaining-- != 0)
        {
            --index;
            if (entries[index].key.hasData() == false)
            {
                entries[index].key.initialize(key);
                ((BfmeStoreC6E0 *)this)->bfmePutC6E0(index, (BfmeHeldC6E0 *)value);
                return;
            }
            if (entries[index].key.isEmpty())
            {
                if (empty != -1) empty = index;
            }
            else if (entries[index].key.equals(key))
            {
                ((AptNativeHash *)this)->SetAt(index, (BfmeHeldC680 *)value);
                return;
            }
        }
        if (empty == -1)
        {
            rva0089D180();
            rva0089D5B0(key, value);
        }
        else
        {
            entries[empty].key.assign(key);
            ((BfmeStoreC6E0 *)this)->bfmePutC6E0(empty, (BfmeHeldC6E0 *)value);
        }
    }
};

void Rva8D0D80Table::rva0089D180()
{
    Q3EhMember0089C900 temp(count * 2);
    temp.allocate();
    for (int i = 0; i < count; ++i)
    {
        const Rva8D0D80String *const key = &entries[i].key;
        if (!key->hasData())
            continue;
        if (key->isEmpty())
            continue;
        unsigned bits = (unsigned)entries[i].value;
        Rva8D0D80Value *value = (Rva8D0D80Value *)(bits & ~1u);
        temp.hashSet(*key, value);
    }
    Rva0089D5B0Entry *oldEntries = entries;
    entries = temp.entries;
    temp.entries = oldEntries;
    int size = temp.count;
    temp.count = count;
    count = size;
    ((Gen0089C880 *)&temp)->handle();
}
