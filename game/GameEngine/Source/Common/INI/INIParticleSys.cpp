// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/ini /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include "PreRTS.h"
#include "Common/INI.h"
#include "../../../../Libraries/Source/string/StringBase.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)


class ParticleSystemInfo
{
	public:
		virtual ~ParticleSystemInfo();

	private:
		unsigned char m_pad[0x94];
};

class ParticleSystemTemplate : public ParticleSystemInfo
{
	public:
		ParticleSystemTemplate(const AsciiString &name);
		virtual ~ParticleSystemTemplate();
};

namespace FXParticleSystem
{
	class TemplateMap
	{
	public:
		struct Node
		{
			void *unused0;
			void *unused1;
			ParticleSystemTemplate *value;
		};

		Node *find(const AsciiString *name);
	};
}

class ParticleSystemManager
{
public:
	ParticleSystemTemplate *newTemplate(const AsciiString &name);
	ParticleSystemTemplate *findTemplate(const AsciiString &name)
	{
		// The local order reproduces the retail map lookup register layout.
		ParticleSystemTemplate *sysTemplate = 0;
		FXParticleSystem::TemplateMap *templates = &m_templates;
		FXParticleSystem::TemplateMap::Node *node =
			templates->find(&name);
		if (node != 0)
			sysTemplate = node->value;
		return sysTemplate;
	}

private:
	unsigned char m_pad[0x9c];

public:
	FXParticleSystem::TemplateMap m_templates;
};

extern ParticleSystemManager *TheParticleSystemManager;

struct BfmeCategoryHead1054;
extern void j_0001f7c6(void) throw();
extern void j_0002aba3(void);

static ParticleSystemTemplate *newParticleSystemTemplate(
	ParticleSystemManager *manager, const AsciiString &name)
{
	typedef ParticleSystemTemplate *(ParticleSystemManager::*Function)(
		const AsciiString &);
	union { void (*raw)(void); Function member; } fn;
	fn.raw = j_0002aba3;
	return (manager->*fn.member)(name);
}

static void initParticleSystemFields(BfmeCategoryHead1054 *categories)
{
	typedef void (*Function)(BfmeCategoryHead1054 *);
	union { void (*raw)(void); Function typed; } fn;
	fn.raw = j_0001f7c6;
	fn.typed(categories);
}

namespace FXParticleSystem
{
	class ParticleSystemTemplate
	{
	public:
		static void parse(INI *ini, void *instance, void *store,
			const void *userData);
	};
}

struct ParticleSystemFieldTable
{
	FieldParse fields[2];
};

extern unsigned char g_Va012F6850[];
extern volatile unsigned char g_Va012F6923;
extern const ParticleSystemFieldTable g_0110F92C;
extern "C" const ParticleSystemFieldTable
	__identifier("?g_0110F92C@@3UParticleSystemFieldTable@@B") =
{
	{
		{ "System", FXParticleSystem::ParticleSystemTemplate::parse, 0, 0 },
		{ 0, 0, 0, 0 }
	}
};

void INI::parseParticleSystemDefinition(INI *ini)
{
	AsciiString name;
	const char *token = ini->getNextToken();
	((StringBase<char> *)&name)->set(token, token ? (int)strlen(token) : 0);

	ParticleSystemTemplate *sysTemplate =
		TheParticleSystemManager->findTemplate(name);
	if (sysTemplate == 0)
	{
		sysTemplate = newParticleSystemTemplate(
			TheParticleSystemManager, name);
	}
	else
	{
		sysTemplate->~ParticleSystemTemplate();
		new (sysTemplate) ParticleSystemTemplate(name);
	}

	if (!g_Va012F6923)
	{
		// The retail System field table starts at 0x0110F92C.
		initParticleSystemFields(
			reinterpret_cast<BfmeCategoryHead1054 *>(g_Va012F6850));
		*(ParticleSystemFieldTable *)(g_Va012F6850 + 0x90) =
			g_0110F92C;
		// This intrinsic emits no instruction and fixes the retail copy order.
		_ReadWriteBarrier();
		g_Va012F6923 = 1;
	}

	ini->initFromINI(sysTemplate,
		reinterpret_cast<const FieldParse *>(g_Va012F6850));
}
