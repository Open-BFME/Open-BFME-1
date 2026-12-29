extern "C" void __identifier("?bfmeSetSize@BfmeShadowPart@@QAEXMM@Z")() throw(...);
// Open-BFME: GenericObjectCreationNugget asset collection, retail 0x001D7F90.
// The adjacent constructor fixes the vector, string, FX, and particle fields.

template <typename T>
class StringBase
{
friend class AsciiString;

private:
	StringBase(const T *text);
	enum Uninitialized { UNINITIALIZED };
	StringBase(Uninitialized) {}
	StringBase(const StringBase<T> &that);
private:
	void releaseBuffer(void);
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString(const char *text) : StringBase<char>(text) {}
	AsciiString(const AsciiString &that) : StringBase<char>(UNINITIALIZED)
	{
		((StringBase<char> *)this)->StringBase<char>::StringBase(
			*(const StringBase<char> *)&that);
	}
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }
	bool isEmpty() const
	{
		return m_data == 0 || *(const unsigned short *)(m_data + 4) == 0;
	}

	char *m_data;
};

AsciiString operator+(AsciiString left, const AsciiString &right);

class AssetList
{
public:
	AssetList &operator<<(const AsciiString &name);
};

class Gen_002DDCC0Target
{
public:
	__forceinline void bfmeForward(void * a0, void * a1) { union { void (*raw)(); void (Gen_002DDCC0Target::*call)(void *, void *); } u; u.raw = __identifier("?bfmeSetSize@BfmeShadowPart@@QAEXMM@Z"); (this->*u.call)(a0, a1); }
};

// The thunk at 0x00017A12 reaches the matched ThingTemplate row 0x00144DC0.
class ThingTemplate
{
public:
	void rva00144DC0(AssetList &assets, void *context);
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

// TU-local view of the 0x012EF1D8 template singleton; the global takes the
// canonical spelling, defined once in Common/Thing/ThingFactory.cpp.
class ThingFactory;
extern ThingFactory *TheThingFactory;

class ParticleSystemTemplate;

class ParticleSystemManager
{
public:
	ParticleSystemTemplate *findTemplate(const AsciiString &name) const;
};

extern ParticleSystemManager *TheParticleSystemManager;

struct GenericObjectCreationNuggetAnimSet
{
	AsciiString m_initial;
	AsciiString m_flying;
	AsciiString m_final;
};

struct GenericObjectCreationNuggetStringVector
{
	AsciiString *m_begin;
	AsciiString *m_end;
	AsciiString *m_capacity;
};

struct GenericObjectCreationNuggetAnimSetVector
{
	GenericObjectCreationNuggetAnimSet *m_begin;
	GenericObjectCreationNuggetAnimSet *m_end;
	GenericObjectCreationNuggetAnimSet *m_capacity;
};

class GenericObjectCreationNugget
{
public:
	void GetAssetList(AssetList &assets, void *context) const;

private:
	char m_vftable[4];
	GenericObjectCreationNuggetStringVector m_names;
	AsciiString m_putInContainer;
	GenericObjectCreationNuggetAnimSetVector m_animSets;
	Gen_002DDCC0Target *m_fxFinal;
	AsciiString m_particleSysName;
};

void GenericObjectCreationNugget::GetAssetList(AssetList &assets, void *context) const
{
	if (m_fxFinal)
		m_fxFinal->bfmeForward(&assets, context);

	if (!m_putInContainer.isEmpty())
	{
		ThingTemplate *container = (ThingTemplate *)((BfmeThingFactory *)TheThingFactory)->findTemplate(m_putInContainer);
		if (container)
			container->rva00144DC0(assets, context);
	}

	for (AsciiString *name = m_names.m_begin; name != m_names.m_end; ++name)
	{
		ThingTemplate *prototype = (ThingTemplate *)((BfmeThingFactory *)TheThingFactory)->findTemplate(*name);
		if (prototype)
			prototype->rva00144DC0(assets, context);
	}

	if (m_particleSysName.m_data != 0 &&
		*(const unsigned short *)(m_particleSysName.m_data + 4) != 0)
	{
		TheParticleSystemManager->findTemplate(m_particleSysName);
	}

	for (GenericObjectCreationNuggetAnimSet *animSet = m_animSets.m_begin;
		animSet != m_animSets.m_end; ++animSet)
	{
		AsciiString prefix("a*");
		if (!animSet->m_initial.isEmpty())
			assets << prefix + animSet->m_initial;
		if (!animSet->m_flying.isEmpty())
			assets << prefix + animSet->m_flying;
		if (!animSet->m_final.isEmpty())
			assets << prefix + animSet->m_final;
	}
}
