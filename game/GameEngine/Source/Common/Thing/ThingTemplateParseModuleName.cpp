// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#include <string.h>
#include "ascii_string.h"

// ThingTemplate::parseModuleName, 0x001458A0: the field parser behind the
// Behavior, Body, Draw, ClientUpdate and ClientBehavior lines of an Object.
// Follows Zero Hour's ThingTemplate.cpp; this game adds a fourth load type and
// passes addModuleInfo two more flags.

typedef int Int;
typedef bool Bool;

// The header-inline test, expanded in place by retail here; keep the local
// copy off the canonical ?isNotEmpty@?$StringBase@D@@ / @AsciiString@@ names.
static __forceinline bool isNotEmptyLocalView(const AsciiString &s)
{
	const unsigned short *hdr = *(const unsigned short *const *)&s;
	return hdr != 0 && hdr[2] != 0;
}

class INIException
{
public:
	char *mFailureMessage;
	int m_argCount;
	INIException(const char *errorMessage);
	INIException(Int code, const char *message, ...);
	INIException(const INIException &other);
	~INIException();
};

enum INILoadType
{
	INI_LOAD_CREATE_OVERRIDES = 2,
	INI_LOAD_TYPE_4 = 4
};

class INI
{
public:
	const char *getNextToken(const char *separators = 0);
	Int getLoadType() const { return m_loadType; }

private:
	char m_unreconstructed00[8];
	Int m_loadType;
};

enum ModuleType
{
	MODULETYPE_BEHAVIOR = 0
};

enum ModuleInterfaceType
{
	MODULEINTERFACE_BODY = 0x20
};

enum ModuleParseMode
{
	MODULEPARSE_NORMAL,
	MODULEPARSE_ADD_REMOVE_REPLACE,
	MODULEPARSE_INHERITABLE
};

class ThingTemplate;

class ModuleData
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual Bool isAiModuleData() const;
	virtual Bool slot14() const;
};

// Ledger's owner of 0x001417F0, the twin of clearAiModuleInfo.
class Rva001417F0ModuleInfo
{
public:
	Bool clearModuleInfo();
};

class ModuleInfo
{
public:
	Bool clearCopiedFromDefaultEntries(Int interfaceMask);
	Bool clearAiModuleInfo();
	void addModuleInfo(ThingTemplate *thingTemplate, const AsciiString &name, const AsciiString &moduleTag,
		const ModuleData *data, Int interfaceMask, Bool inheritable, Bool overrideableByLikeKind);

private:
	void *m_begin;
	void *m_end;
	void *m_capacity;
};

class ModuleFactory
{
public:
	Int findModuleInterfaceMask(const AsciiString &name, ModuleType type);
	ModuleData *newModuleDataFromINI(INI *ini, const AsciiString &name, ModuleType type, const AsciiString &moduleTag);
};

extern ModuleFactory *TheModuleFactory;

class ThingTemplate
{
public:
	const AsciiString &getName() const { return m_nameString; }

protected:
	static void __cdecl parseModuleName(INI *ini, void *instance, void *store, const void *userData);

private:
	char m_unreconstructed00[0x20];
	AsciiString m_nameString;
	char m_unreconstructed24[0x50 - 0x24];
	AsciiString m_moduleBeingReplacedName;
	AsciiString m_moduleBeingReplacedTag;
	char m_unreconstructed58[0x294 - 0x58];
	ModuleInfo m_behaviorModuleInfo;
	ModuleInfo m_drawModuleInfo;
	ModuleInfo m_clientUpdateModuleInfo;
	ModuleInfo m_clientBehaviorModuleInfo;
	char m_unreconstructed2C4[0x498 - 0x2C4];
	char m_moduleParsingMode;
};

