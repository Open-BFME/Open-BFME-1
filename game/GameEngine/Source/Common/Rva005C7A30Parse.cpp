// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Address-derived model for the retail static cdecl INI field callback at 0x005C7A30.
// The anonymous retail boundary proves getNextToken, temporary string comparison,
// the factory-list walk, virtual replacement, and the destination offset below.
// The original owner name remains unclaimed until a caller or field table proves it.

extern "C" unsigned int __cdecl strlen(const char *text);
#pragma intrinsic(strlen)
extern "C" int __cdecl memcmp(const void *left, const void *right, unsigned int count);
#pragma intrinsic(memcmp)

#include "../GameClient/System/FXParticleSystem/fx_particle_system_category.h"

extern template FXParticleSystem::CategoryModuleClass<1> *
	FXParticleSystem::CategoryModuleClass<1>::s_firstList;

extern const char g_bfmeEmptyAscii[];

class INI
{
public:
	const char *getNextToken(const char *separators = 0);
};

class BFMERetailAsciiString
{
private:
	struct Header
	{
		int ref_count;
		unsigned short length;
		unsigned short capacity;
		char data[1];
	};

public:
	BFMERetailAsciiString(const char *text);


	int compare(const char *right) const
	{
		int rightLength = right ? (int)strlen(right) : 0;
		int leftLength = m_data ? m_data->length : 0;
		const char *leftData = m_data ? &m_data->data[0] : g_bfmeEmptyAscii;
		int count = leftLength < rightLength ? leftLength : rightLength;
		const int result = memcmp(leftData, right, count);
		if (result != 0)
			return result;
		return leftLength - rightLength;
	}

public:
	void releaseBuffer();
	Header *m_data;
};
// Destroys through a differently named helper so this TU emits no
// ??1BFMERetailAsciiString COMDAT: retail has exactly one selected copy of that
// thunk (the ledger's 0x0000D828 carve) and every emitter here collided with it
// (census duplicate, 28 units). The body is unchanged, so call sites still
// inline to ?releaseBuffer@BFMERetailAsciiString at 0x00887940.
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString(const char *text) : BFMERetailAsciiString(text) { }
	~BfmeRetString() { releaseBuffer(); }
};


class Rva005C7A30Factory
{
public:
	virtual void *createTemplate(INI *ini);

	const char *m_name;
	const char *m_key;
	Rva005C7A30Factory *m_next;
};

class Rva005C7A30ModuleTemplate
{
public:
	virtual void destroy(unsigned int flags);
};

class Rva005C7A30Parse
{
public:
	static void parse(INI *ini, void *data, void *store, const void *userData);
};

// ?parse@Rva005C7A30Parse@@SAXPAVINI@@PAX1PBX@Z
void Rva005C7A30Parse::parse(INI *ini, void *data, void *, const void *)
{
	const char *token = ini->getNextToken(0);
	BfmeRetString name(token);
	Rva005C7A30Factory *factory = reinterpret_cast<Rva005C7A30Factory *>(
		const_cast<FXParticleSystem::CategoryModuleClass<1> *>(
			FXParticleSystem::CategoryModuleClass<1>::getFirst()));

	for (;;)
	{
		if (name.compare(factory->m_name) == 0)
			break;
		factory = factory->m_next;
	}

	void *created = factory->createTemplate(ini);
	void *old = *reinterpret_cast<void **>((char *)data + 0xA4);
	if (old)
		((Rva005C7A30ModuleTemplate *)old)->destroy(1);
	*reinterpret_cast<void **>((char *)data + 0xA4) = created;
}
