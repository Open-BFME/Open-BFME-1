// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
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

// FILE: StructureCollapseUpdate.cpp ///////////////////////////////////////////////////////////////////////
// Author:
// Desc:  
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/Thing.h"
#include "Common/ThingTemplate.h"
#include "Common/INI.h"
#include "Common/RandomValue.h"
#include "Common/GlobalData.h"
#include "Common/Xfer.h"
#include "GameClient/FXList.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/Module/BoneFXUpdate.h"
#include "GameLogic/Module/StructureCollapseUpdate.h"
#include "GameLogic/Module/AIUpdate.h"
#include "GameLogic/Object.h"
#include "GameLogic/ObjectCreationList.h"
#include "GameClient/Drawable.h"
#include "GameClient/InGameUI.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

const Int MAX_IDX = 32;

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static const char *TheStructureCollapsePhaseNames[] = 
{
	"INITIAL",
	"DELAY",
	"BURST",
	"FINAL",

	NULL
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ??0StructureCollapseUpdate@@QAE@PAVThing@@PBVModuleData@@@Z: retail body 0x002AE200 lives in game/GameEngine/Source/GameLogic/Object/Update/StructureCollapseUpdateLifecycle.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only user of the class vftable here; a derived probe's
// vftable keeps the inline virtual rows emitted without copying the module.
struct StructureCollapseUpdateEmissionProbe : public StructureCollapseUpdate
{
	StructureCollapseUpdateEmissionProbe( Thing *thing, const ModuleData *moduleData ) : StructureCollapseUpdate( thing, moduleData ) { }
};
// ?forceStructureCollapseUpdateVirtuals@@YAXPAXPAVThing@@PBVModuleData@@@Z absent-from-retail
void forceStructureCollapseUpdateVirtuals( void *place, Thing *thing, const ModuleData *moduleData )
{
	::new (place) StructureCollapseUpdateEmissionProbe( thing, moduleData );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/GameLogic/Object/Update/StructureCollapseUpdateLifecycle.cpp
// ??1StructureCollapseUpdate@@MAE@XZ present-unmatched

//-------------------------------------------------------------------------------------------------
// ?parseFX@@YAXPAVINI@@PAX1PBX@Z present-unmatched
// byte-exact reconstruction: game/GameEngine/Source/GameLogic/Object/Update/StructureCollapsePhaseParsers.cpp
static void parseFX( INI* ini, void *instance, void * /*store*/, const void* /*userData*/ )
{
	StructureCollapseUpdateModuleData* self = (StructureCollapseUpdateModuleData*)instance;
	StructureCollapsePhaseType scphase = (StructureCollapsePhaseType)INI::scanIndexList(ini->getNextToken(), TheStructureCollapsePhaseNames);
	for (const char* token = ini->getNextToken(); token != NULL; token = ini->getNextTokenOrNull())
	{
		const FXList *fxl = TheFXListStore->findFXList((token));	// could be null! this is OK!
		self->m_fxs[scphase].push_back(fxl);
	}
}

//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/GameLogic/Object/Update/StructureCollapsePhaseParsers.cpp
static void parseOCL( INI* ini, void *instance, void * /*store*/, const void* /*userData*/ )
{
	StructureCollapseUpdateModuleData* self = (StructureCollapseUpdateModuleData*)instance;
	StructureCollapsePhaseType stphase = (StructureCollapsePhaseType)INI::scanIndexList(ini->getNextToken(), TheStructureCollapsePhaseNames);
	for (const char* token = ini->getNextToken(); token != NULL; token = ini->getNextTokenOrNull())
	{
		const ObjectCreationList *ocl = TheObjectCreationListStore->findObjectCreationList(token);	// could be null! this is OK!
		self->m_ocls[stphase].push_back(ocl);
	}
}

//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/GameLogic/Object/Update/StructureCollapseFieldParseBuilder.cpp
// ?buildFieldParse@StructureCollapseUpdateModuleData@@SAXAAVMultiIniFieldParse@@@Z present-unmatched
/*static*/ void StructureCollapseUpdateModuleData::buildFieldParse(MultiIniFieldParse& p) 
{
  UpdateModuleData::buildFieldParse(p);

	static const FieldParse dataFieldParse[] = 
	{
		{ "MinCollapseDelay",						INI::parseDurationUnsignedInt,		NULL, offsetof( StructureCollapseUpdateModuleData, m_minCollapseDelay ) },
		{ "MaxCollapseDelay",						INI::parseDurationUnsignedInt,		NULL, offsetof( StructureCollapseUpdateModuleData, m_maxCollapseDelay ) },
		{ "MinBurstDelay",							INI::parseDurationUnsignedInt,		NULL, offsetof( StructureCollapseUpdateModuleData, m_minBurstDelay ) },
		{ "MaxBurstDelay",							INI::parseDurationUnsignedInt,		NULL, offsetof( StructureCollapseUpdateModuleData, m_maxBurstDelay ) },
		{ "CollapseDamping",						INI::parseReal,										NULL, offsetof( StructureCollapseUpdateModuleData, m_collapseDamping ) },
		{ "MaxShudder",									INI::parseReal,										NULL, offsetof( StructureCollapseUpdateModuleData, m_maxShudder ) },
		{ "BigBurstFrequency",					INI::parseInt,										NULL, offsetof( StructureCollapseUpdateModuleData, m_bigBurstFrequency ) },
		{ "OCL",												parseOCL,													NULL, 0 },
		{ "FXList",											parseFX,													NULL, 0 },
		{ 0, 0, 0, 0 }
	};
  p.add(dataFieldParse);
	p.add(DieMuxData::getFieldParse(), offsetof( StructureCollapseUpdateModuleData, m_dieMuxData ));
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
Int __cdecl StructureCollapseRandom(Int low, Int high, const char *file, Int line);

class StructureCollapseRetailLayout
{
public:
	Real getCollapseHeight();
};

class StructureCollapsePosition
{
public:
	StructureCollapsePosition(
		const Coord3D &base, char *collapse, Real collapseHeight, Real constructedFraction)
	{
		// Retail stages the by-reference temporary before calculating its height.
		_ReadWriteBarrier();
		Real height = -collapseHeight * (1.0f - constructedFraction);
		*reinterpret_cast<Real *>(collapse + 0x34) = height;
		x = base.x;
		y = base.y;
		z = base.z + height;
	}

	Real x;
	Real y;
	Real z;
};

class StructureCollapseRetailObject
{
public:
	void setPosition(const StructureCollapsePosition &position, Bool updatePartition);
};

// ?beginStructureCollapse@StructureCollapseUpdate@@IAEXPBVDamageInfo@@@Z
void StructureCollapseUpdate::beginStructureCollapse(const DamageInfo *damageInfo)
{
	// BFME shifted the module/object pointers and caches the collapse origin after the ZH layout ends.
	char *collapse = reinterpret_cast<char *>(this);
	const char *moduleData = *reinterpret_cast<const char **>(collapse + 4);
	Object *building = *reinterpret_cast<Object **>(collapse + 8);
	Coord3D *collapsePosition = reinterpret_cast<Coord3D *>(collapse + 0x38);
	*collapsePosition = *reinterpret_cast<const Coord3D *>(reinterpret_cast<const char *>(building) + 0x38);
	UnsignedInt now = TheGameLogic->getFrame();
	m_collapseFrame = now + StructureCollapseRandom(
		*reinterpret_cast<const Int *>(moduleData + 0x34),
		*reinterpret_cast<const Int *>(moduleData + 0x38),
		// The deterministic RNG call records retail's original source location.
		"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\StructureCollapseUpdate.cpp", 131);

	doPhaseStuff(SCPHASE_INITIAL,
		reinterpret_cast<const Coord3D *>(reinterpret_cast<const char *>(building) + 0x38));

	m_collapseState = COLLAPSESTATE_WAITINGFORCOLLAPSESTART;
	m_currentHeight = 0.0f;
	if ((*reinterpret_cast<const UnsignedInt *>(reinterpret_cast<const char *>(building) + 0x134) & 0x2000) != 0) {
		Real constructionPercent =
			*reinterpret_cast<const Real *>(reinterpret_cast<const char *>(building) + 0x220);
		Real collapseHeight = reinterpret_cast<StructureCollapseRetailLayout *>(this)->getCollapseHeight();
		Real constructedFraction = constructionPercent * 0.01f;
		reinterpret_cast<StructureCollapseRetailObject *>(building)->setPosition(
			StructureCollapsePosition(
				*collapsePosition, collapse, collapseHeight, constructedFraction), false);
	}

	setWakeFrame(*reinterpret_cast<Object **>(collapse + 8), UPDATE_SLEEP_NONE);
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ?update@StructureCollapseUpdate@@UAE?AW4UpdateSleepTime@@XZ: retail body is in StructureCollapseUpdateUpdateThunk.cpp

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
inline Bool inList(Int value, Int count, const Int idxList[])
{
	for (Int j = 0; j < count; ++j)
	{
		if (idxList[j] == value)
			return true;
	}
	return false;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void structureCollapseBuildNonDupRandomIndexList(Int range, Int count, Int idxList[])
{
	for (Int i = 0; i < count; ++i)
	{
		Int idx;
		do
		{
			idx = StructureCollapseRandom(0, range - 1,
				"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\StructureCollapseUpdate.cpp",
				315);
		} 
		while (inList(idx, i, idxList));
		idxList[i] = idx;
	}
}

template<typename T> struct StructureCollapseRetailVector
{
	const T **m_begin;
	const T **m_end;
	const T **m_capacity;

	Int size() const { return m_end - m_begin; }
	const T *operator[](Int index) const { return m_begin[index]; }
};

struct StructureCollapseRetailModuleData
{
	unsigned char m_beforeOCLs[0x50];
	StructureCollapseRetailVector<ObjectCreationList> m_ocls[4];
	unsigned char m_beforeFXs[0x0c];
	StructureCollapseRetailVector<FXList> m_fxs[4];
	unsigned char m_beforeOCLCounts[0x0c];
	Int m_oclCounts[4];
	Int m_beforeFXCounts;
	Int m_fxCounts[4];
	Int m_unmodelledEC;
	Bool m_flagF0;					// +0xF0, tested by doCollapseDoneStuff
};

class StructureCollapseFXShim
{
public:
	Bool isEmpty() const;
	void doFXPos(const Coord3D *position, const Matrix3D *transform,
		Real speed, const Coord3D *velocity) const;
};

class StructureCollapseOCLShim
{
public:
	Object *create(const Object *primaryObject, const Coord3D *primaryPosition,
		const Coord3D *secondaryPosition, UnsignedInt lifetimeFrames) const;
};

class StructureCollapseThisShim
{
public:
	unsigned char m_beforeObject[8];
	Object *m_object;

	Object *getObject() const { return m_object; }
};

typedef void (*StructureCollapseFXWrapper)(const FXList *, const Coord3D *,
	const Matrix3D *, const Real, const Coord3D *, const Real);

// Keep the already-ledgered ZH inline wrapper emitted after the BFME body stops calling it.
static StructureCollapseFXWrapper volatile s_structureCollapseFXWrapper =
	static_cast<StructureCollapseFXWrapper>(&FXList::doFXPos);

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void StructureCollapseUpdate::doPhaseStuff(StructureCollapsePhaseType scphase, const Coord3D *target)
{
	const StructureCollapseRetailModuleData *d =
		*reinterpret_cast<const StructureCollapseRetailModuleData *const *>(
			reinterpret_cast<const char *>(this) + 4);
	Int i, idx, count, listSize;
	Int idxList[MAX_IDX];

	listSize = d->m_fxs[scphase].size();
	if (listSize > 0)
	{
		count = d->m_fxCounts[scphase];
		structureCollapseBuildNonDupRandomIndexList(listSize, count, idxList);
		for (i = 0; i < count; ++i)
		{
			idx = idxList[i];
			const StructureCollapseRetailVector<FXList> &fxs = d->m_fxs[scphase];
			const FXList *fxl = fxs[idx];
			const StructureCollapseFXShim *fx =
				reinterpret_cast<const StructureCollapseFXShim *>(fxl);
			if (fx != NULL && !fx->isEmpty())
			{
				fx->doFXPos(target, NULL, 0.0f, NULL);
			}
		}
	}

	listSize = d->m_ocls[scphase].size();
	if (listSize > 0)
	{
		count = d->m_oclCounts[scphase];
		structureCollapseBuildNonDupRandomIndexList(listSize, count, idxList);
		for (i = 0; i < count; ++i)
		{
			idx = idxList[i];
			const StructureCollapseRetailVector<ObjectCreationList> &ocls = d->m_ocls[scphase];
			const ObjectCreationList *ocl = ocls[idx];
			if (ocl != NULL)
			{
				reinterpret_cast<const StructureCollapseOCLShim *>(ocl)->create(
					reinterpret_cast<const StructureCollapseThisShim *>(this)->getObject(),
					target, NULL, 0);
			}
		}
	}
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ?doCollapseDoneStuff@StructureCollapseUpdate@@IAEXXZ
// Retail 0x002AE520 (called from update). BFME adds the module-data flag at
// +0xF0 that destroys the building once the collapse is done. The ZH-shaped
// body without it at 0x002A38A0 is RubbleRiseUpdate::doRubbleDoneStuff
// (RubbleRiseUpdateDoRubbleDoneStuff.cpp).
void StructureCollapseUpdate::doCollapseDoneStuff() 
{
	static NameKeyType key_BoneFXUpdate = NAMEKEY("BoneFXUpdate");
	Object *building = reinterpret_cast<const StructureCollapseThisShim *>(this)->getObject();
	BoneFXUpdate *bfxu = (BoneFXUpdate *)building->findUpdateModule(key_BoneFXUpdate);
	if (bfxu != NULL) 
	{
		bfxu->stopAllBoneFX();
	}
	const StructureCollapseRetailModuleData *d =
		*reinterpret_cast<const StructureCollapseRetailModuleData *const *>(
			reinterpret_cast<const char *>(this) + 4);
	if (d->m_flagF0 == TRUE)
		TheGameLogic->destroyObject(reinterpret_cast<const StructureCollapseThisShim *>(this)->getObject());
}

// ------------------------------------------------------------------------------------------------
/** CRC */
// ------------------------------------------------------------------------------------------------
// ?crc@StructureCollapseUpdate@@MAEXPAVXfer@@@Z present-unmatched
void StructureCollapseUpdate::crc( Xfer *xfer )
{

	// extend base class
	UpdateModule::crc( xfer );

}  // end crc

// ------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
// ------------------------------------------------------------------------------------------------
// ?xfer@StructureCollapseUpdate@@MAEXPAVXfer@@@Z present-unmatched
void StructureCollapseUpdate::xfer( Xfer *xfer )
{

	// version
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	// extend base class
	UpdateModule::xfer( xfer );

	// collapse frame
	xfer->xferUnsignedInt( &m_collapseFrame );

	// burst frame
	xfer->xferUnsignedInt( &m_burstFrame );

	// collapse state
	xfer->xferUser( &m_collapseState, sizeof( StructureCollapseStateType ) );

	// collapse velocity
	xfer->xferReal( &m_collapseVelocity );

	// current height
	xfer->xferReal( &m_currentHeight );

}  // end xfer

// ------------------------------------------------------------------------------------------------
/** Load post process */
// ------------------------------------------------------------------------------------------------
// ?loadPostProcess@StructureCollapseUpdate@@MAEXXZ present-unmatched
void StructureCollapseUpdate::loadPostProcess( void )
{

	// extend base class
	UpdateModule::loadPostProcess();

}  // end loadPostProcess
