// ?aptSetField008B6D70@@YAPAVAptValue@@PAURva008B6D70Obj@@H@Z
// cl: /DNDEBUG /MD /EHsc
// Open-BFME7: six Apt script setter callbacks (68 B each) that store the
// last argument as an integer into one member of the object and refresh it.
class AptValue { public: int toInteger() const; };
extern AptValue* g_bfmeFallbackDB;
struct Rva008AE770Stack
{
	int m_count;
	int m_rva0133874C;
	AptValue** m_rva01338750;
};
extern Rva008AE770Stack Rva008AE770TheStack;
struct Rva008B6D70Obj {
	char m_pad0[0x20];
	char m_rect[0x20];
	char m_extra[0x20];
	int m_context;
};
// Each setter then calls 0x008B65E0, which converts one calendar block of the
// date into the other with the offset at +0x60 (Rva008B65E0SetDates.cpp).
struct Rva8CB8C0BoundsBlock;
class Rva8CB8C0Bounds
{
public:
	void apply(Rva8CB8C0BoundsBlock *first, Rva8CB8C0BoundsBlock *second, int offset);
};
static __forceinline void refreshFields(Rva008B6D70Obj* self)
{
	reinterpret_cast<Rva8CB8C0Bounds *>(self)->apply(
		reinterpret_cast<Rva8CB8C0BoundsBlock *>(self->m_rect),
		reinterpret_cast<Rva8CB8C0BoundsBlock *>(self->m_extra), self->m_context);
}
// Each retail tail calls the existing cdecl integer factory at RVA 0x008A11E0.
class AptInteger { public: static AptInteger *Create(int value); };

AptValue* aptSetField008B6D70(Rva008B6D70Obj* self, int argc)
{
	if (argc < 1)
		return g_bfmeFallbackDB;
	AptValue** args = Rva008AE770TheStack.m_rva01338750;
	*(int*)((char*)self + 0x30) = args[Rva008AE770TheStack.m_count - 1]->toInteger();
	refreshFields(self);
	return reinterpret_cast<AptValue *>(AptInteger::Create(0));
}

// ?aptSetField008B6E50@@YAPAVAptValue@@PAURva008B6D70Obj@@H@Z
AptValue* aptSetField008B6E50(Rva008B6D70Obj* self, int argc)
{
	if (argc < 1)
		return g_bfmeFallbackDB;
	AptValue** args = Rva008AE770TheStack.m_rva01338750;
	*(int*)((char*)self + 0x28) = args[Rva008AE770TheStack.m_count - 1]->toInteger();
	refreshFields(self);
	return reinterpret_cast<AptValue *>(AptInteger::Create(0));
}

// ?aptSetField008B6EA0@@YAPAVAptValue@@PAURva008B6D70Obj@@H@Z
AptValue* aptSetField008B6EA0(Rva008B6D70Obj* self, int argc)
{
	if (argc < 1)
		return g_bfmeFallbackDB;
	AptValue** args = Rva008AE770TheStack.m_rva01338750;
	*(int*)((char*)self + 0x3C) = args[Rva008AE770TheStack.m_count - 1]->toInteger();
	refreshFields(self);
	return reinterpret_cast<AptValue *>(AptInteger::Create(0));
}

// ?aptSetField008B6EF0@@YAPAVAptValue@@PAURva008B6D70Obj@@H@Z
AptValue* aptSetField008B6EF0(Rva008B6D70Obj* self, int argc)
{
	if (argc < 1)
		return g_bfmeFallbackDB;
	AptValue** args = Rva008AE770TheStack.m_rva01338750;
	*(int*)((char*)self + 0x24) = args[Rva008AE770TheStack.m_count - 1]->toInteger();
	refreshFields(self);
	return reinterpret_cast<AptValue *>(AptInteger::Create(0));
}

// ?aptSetField008B6F40@@YAPAVAptValue@@PAURva008B6D70Obj@@H@Z
AptValue* aptSetField008B6F40(Rva008B6D70Obj* self, int argc)
{
	if (argc < 1)
		return g_bfmeFallbackDB;
	AptValue** args = Rva008AE770TheStack.m_rva01338750;
	*(int*)((char*)self + 0x34) = args[Rva008AE770TheStack.m_count - 1]->toInteger();
	refreshFields(self);
	return reinterpret_cast<AptValue *>(AptInteger::Create(0));
}

// ?aptSetField008B7260@@YAPAVAptValue@@PAURva008B6D70Obj@@H@Z
AptValue* aptSetField008B7260(Rva008B6D70Obj* self, int argc)
{
	if (argc < 1)
		return g_bfmeFallbackDB;
	AptValue** args = Rva008AE770TheStack.m_rva01338750;
	*(int*)((char*)self + 0x38) = args[Rva008AE770TheStack.m_count - 1]->toInteger();
	refreshFields(self);
	return reinterpret_cast<AptValue *>(AptInteger::Create(0));
}