#pragma optimize("y", off)
void __cdecl ThingTemplate::parseModuleName(INI *ini, void *instance, void *store, const void *userData)
{
	Int type = (Int)userData;
	ThingTemplate *self = (ThingTemplate *)instance;
	ModuleInfo *mi = (ModuleInfo *)store;
	const char *token = ini->getNextToken();
	AsciiString tokenStr = token;
	AsciiString moduleTagStr;

	try
	{
		const char *moduleTag = ini->getNextToken();
		moduleTagStr.StringBase<char>::set(moduleTag, moduleTag ? (Int)strlen(moduleTag) : 0);
	}
	catch (...)
	{
		throw;
	}

	Int interfaceMask;
	if (type == 999)
	{
		type = MODULETYPE_BEHAVIOR;
		interfaceMask = TheModuleFactory->findModuleInterfaceMask(tokenStr, (ModuleType)type);
		if ((interfaceMask & MODULEINTERFACE_BODY) == 0)
			throw INIException(3, "Only Body allowed here");
	}
	else
	{
		interfaceMask = TheModuleFactory->findModuleInterfaceMask(tokenStr, (ModuleType)type);
		if ((interfaceMask & MODULEINTERFACE_BODY) != 0)
			throw INIException(3, "No Body allowed here");
	}

	Int loadType = ini->getLoadType();
	if (loadType == INI_LOAD_CREATE_OVERRIDES)
	{
		if (self->m_moduleParsingMode != MODULEPARSE_ADD_REMOVE_REPLACE)
			throw INIException(3, "You must use AddModule to add modules in override INI files.");
	}
	else if (loadType != INI_LOAD_TYPE_4)
	{
		self->m_behaviorModuleInfo.clearCopiedFromDefaultEntries(interfaceMask);
		self->m_drawModuleInfo.clearCopiedFromDefaultEntries(interfaceMask);
		self->m_clientUpdateModuleInfo.clearCopiedFromDefaultEntries(interfaceMask);
		self->m_clientBehaviorModuleInfo.clearCopiedFromDefaultEntries(interfaceMask);
	}

	// Retail keeps the mode in a register and tests it again for the tag check,
	// which needs one test on the member and one on this copy.
	unsigned char parsingMode = self->m_moduleParsingMode;

	if (self->m_moduleParsingMode == MODULEPARSE_ADD_REMOVE_REPLACE
			&& isNotEmptyLocalView(self->m_moduleBeingReplacedName)
			&& self->m_moduleBeingReplacedName.StringBase<char>::compare(tokenStr) != 0)
	{
		throw INIException(3,
			"ReplaceModule must replace modules with another module of the same type, but you are attempting to replace a %s with a %s for object %s.",
			self->m_moduleBeingReplacedName.str(), tokenStr.str(), self->getName().str());
	}

	if (parsingMode == MODULEPARSE_ADD_REMOVE_REPLACE
			&& isNotEmptyLocalView(self->m_moduleBeingReplacedTag)
			&& self->m_moduleBeingReplacedTag.StringBase<char>::compare(moduleTagStr) == 0)
	{
		throw INIException(3,
			"ReplaceModule must specify a new, unique tag for the replaced module, but you are not doing so for %s (%s) for object %s.",
			moduleTagStr.str(), self->m_moduleBeingReplacedName.str(), self->getName().str());
	}

	ModuleData *data = TheModuleFactory->newModuleDataFromINI(ini, tokenStr, (ModuleType)type, moduleTagStr);
	Bool overrideableByLikeKind = ini->getLoadType() == INI_LOAD_TYPE_4;
	if (data->isAiModuleData())
		mi->clearAiModuleInfo();
	if (data->slot14() && overrideableByLikeKind)
		((Rva001417F0ModuleInfo *)mi)->clearModuleInfo();

	Bool inheritable = self->m_moduleParsingMode == MODULEPARSE_INHERITABLE;
	mi->addModuleInfo(self, tokenStr, moduleTagStr, data, interfaceMask, inheritable, overrideableByLikeKind);
}
#pragma optimize("y", on)
