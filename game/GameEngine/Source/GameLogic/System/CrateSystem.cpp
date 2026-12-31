// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/subsystem_nine_slots /Iinputs/reference/shims/ini /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// FILE: CrateSystem.cpp /////////////////////////////////////////////////////////////////////////////////
// Author: Graham Smallwood Feb 2002
// Desc:   System responsible for Crates as code objects - ini, new/delete etc
///////////////////////////////////////////////////////////////////////////////////////////////////

#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>	// before PreRTS.h so node_alloc freelist is used (not NEWALLOC)
// BFME's KindOf list is longer than Zero Hour's, so KindOfMaskType is wider.
// Retail CrateTemplate zeroes six dwords for m_killedByTypeKindof (this+0x18
// through this+0x2F) where ZH's 121-bit mask needs four, which puts BFME's
// KINDOF_COUNT in (160,192]: std::bitset rounds to whole 32-bit words, so any
// count in that range gives the same six. Only the width is provable from
// these bytes - the names past ZH's list are not - so this substitutes a
// width-only KindOfMaskType rather than inventing enumerators. Scoped to this
// translation unit: inputs/reference/shims/bfmekindof/Common/KindOf.h carries the two
// extra names TunnelTracker proves, but it is still four dwords wide.
#define __KINDOF_H_
#include "Common/BitFlags.h"
enum KindOfType
{
	KINDOF_INVALID = -1,
	KINDOF_FIRST = 0,
	KINDOF_COUNT = 192						///< width pin only; see above
};
typedef BitFlags<KINDOF_COUNT>	KindOfMaskType;
#define MAKE_KINDOF_MASK(k) KindOfMaskType(KindOfMaskType::kInit, (k))
#define CLEAR_KINDOFMASK(m) ((m).clear())

#include "subsystem_nine_slots.h"	// Ahead of the headers that would supply the six-slot base
#include "../../../Include/Common/retail_overridable.h"	// Ahead of PreRTS.h, which includes the pool-deleting one
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

// BFME de-pooled this glue: retail's per-class `operator delete(void*, MagicEnum)`
// is one 12-byte body (0x007EFFF0) that calls the CRT free IMPORT THUNK -- a
// `call rel32` into `jmp [__imp__free]` -- where ::operator delete (0x00881EB0)
// is a different function. <stdlib.h> declares free __declspec(dllimport) under
// /MD, which compiles to the `ff 15` indirect form instead, so the C-linkage
// redeclaration below is what names `_free` for the linker's thunk; it is
// namespaced so every other free() call in this TU keeps the indirect form
// retail also uses. Same TU-scoped override Team.cpp already carries.
namespace BfmePoolGlue { extern "C" void __cdecl free(void *); }
#undef MEMORY_POOL_GLUE_WITHOUT_GCMP
#define MEMORY_POOL_GLUE_WITHOUT_GCMP(ARGCLASS) \
protected: \
	virtual ~ARGCLASS(); \
public: \
	enum ARGCLASS##MagicEnum { ARGCLASS##_GLUE_NOT_IMPLEMENTED = 0 }; \
