// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
//
// Open-BFME5: the null particle-system accessor at retail 0x005CFF50, 190
// bytes.  Two function-local statics sharing one guard word: a template named
// "--nullsystem" built from a string temporary, then the system itself.

extern "C" void __identifier("??0?$StringBase@D@@AAE@PBD@Z")() throw(...);
extern "C" void __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ")() throw(...);
extern "C" void __identifier("??1ParticleSystemTemplate@FXParticleSystem@@UAE@XZ")() throw(...);

class StringBaseZA
{
protected:
	__forceinline StringBaseZA(const char *text)
	{
		union { void (*symbol)(); void (StringBaseZA::*member)(const char *); } call;
		call.symbol = &__identifier("??0?$StringBase@D@@AAE@PBD@Z");
		(this->*call.member)(text);
	}

	__forceinline ~StringBaseZA(void)
	{
		union { void (*symbol)(); void (StringBaseZA::*member)(); } call;
		call.symbol = &__identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ");
		(this->*call.member)();
	}

	char *m_bfmeDataZA;
};

class AsciiStringZA : public StringBaseZA
{
public:
	AsciiStringZA(const char *text) : StringBaseZA(text)
	{
	}

	~AsciiStringZA(void)
	{
	}
};

extern "C" void __identifier("??0ParticleSystemTemplate@FXParticleSystem@@QAE@ABVAsciiString@@@Z")() throw(...);
class ParticleSystemTemplateZA
{
public:
	__forceinline ParticleSystemTemplateZA(const AsciiStringZA &name)
	{
		union { void (*symbol)(); void (ParticleSystemTemplateZA::*member)(const AsciiStringZA &); } call;
		call.symbol = &__identifier("??0ParticleSystemTemplate@FXParticleSystem@@QAE@ABVAsciiString@@@Z");
		(this->*call.member)(name);
	}

	__forceinline ~ParticleSystemTemplateZA(void)
	{
		union { void (*symbol)(); void (ParticleSystemTemplateZA::*member)(); } call;
		call.symbol = &__identifier("??1ParticleSystemTemplate@FXParticleSystem@@UAE@XZ");
		(this->*call.member)();
	}
};

extern "C" void __identifier("??0ParticleSystem@@QAE@PBVParticleSystemTemplate@@W4ParticleSystemID@@_N@Z")() throw(...);
class ParticleSystemZA
{
public:
	__forceinline ParticleSystemZA(ParticleSystemTemplateZA *tmpl, int id, int attach)
	{
		union { void (*symbol)(); void (ParticleSystemZA::*member)(ParticleSystemTemplateZA *, int, int); } call;
		call.symbol = &__identifier("??0ParticleSystem@@QAE@PBVParticleSystemTemplate@@W4ParticleSystemID@@_N@Z");
		(this->*call.member)(tmpl, id, attach);
	}

	~ParticleSystemZA(void);
};

// ?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ
ParticleSystemZA *bfmeNullSystemZA(void)
{
	static ParticleSystemTemplateZA s_bfmeNullTemplateZA(AsciiStringZA("--nullsystem"));

	static ParticleSystemZA s_bfmeNullSystemZA(&s_bfmeNullTemplateZA, -2, 0);

	return &s_bfmeNullSystemZA;
}
