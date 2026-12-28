// cl: /O2 /Ob0

struct Rva00788290Source
{
	char m_pad00[0x1c];
	int m_value1c;
	int m_value20;
};

class Rva00788290Object
{
	public:
	char m_pad00[0x1c];
	int m_state1c;
	int m_value20;
	char m_pad24[0x1c];
	int m_value40;
	int m_value44;
	char m_pad48[0x10];
	unsigned int m_flags58;
	Rva00788290Source *m_source5c;
};

class Rva00788290Allocation
{
public:
	char m_storage[0x30];
};

// Retail reaches the constructor body 0x00787710 (ledger object-symbol
// ??0Rva00788290Allocation@@QAE@PAVRva00788290Object@@@Z) through ILT 0x0003097C.
extern "C" void __identifier("??0Rva00788290Allocation@@QAE@PAVRva00788290Object@@@Z")() throw(...);
#define j_0003097c __identifier("??0Rva00788290Allocation@@QAE@PAVRva00788290Object@@@Z")


// @?bfmeSetup00788290@@YAPAXPAVRva00788290Object@@@Z 0x00788290
void *__cdecl bfmeSetup00788290(Rva00788290Object *object)
{
	if (object == 0)
		return 0;

	if ((object->m_flags58 & 0x406) == 0) {
		volatile Rva00788290Source *source = object->m_source5c;
		object->m_value40 = source->m_value1c;
		object->m_value44 = source->m_value20;
		object->m_value20 = source->m_value1c;
		object->m_state1c = 1;
		return object->m_source5c;
	}

	void *memory = ::operator new(sizeof(Rva00788290Allocation));
	if (memory != 0)
	{
		typedef Rva00788290Allocation *(Rva00788290Allocation::*ConstructFn)(Rva00788290Object *source);
		union { void (*fn)(); ConstructFn call; } construct = { j_0003097c };
		return (((Rva00788290Allocation *)memory)->*construct.call)(object);
	}
	return 0;
}
