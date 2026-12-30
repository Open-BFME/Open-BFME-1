// ??1Q3EhMember0089C900@@QAE@XZ
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc-

struct EvaStringData0089C900
{
	unsigned short m_refCount;
};

class EvaTaggedValue0089C900
{
public:
	virtual void retain();
	virtual void release();
};

struct EvaSideSound0089C900
{
	EvaStringData0089C900 *m_string;
	unsigned int m_value;
};

// The existing shared sentinel at VA 0x012D5298 is owned by Data/Rva012D5298.cpp.
class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;

// VA 0x01337A30 is Apt.cpp's ?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A (data_rows).
struct BfmeStringPool3AF0 { void *m_alloc; void (__cdecl *m_free)(void *storage); };
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
extern void (*g_bfmeFreeDWF)(void *);

class Q3EhMember0089C900
{
public:
	~Q3EhMember0089C900();

private:
	volatile int m_count;
	EvaSideSound0089C900 *m_elements;
	EvaTaggedValue0089C900 *m_left;
	EvaTaggedValue0089C900 *m_right;
};

Q3EhMember0089C900::~Q3EhMember0089C900()
{
	register Q3EhMember0089C900 *self = this;
	int i = 0;
	unsigned int offset;
	if (self->m_right != (EvaTaggedValue0089C900 *)i && ((unsigned int)self->m_right & 1) == 0)
	{
		self->m_right->release();
		self->m_right = (EvaTaggedValue0089C900 *)i;
	}

	if (self->m_left != (EvaTaggedValue0089C900 *)i && ((unsigned int)self->m_left & 1) == 0)
	{
		self->m_left->release();
		self->m_left = (EvaTaggedValue0089C900 *)i;
	}

	if (self->m_elements != (EvaSideSound0089C900 *)i)
	{
		for (; i < self->m_count; ++i)
			{
				offset = (unsigned int)i * 8;
				EvaStringData0089C900 *string = *(EvaStringData0089C900 **)((char *)self->m_elements + offset);
				if (string != 0)
					{
						if (string != reinterpret_cast<EvaStringData0089C900 *>(&g_rva012D5298Empty))
						{
							EvaTaggedValue0089C900 *sound = (EvaTaggedValue0089C900 *)((unsigned int)*(unsigned int *)((char *)self->m_elements + offset + 4) & ~1u);
							if (sound != 0 && (*(unsigned int *)((char *)self->m_elements + offset + 4) & 1) == 0)
							{
								sound = (EvaTaggedValue0089C900 *)((unsigned int)sound & ~1u);
								sound->release();
							}
					}

					EvaSideSound0089C900 *entry = (EvaSideSound0089C900 *)((char *)self->m_elements + offset);
					EvaStringData0089C900 *data = entry->m_string;
					--data->m_refCount;
					if (data->m_refCount == 0)
						g_rva01337A30AllocPair->m_free(data);
					entry->m_string = 0;
					}
			}

		g_bfmeFreeDWF(self->m_elements);
		self->m_elements = 0;
	}
}

// Retail 0x0089CC70 is a 5-byte jump to the destructor above. The polymorphic
// Apt destructors and their unwind funclets release the member through it.
class Q4Sub00C9CC70
{
public:
	~Q4Sub00C9CC70();
};

Q4Sub00C9CC70::~Q4Sub00C9CC70()
{
	reinterpret_cast<Q3EhMember0089C900 *>(this)->~Q3EhMember0089C900();
}

class MatchedBodyView {};
extern "C" void __identifier( "??1Q3EhMember0089C900@@QAE@XZ" )() throw( ... );

class BfmeChildA
{
public:
	~BfmeChildA();
};

// ??1BfmeChildA@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
BfmeChildA::~BfmeChildA()
{
	union { void ( *symbol )(); void ( MatchedBodyView::*member )(); } call;
	call.symbol = &__identifier( "??1Q3EhMember0089C900@@QAE@XZ" );
	( ( ( MatchedBodyView * )( void * )this )->*call.member )();
}
