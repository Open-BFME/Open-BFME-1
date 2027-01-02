// A small parser binding built as a virtual base plus three derived fields.
// Keeping the base constructor inline reproduces retail's two vtable stores
// around the parser-registration call.
// Parameter types (identity_evidence/parser_binding_ctor_001920c0.md): the
// retail caller 0x0019B030 passes a by-value 8-byte SidesList member callback,
// and binding vtable 0x0109BFD4 is the one the SidesList loaders 0x0019EC80
// and 0x0074ACB0 install inline. The class name stays address-free but unproven.

#include "../../../Include/Common/bfme_table_slot.h"

#include "../../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva00192270Deleting, "?invoke@Rva001915E0@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva00192270Deleting@$0A@@@QAEPAXI@Z")() throw(...);

typedef void (__cdecl *BfmeChunkParserVE)(void);

extern "C" void __identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z")() throw(...);
static __forceinline void __cdecl bfmeChunkParserVE()
{
    typedef void (__cdecl *Function)();
    reinterpret_cast<Function>(&__identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z"))();
}

class AsciiString;
class DataChunkInput;
struct DataChunkInfo;
class SidesList;

extern "C" void __identifier("?registerParser@DataChunkInput@@QAEPAVUserParser@@ABVAsciiString@@0P6A_NAAV1@PAUDataChunkInfo@@PAX@Z3@Z")() throw(...);
class BfmeParserRegistryVE
{
public:
	__forceinline void *bfmeRegister(void *label, void *parentLabel, BfmeChunkParserVE parser, void *userData)
	{
		union { void (*symbol)(); void * (BfmeParserRegistryVE::*member)(void *, void *, BfmeChunkParserVE, void *); } call;
		call.symbol = &__identifier("?registerParser@DataChunkInput@@QAEPAVUserParser@@ABVAsciiString@@0P6A_NAAV1@PAUDataChunkInfo@@PAX@Z3@Z");
		return (this->*call.member)(label, parentLabel, parser, userData);
	}
};

extern "C" void __identifier("?bfmeKillVE@BfmeThingVE@@QAEPAXH@Z")() throw(...);
class BfmeParserBindingBaseVE
{
public:
	BFME_TABLE_BASE
	BfmeParserBindingBaseVE(BfmeParserRegistryVE *registry,
		void *label, void *parentLabel)
		: m_registry(registry)
	{
		m_token = registry->bfmeRegister(
			label, parentLabel, bfmeChunkParserVE, this);
	}

	virtual void bfmeSlot0()
	{
		union { void (*symbol)(); void (BfmeParserBindingBaseVE::*member)(); } call;
		call.symbol = &__identifier("?bfmeKillVE@BfmeThingVE@@QAEPAXH@Z");
		(this->*call.member)();
	}
	virtual void bfmeSlot1(void) = 0;

private:
	BfmeParserRegistryVE *m_registry;
	void *m_token;
};

#pragma pointers_to_members(full_generality, multiple_inheritance)
typedef bool (SidesList::*BfmeSidesListChunkCallback)(DataChunkInput &, DataChunkInfo *);

extern "C" void __identifier("?invoke@Rva00192120FunctorInvoker@@QAEXXZ")() throw(...);
class BfmeParserBindingVE : public BfmeParserBindingBaseVE
{
public:
	BfmeParserBindingVE(SidesList *owner, BfmeSidesListChunkCallback callback,
		DataChunkInput *input, const AsciiString &label, const AsciiString &parentLabel);

	BFME_TABLE_SLOT( bfmeSlot0, BfmeParserBindingBaseVE, "?destroy@?$Rva00192270Deleting@$0A@@@QAEPAXI@Z" )
	virtual void bfmeSlot1()
	{
		struct __single_inheritance Body {};
		union { void (*symbol)(); void (Body::*member)(); } call;
		call.symbol = &__identifier("?invoke@Rva00192120FunctorInvoker@@QAEXXZ");
		(reinterpret_cast<Body &>(*this).*call.member)();
	}

private:
	SidesList *m_owner;
	BfmeSidesListChunkCallback m_callback;
};

// ??0BfmeParserBindingVE@@QAE@PAVSidesList@@P81@AE_NAAVDataChunkInput@@PAUDataChunkInfo@@@ZPAV2@ABVAsciiString@@5@Z
inline __declspec(noinline) BfmeParserBindingVE::BfmeParserBindingVE(SidesList *owner, BfmeSidesListChunkCallback callback,
	DataChunkInput *input, const AsciiString &label, const AsciiString &parentLabel)
	: BfmeParserBindingBaseVE((BfmeParserRegistryVE *)input, (void *)&label, (void *)&parentLabel),
	  m_owner(owner),
	  m_callback(callback)
{
}

inline void *operator new(unsigned int, void *place) { return place; }

// ?bfmeForceBfmeParserBindingCtor@@YAXPAXPAVSidesList@@P81@AE_NAAVDataChunkInput@@PAUDataChunkInfo@@@ZPAV2@ABVAsciiString@@6@Z absent-from-retail (emits the inline constructor)
void bfmeForceBfmeParserBindingCtor(void *storage, SidesList *owner, BfmeSidesListChunkCallback callback,
	DataChunkInput *input, const AsciiString &label, const AsciiString &parentLabel)
{
	new (storage) BfmeParserBindingVE(owner, callback, input, label, parentLabel);
}