public: \
	inline void *operator new(size_t s, ARGCLASS##MagicEnum e DECLARE_LITERALSTRING_ARG2) \
	{ return MP_GLUE_ALLOCATE(ARGCLASS); } \
public: \
	inline void operator delete(void *p, ARGCLASS##MagicEnum e DECLARE_LITERALSTRING_ARG2) \
	{ BfmePoolGlue::free(p); } \
protected: \
	inline void *operator new(size_t s) { return ::operator new(s); } \
	inline void operator delete(void *p) { ::operator delete(p); } \
private: \
	virtual MemoryPool *getObjectMemoryPool() { return ARGCLASS::getClassMemoryPool(); } \
public:

#define DEFINE_VETERANCY_NAMES				// for TheVeterancyNames[]

// The assignment is defined in CrateTemplateAssign.cpp; the header leaves it
// implicit, so declare it next to the first plain member.
#define m_creationChance m_creationChance; CrateTemplate &operator=( const CrateTemplate &that )
#include "GameLogic/CrateSystem.h"
#undef m_creationChance
#include "Common/BitFlagsIO.h"

CrateSystem *TheCrateSystem = NULL;

// BFME raises this byte while copying a default template as it does for
// override copies (retail address 0x012ED611).
extern Bool TheBfmeOverrideCopyInProgress;

CrateSystem::CrateSystem()
{
	m_crateTemplateVector.clear();
}

// BFME CrateSystem::~CrateSystem uses polymorphic `delete` (vtbl[0] + flag 1),
// not MemoryPoolObject::deleteInstance(). Pool-glue keeps ~CrateTemplate /
// operator delete protected; a local derived helper is the minimal access path.
namespace {
class CrateTemplateDeleteHelper : public CrateTemplate
{
public:
	static void destroy(CrateTemplate *p)
	{
		delete static_cast<CrateTemplateDeleteHelper *>(p);
	}
};
}

CrateSystem::~CrateSystem()
{
	Int count = m_crateTemplateVector.size();
	for( Int templateIndex = 0; templateIndex < count; templateIndex ++ )
	{
		CrateTemplate *currentTemplate = m_crateTemplateVector[templateIndex];
		if( currentTemplate )
		{
			CrateTemplateDeleteHelper::destroy(currentTemplate);
		}
	}
	m_crateTemplateVector.clear();
}

// ?init@CrateSystem@@UAEXXZ present-unmatched
void CrateSystem::init( void )
{
	reset();
}

// BFME's reset uses the original three-field Overridable layout and deleting
// destructor, before Zero Hour's memory-pool deleteInstance path.
class BfmeCrateOverrideView
{
public:
	virtual ~BfmeCrateOverrideView();

	BfmeCrateOverrideView *m_nextOverride;
	bool m_isOverride;

	BfmeCrateOverrideView *deleteOverrides()
	{
		if (m_isOverride)
		{
			delete this;
			return NULL;
		}
		if (m_nextOverride)
			m_nextOverride = m_nextOverride->deleteOverrides();
		return this;
	}
};

void CrateSystem::reset( void )
{
	// clean up overrides
	std::vector<CrateTemplate *>::iterator it;
	for( it = m_crateTemplateVector.begin(); it != m_crateTemplateVector.end(); )
	{
		BfmeCrateOverrideView *currentTemplate = (BfmeCrateOverrideView *)*it;
		if( currentTemplate )
		{
			BfmeCrateOverrideView *tempCrateTemplate = currentTemplate->deleteOverrides();
			if (!tempCrateTemplate)
			{
				// base dude was an override - kill it from the vector
				it = m_crateTemplateVector.erase(it);
			}
			else
			{
				++it;
			}
		}
		else
		{
			it = m_crateTemplateVector.erase(it);
		}
	}
}

// BFME keeps m_loadType at INI+0x08; Zero Hour's header puts it at +0x2010
// because of the 8KB read buffer BFME does not have (docs/ini_loading.md).
static INILoadType retailLoadType( const INI *ini )
{
	struct RetailINI { char m_pad[ 0x08 ]; INILoadType m_loadType; };
	return reinterpret_cast<const RetailINI *>( ini )->m_loadType;
}

// BFME has a fourth INILoadType Zero Hour does not, value 4. Nothing names it.
static const INILoadType INI_LOAD_BFME_TYPE_4 = (INILoadType)4;

void CrateSystem::parseCrateTemplateDefinition(INI* ini)
{
	AsciiString name;

	// read the crateTemplate name. Assignment rather than set(c): BFME inlines
	// strlen and calls the two-argument set, which is what operator= expands to.
	name = ini->getNextToken();

	CrateTemplate *crateTemplate = TheCrateSystem->friend_findCrateTemplate(name);
	if (crateTemplate == NULL) {
		crateTemplate = TheCrateSystem->newCrateTemplate(name);

		if (retailLoadType(ini) == INI_LOAD_CREATE_OVERRIDES) {
			crateTemplate->markAsOverride();
		}
	} else {
		// Two load types take an override here, not one, and retail loads
		// m_loadType once and compares it twice -- hence the local.
		const INILoadType loadType = retailLoadType(ini);
		if (loadType == INI_LOAD_CREATE_OVERRIDES || loadType == INI_LOAD_BFME_TYPE_4) {
			crateTemplate = TheCrateSystem->newCrateTemplateOverride(crateTemplate);
		}
	}

	// parse the ini weapon definition
	ini->initFromINI(crateTemplate, crateTemplate->getFieldParse());
}

CrateTemplate *CrateSystem::newCrateTemplate( AsciiString name )
{
	// sanity
	if(name.isEmpty())
		return NULL;

	// allocate a new weapon
	CrateTemplate *ct = newInstance(CrateTemplate);

	// if the default template is present, get it and copy over any data to the new template
	const CrateTemplate *defaultCT = findCrateTemplate(AsciiString("DefaultCrate"));
	if(defaultCT)
	{
		TheBfmeOverrideCopyInProgress = true;
		*ct = *defaultCT;
		TheBfmeOverrideCopyInProgress = false;
	}

	ct->setName( name );
	m_crateTemplateVector.push_back(ct);

	return ct;
}

// byte-exact reconstruction: game/GameEngine/Source/GameLogic/System/CrateSystem_newCrateTemplateOverride.cpp
// ?newCrateTemplateOverride@CrateSystem@@QAEPAVCrateTemplate@@PAV2@@Z: retail body 0x0037A230 lives in game/GameEngine/Source/GameLogic/System/CrateSystem_newCrateTemplateOverride.cpp; the Zero Hour body here was a second strong definition.

// byte-exact reconstruction: game/GameEngine/Source/GameLogic/System/CrateSystem_friend_findCrateTemplate.cpp
// ?findCrateTemplate@CrateSystem@@QBEPBVCrateTemplate@@VAsciiString@@@Z: retail body 0x00379440 lives in game/GameEngine/Source/GameLogic/System/CrateSystem_friend_findCrateTemplate.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of these inline rows; keep them emitted.
// ?forceCrateSystemCreationEntryListAssign@@YAPAXXZ absent-from-retail
void *forceCrateSystemCreationEntryListAssign() { crateCreationEntryList &(crateCreationEntryList::*f)(const crateCreationEntryList &) = &crateCreationEntryList::operator=; return *(void **)&f; }

// ?forceCrateSystemCrateTemplateGetName@@YAPAXXZ absent-from-retail
void *forceCrateSystemCrateTemplateGetName() { AsciiString (CrateTemplate::*f)(void) = &CrateTemplate::getName; return *(void **)&f; }
// ?forceCrateSystemOverrideCast@@YAPAXXZ absent-from-retail
void *forceCrateSystemOverrideCast() { const CrateTemplate *(CrateTemplateOverride::*f)(void) const = &CrateTemplateOverride::operator const CrateTemplate *; return *(void **)&f; }
// ?forceCrateSystemOverrideDereference@@YAPAXXZ absent-from-retail
void *forceCrateSystemOverrideDereference() { const CrateTemplate *(CrateTemplateOverride::*f)(void) const = &CrateTemplateOverride::operator*; return *(void **)&f; }
// ?forceCrateSystemTemplateVectorBegin@@YAPAXXZ absent-from-retail
void *forceCrateSystemTemplateVectorBegin() { std::vector<CrateTemplate *>::const_iterator (std::vector<CrateTemplate *>::*f)(void) const = &std::vector<CrateTemplate *>::begin; return *(void **)&f; }

// byte-exact reconstruction: game/GameEngine/Source/GameLogic/System/CrateSystem_friend_findCrateTemplate.cpp
// ?friend_findCrateTemplate@CrateSystem@@QAEPAVCrateTemplate@@VAsciiString@@@Z present-unmatched
#if 0 // non-retail copy; retail 0x003795E0 is CrateSystem_friend_findCrateTemplate.cpp
CrateTemplate *CrateSystem::friend_findCrateTemplate(AsciiString name)
{
	// search weapon list for name
	for (Int i = 0; i < m_crateTemplateVector.size(); i++)
		if(m_crateTemplateVector[i]->getName() == name) {
			CrateTemplateOverride overridable(m_crateTemplateVector[i]);
			return const_cast<CrateTemplate*>((const CrateTemplate *)overridable);
		}
	return NULL;
}
#endif



//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
extern "C" void __identifier("?parseFromINI@?$BitFlags@$0HE@@@SAXPAVINI@@PAX1PBX@Z")();
// 0x010EA270, retail's fields. The offsets are written out because the class here still has
// Zero Hour's layout.
const FieldParse CrateTemplate::TheCrateTemplateFieldParseTable[] = {
	{ "CreationChance", INI::parseReal, NULL, 0x10 },
	{ "VeterancyLevel", INI::parseIndexList, TheVeterancyNames, 0x14 },
	{ "KilledByType", (INIFieldParseProc)&__identifier("?parseFromINI@?$BitFlags@$0HE@@@SAXPAVINI@@PAX1PBX@Z"), NULL, 0x18 },
	{ "CrateObject", CrateTemplate::parseCrateCreationEntry, NULL, 0x0 },
	{ "KillerScience", INI::parseScience, NULL, 0x30 },
	{ "OwnedByMaker", INI::parseBool, NULL, 0x38 },
	{ NULL, NULL, NULL, 0 }
};

CrateTemplate::CrateTemplate()
{
	m_name = "";

	m_creationChance = 0;
	CLEAR_KINDOFMASK(m_killedByTypeKindof);
	m_veterancyLevel = LEVEL_INVALID;
	m_killerScience = SCIENCE_INVALID;
	m_possibleCrates.clear();
	m_isOwnedByMaker = FALSE;
}

// byte-exact reconstruction: game/GameEngine/Source/Common/System/CrateTemplateDtor.cpp
// ??1CrateTemplate@@MAE@XZ: retail body 0x00379EC0 lives in game/GameEngine/Source/GameLogic/System/CrateTemplateDtor.cpp; the Zero Hour body here was a second strong definition.
